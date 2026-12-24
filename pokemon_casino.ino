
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
Timer pageTimer = Timer();
WheelBox wheelBox;
SlotMachineGame game(wheelBox, StartingCoinBalance);
const unsigned long PageCount = 4;
const unsigned long Fps = 30;
const unsigned long DisplayPageIntervalMs = 1000UL / (Fps * PageCount);
bool isRendering = false;
unsigned long stateTimeMs = 0;
unsigned long renderTimeMs = 0;

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    bootloader.begin();
    Serial.println("Initializing...");
    if (!display.begin()) {
        for (;;) {
            Serial.println("Display init failed");
        }
    }
    display.firstPage();

    // display.say("Booting...", true);
    joystick.begin();
    speaker.begin();
    randomSeed(analogRead(A2) + micros());
    game.begin();
    timer.update();
    pageTimer.update();
    stateTimeMs = millis();
    Serial.println("Setup done");
}

void outputUpdate(unsigned long passedTimeMs) {
    game.update(passedTimeMs);
    speaker.play(&melody, passedTimeMs);
}

void inputUpdate() {
    const int betDirection = joystick.verticalMove();
    if (betDirection != 0) {
        game.adjustBet(betDirection);
    }
    if (joystick.wasClicked()) {
        game.pressButton();
    }
}

void render() {
    if (!isRendering) {
        renderTimeMs = millis();
        display.beginFrame(wheelBox, game.coins(), game.payout());
    }
    isRendering = true;
    const uint8_t pageId = display.currentPageId();
    if (display.pageNeedsDraw(pageId)) {
        display.drawCreditAndPayout(game.coins(), game.payout(), pageId);
        const long renderOffsetMs =
            static_cast<long>(renderTimeMs - stateTimeMs);
        display.draw(wheelBox, pageId, renderOffsetMs, 4, 28);
        if (!display.nextPage()) {
            display.firstPage();
            isRendering = false;
        }
    } else if (!display.skipPage()) {
        display.firstPage();
        isRendering = false;
    }
}

void loop() {
    bootloader.update();
    // Serial.println("Looping... ");

    const unsigned long passedSinceLastLoopMs = timer.passedTime();
    timer.update();
    outputUpdate(passedSinceLastLoopMs);
    stateTimeMs = millis();
    inputUpdate();
    if (true || pageTimer.passedTime() >= DisplayPageIntervalMs) {
        pageTimer.update();
        render();
    }
}
