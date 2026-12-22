
#include <Arduino.h>
#include <avr/pgmspace.h>
#include <avr/wdt.h>
#include <string.h>
#include "src/IO/Joystick/Joystick.h"
#include "src/IO/Display/Display.h"
#include "src/IO/Speaker/Speaker.h"
#include "src/Logic/Accelerator/Accelerator.h"
#include "src/Logic/Timer/Timer.h"
#include "src/Constants/Symbols.h"

Display display;
Joystick joystick(A0, A1, 6);
Speaker speaker(4);
Timer timer = Timer();
Accelerator cursor = Accelerator();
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
    timer.update();
    Serial.println("Setup done");
}

void update(unsigned long passedTimeMs) {
    cursor.update(
        joystick.readX(),
        joystick.readY(),
        passedTimeMs,
        SCREEN_WIDTH - 1,
        SCREEN_HEIGHT - 1
    );
    // speaker.play(melody, passedTimeMs);
}

void render() {
    joystick.print();
    display.firstPage();
    do {
        display.point(cursor.positionX(), cursor.positionY());
        for (int i = 0; i < 6; i++) {
            int column = i % 3;
            int row = i / 3;
            int cellWidth = SCREEN_WIDTH / 3;
            int cellX = column * cellWidth;
            int cellY = row * (SCREEN_HEIGHT / 2);
            Symbol& symbol = *slotSymbols[i];
            int iconX = cellX + (cellWidth - symbol.width) / 2;
            int iconY = cellY + 2 + (40 - symbol.height) / 2;
            int labelX = cellX + (cellWidth - (strlen(slotSymbolNames[i]) * 4)) / 2;

            display.draw(symbol, iconX, iconY);
            display.print(slotSymbolNames[i], 0, labelX, cellY + 58);
        }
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
