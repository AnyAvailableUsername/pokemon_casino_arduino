#include "WheelBox.h"

#include "../../../Constants/Symbols.h"

WheelBox::WheelBox()
    : wheels{
          Wheel(wheel1Symbols, sizeof(wheel1Symbols) / sizeof(wheel1Symbols[0])),
          Wheel(wheel2Symbols, sizeof(wheel2Symbols) / sizeof(wheel2Symbols[0])),
          Wheel(wheel3Symbols, sizeof(wheel3Symbols) / sizeof(wheel3Symbols[0])),
      },
      nextWheelToStop(0) {}

void WheelBox::start() {
    nextWheelToStop = 0;
    for (int i = 0; i < WheelCount; ++i) {
        wheels[i].start();
    }
}

void WheelBox::spin(unsigned long timePassedMs) {
    for (int i = 0; i < WheelCount; ++i) {
        wheels[i].spin(timePassedMs);
    }
}

void WheelBox::stopNextWheel() {
    if (nextWheelToStop < WheelCount) {
        wheels[nextWheelToStop].stop();
        ++nextWheelToStop;
    }
}

const Wheel& WheelBox::wheelAt(int index) const {
    return wheels[index];
}
