#pragma once

#include <Arduino.h>

class Bootloader {
public:
    Bootloader();

    void begin();
    void update();

private:
    uint8_t matchedCommandLength;

    static void enterBootloader();
};
