
#include <Arduino.h>
#include "src/IO/Bootloader/Bootloader.h"
#include "src/IO/Joystick/Joystick.h"
#include "src/IO/Display/Display.h"
#include "src/IO/Speaker/Speaker.h"
#include "src/Logic/Timer/Timer.h"
#include "src/Logic/SlotMachine/WheelBox/WheelBox.h"
#include "src/Logic/SlotMachine/SlotMachineGame.h"
#include "src/Constants/GameSettings.h"
#include "src/Constants/Melodies.h"

Display display;
Bootloader bootloader;
Joystick joystick(A0, A1, 6);
Speaker speaker(4);
Timer timer = Timer();
WheelBox wheelBox;
SlotMachineGame game(wheelBox, StartingCoinBalance);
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
    speaker.begin();
    randomSeed(analogRead(A2) + micros());
    game.begin();
    timer.update();
    Serial.println("Setup done");
}

void update(unsigned long passedTimeMs) {
    const int betDirection = joystick.verticalMove();
    if (betDirection != 0) {
        game.adjustBet(betDirection);
    }

    if (joystick.wasClicked()) {
        game.pressButton();
    }
    game.update(passedTimeMs);
    speaker.play(&melody, passedTimeMs);
}

void render() {
    display.firstPage();
    do {
        display.drawCreditAndPayout(game.coins(), game.payout());
        display.draw(wheelBox, 4, 28);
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
