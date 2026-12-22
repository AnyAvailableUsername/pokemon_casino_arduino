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
    int bet() const;
    int payout() const;

private:
    int calculatePayout() const;
    int calculatePayout(Mode payoutMode) const;
    int payoutForLine(
        int firstRow,
        int secondRow,
        int thirdRow,
        Mode payoutMode
    ) const;
    void enforceModeOnThirdWheel();

    Wheel wheels[WheelCount];
    int nextWheelToStop;
    int betCoins;
    Mode mode;
    int lastPayout;
};
