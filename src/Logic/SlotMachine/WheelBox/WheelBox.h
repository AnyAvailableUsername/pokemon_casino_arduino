#pragma once

#include "../Wheel/Wheel.h"

class WheelBox {
public:
    enum { WheelCount = 3 };

    WheelBox();

    void start();
    void spin(unsigned long timePassedMs);
    void stopNextWheel();
    const Wheel& wheelAt(int index) const;

private:
    Wheel wheels[WheelCount];
    int nextWheelToStop;
};
