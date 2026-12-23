#include "Timer.h"

unsigned long Timer::passedTime() {
    return millis() - lastUpdateMs;
}

void Timer::update() {
    lastUpdateMs = millis();
}
