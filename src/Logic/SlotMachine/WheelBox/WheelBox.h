#pragma once

#include "../Wheel/Wheel.h"

class WheelBox {
public:
    enum { WheelCount = 3 };

    enum class Mode {
        Bad,
        Good,
        Super
    };

    WheelBox();

    bool setBet(int coins);
    void setMode(Mode mode);
    void start();
    void spin(unsigned long timePassedMs);
    void stopNextWheel();
    const Wheel& wheelAt(int index) const;
    int payout() const;

private:
    int calculatePayout() const;
    int payoutForLine(int firstRow, int secondRow, int thirdRow) const;

    Wheel wheels[WheelCount];
    int nextWheelToStop;
    int bet;
    Mode mode;
    int lastPayout;
};
