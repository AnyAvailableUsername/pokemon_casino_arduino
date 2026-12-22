#pragma once

#include "../Symbol/Symbol.h"

class Wheel {
private:
    Symbol* const* symbols;
    int symbolsSize;
    float symbolsPerSecond;
    float positionInSymbols;
    bool spinning;

public:
    Wheel(Symbol* const* symbols, int size, float symbolsPerSecond = 12.0f);
    void spin(unsigned long timePassedMs);
    void start();
    void stop();
    bool isSpinning() const;
    float wheelPosition() const;
    const Symbol& symbolAt(int index) const;
};
