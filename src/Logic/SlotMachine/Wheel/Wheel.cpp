#include "Wheel.h"

#include <avr/pgmspace.h>

Wheel::Wheel(
    Symbol* const* symbols,
    int size,
    uint8_t pageMask,
    float symbolsPerSecond
)
    : Drawable(pageMask),
      symbols(symbols),
      symbolsSize(size),
      symbolsPerSecond(symbolsPerSecond),
      positionInSymbols(0.0f),
      spinning(false) {}

void Wheel::spin(unsigned long timePassedMs, bool smoothAnimation) {
    if (!spinning || symbolsSize <= 0) {
        return;
    }
    if (timePassedMs == 0) {
        return;
    }

    int previousSymbol = static_cast<int>(positionInSymbols + 0.5f);
    if (previousSymbol >= symbolsSize) {
        previousSymbol = 0;
    }
    positionInSymbols -= (timePassedMs * symbolsPerSecond) / 1000.0f;
    while (positionInSymbols < 0.0f) {
        positionInSymbols += symbolsSize;
    }
    while (positionInSymbols >= symbolsSize) {
        positionInSymbols -= symbolsSize;
    }
    int currentSymbol = static_cast<int>(positionInSymbols + 0.5f);
    if (currentSymbol >= symbolsSize) {
        currentSymbol = 0;
    }
    if (smoothAnimation || currentSymbol != previousSymbol) {
        markChanged();
    }
}

void Wheel::start() {
    if (symbolsSize > 0 && !spinning) {
        spinning = true;
        markChanged();
    }
}

void Wheel::stop() {
    markChanged();
    if (symbolsSize <= 0) {
        spinning = false;
        return;
    }

    int stoppedIndex = static_cast<int>(positionInSymbols + 0.5f);
    if (stoppedIndex >= symbolsSize) {
        stoppedIndex = 0;
    }
    positionInSymbols = stoppedIndex;
    spinning = false;
}

void Wheel::setSymbolsPerSecond(float newSymbolsPerSecond) {
    symbolsPerSecond = newSymbolsPerSecond;
}

void Wheel::advanceSymbols(int count) {
    if (symbolsSize <= 0) {
        return;
    }

    markChanged();
    int stoppedIndex = static_cast<int>(positionInSymbols + 0.5f);
    stoppedIndex = (stoppedIndex + count) % symbolsSize;
    if (stoppedIndex < 0) {
        stoppedIndex += symbolsSize;
    }
    positionInSymbols = stoppedIndex;
}

bool Wheel::isSpinning() const {
    return spinning;
}

float Wheel::wheelPosition(
    long timePassedMs,
    bool smoothAnimation
) const {
    float position = positionInSymbols;
    if (!spinning) {
        return position;
    }

    // A negative offset evaluates the spinning wheel at an earlier render time.
    position -= (timePassedMs * symbolsPerSecond) / 1000.0f;
    if (position < 0.0f) {
        position += symbolsSize;
    } else if (position >= symbolsSize) {
        position -= symbolsSize;
    }
    if (!smoothAnimation) {
        position = static_cast<int>(position + 0.5f);
        if (position >= symbolsSize) {
            position = 0.0f;
        }
    }
    return position;
}

int Wheel::symbolCount() const {
    return symbolsSize;
}

const Symbol& Wheel::symbolAt(int index) const {
    index %= symbolsSize;
    if (index < 0) {
        index += symbolsSize;
    }
    const Symbol* symbol = static_cast<const Symbol*>(
        pgm_read_ptr(&symbols[index])
    );
    return *symbol;
}
