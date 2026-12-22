
#include <Arduino.h>
#include <avr/pgmspace.h>
#include <avr/wdt.h>
#include "src/IO/Joystick/Joystick.h"
#include "src/IO/Display/Display.h"
#include "src/IO/Speaker/Speaker.h"
#include "src/Logic/Timer/Timer.h"
#include "src/Constants/Symbols.h"

Display display;
Joystick joystick(A0, A1, 6);
Speaker speaker(4);
Timer timer = Timer();
Wheel wheels[] = {
    Wheel(wheel1Symbols, sizeof(wheel1Symbols) / sizeof(wheel1Symbols[0])),
    Wheel(wheel2Symbols, sizeof(wheel2Symbols) / sizeof(wheel2Symbols[0])),
    Wheel(wheel3Symbols, sizeof(wheel3Symbols) / sizeof(wheel3Symbols[0])),
};
int fps = 60;

static void enterBootloader() {
    const uint16_t magicKeyPosition =
        pgm_read_word(FLASHEND - 1) == 0xDCFB ? RAMEND - 1 : 0x0800;
    *reinterpret_cast<volatile uint16_t*>(magicKeyPosition) = 0x7777;
    wdt_enable(WDTO_120MS);
    while (true) {}
}

static void checkBootloaderCommand() {
    static const char command[] = "BOOTLOADER\n";
    static uint8_t matchedLength = 0;

    while (Serial.available() > 0) {
        const char received = static_cast<char>(Serial.read());
        if (received == command[matchedLength]) {
            ++matchedLength;
            if (matchedLength == sizeof(command) - 1) {
                enterBootloader();
            }
        } else {
            matchedLength = received == command[0] ? 1 : 0;
        }
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(9600);
    for (unsigned long elapsed = 0; elapsed < 10000; elapsed += 10) {
        checkBootloaderCommand();
        delay(10);
    }
    Serial.println("Initializing...");
    if (!display.begin()) {
        for (;;) {
            Serial.println("Display init failed");
        }
    }

    // display.say("Booting...", true);
    joystick.begin();
    for (Wheel& wheel : wheels) {
        wheel.start();
    }
    timer.update();
    Serial.println("Setup done");
}

void update(unsigned long passedTimeMs) {
    for (Wheel& wheel : wheels) {
        wheel.spin(passedTimeMs);
    }
    // speaker.play(melody, passedTimeMs);
}

void render() {
    joystick.print();
    display.firstPage();
    do {
        display.draw(wheels[0], 4, 0);
        display.draw(wheels[1], 48, 0);
        display.draw(wheels[2], 92, 0);
    } while(display.nextPage());
}

void loop() {
    checkBootloaderCommand();
    // Serial.println("Looping... ");
    int passedTime = timer.passedTime();
    if (passedTime >= 1000 / fps) {
        timer.update();

        update(passedTime);
        render();
    }
}
