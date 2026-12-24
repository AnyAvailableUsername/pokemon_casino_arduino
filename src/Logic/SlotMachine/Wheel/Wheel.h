#pragma once

#include "../Symbol/Symbol.h"
#include "../../../IO/Display/Drawable.h"

class Wheel : public Drawable {
private:
    Symbol* const* symbols;
    int symbolsSize;
    float symbolsPerSecond;
    float positionInSymbols;
    bool spinning;

public:
    Wheel(
        Symbol* const* symbols,
        int size,
        uint8_t pageMask,
        float symbolsPerSecond = 9.0f
    );
    void spin(unsigned long timePassedMs, bool smoothAnimation = true);
    void start();
    void stop();
    void setSymbolsPerSecond(float symbolsPerSecond);
    void advanceSymbols(int count);
    bool isSpinning() const;
    float wheelPosition(
        long timePassedMs = 0,
        bool smoothAnimation = true
    ) const;
    int symbolCount() const;
    const Symbol& symbolAt(int index) const;
};
