#include "Bootloader.h"

#include <avr/pgmspace.h>
#include <avr/wdt.h>

Bootloader::Bootloader()
    : matchedCommandLength(0) {}

void Bootloader::begin() {
    Serial.begin(9600);
    for (unsigned long elapsedMs = 0; elapsedMs < 10000; elapsedMs += 10) {
        update();
        delay(10);
    }
}

void Bootloader::update() {
    static const char command[] = "BOOTLOADER\n";

    while (Serial.available() > 0) {
        const char received = static_cast<char>(Serial.read());
        if (received == command[matchedCommandLength]) {
            ++matchedCommandLength;
            if (matchedCommandLength == sizeof(command) - 1) {
                enterBootloader();
            }
        } else {
            matchedCommandLength = received == command[0] ? 1 : 0;
        }
    }
}

void Bootloader::enterBootloader() {
    const uint16_t magicKeyPosition =
        pgm_read_word(FLASHEND - 1) == 0xDCFB ? RAMEND - 1 : 0x0800;
    *reinterpret_cast<volatile uint16_t*>(magicKeyPosition) = 0x7777;
    wdt_enable(WDTO_120MS);
    while (true) {}
}
