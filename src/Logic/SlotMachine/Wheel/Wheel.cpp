#include "Wheel.h"

#include <avr/pgmspace.h>

Wheel::Wheel(Symbol* const* symbols, int size, float symbolsPerSecond)
    : symbols(symbols),
      symbolsSize(size),
      symbolsPerSecond(symbolsPerSecond),
      positionInSymbols(0.0f),
      spinning(false) {}

void Wheel::spin(unsigned long timePassedMs) {
    if (!spinning || symbolsSize <= 0) {
        return;
    }

    positionInSymbols -= (timePassedMs * symbolsPerSecond) / 1000.0f;
    while (positionInSymbols < 0.0f) {
        positionInSymbols += symbolsSize;
    }
    while (positionInSymbols >= symbolsSize) {
        positionInSymbols -= symbolsSize;
    }
}

void Wheel::start() {
    if (symbolsSize > 0) {
        spinning = true;
    }
}

void Wheel::stop() {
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

bool Wheel::isSpinning() const {
    return spinning;
}

float Wheel::wheelPosition() const {
    return positionInSymbols;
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
