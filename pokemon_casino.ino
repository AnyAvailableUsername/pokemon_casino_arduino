
#include <Arduino.h>
#include "src/IO/Bootloader/Bootloader.h"
#include "src/IO/Joystick/Joystick.h"
#include "src/IO/Display/Display.h"
#include "src/IO/Speaker/Speaker.h"
#include "src/Logic/Timer/Timer.h"
#include "src/Logic/SlotMachine/WheelBox/WheelBox.h"

Display display;
Bootloader bootloader;
Joystick joystick(A0, A1, 6);
Speaker speaker(4);
Timer timer = Timer();
WheelBox wheelBox;
int fps = 60;

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    bootloader.begin();
    Serial.println("Initializing...");
    if (!display.begin()) {
        for (;;) {
            Serial.println("Display init failed");
        }
    }

    // display.say("Booting...", true);
    joystick.begin();
    wheelBox.start();
    timer.update();
    Serial.println("Setup done");
}

void update(unsigned long passedTimeMs) {
    if (joystick.wasClicked()) {
        wheelBox.stopNextWheel();
    }
    wheelBox.spin(passedTimeMs);
    // speaker.play(melody, passedTimeMs);
}

void render() {
    joystick.print();
    display.firstPage();
    do {
        display.draw(wheelBox, 4, 0);
    } while(display.nextPage());
}

void loop() {
    bootloader.update();
    // Serial.println("Looping... ");
    int passedTime = timer.passedTime();
    if (passedTime >= 1000 / fps) {
        timer.update();

        update(passedTime);
        render();
    }
}
