
#include <Arduino.h>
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

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(9600);
    delay(10000);
    Serial.println("Initializing...");
    if (!display.begin()) {
        for (;;) {
            Serial.println("Display init failed");
        }
    }

    // display.say("Booting...", true);
    joystick.begin();
    Serial.println("Setup done");
}

void update(unsigned long passedTimeMs) {
    cursor.update(joystick.readX(), joystick.readY(), passedTimeMs);
    // speaker.play(melody, passedTimeMs);
}

void render() {
    joystick.print();
    display.firstPage();
    do {
        display.point(cursor.positionX(), cursor.positionY());
        display.draw(apple, 0, 0);
    } while(display.nextPage());
}

void loop() {
    // Serial.println("Looping... ");
    int passedTime = timer.passedTime();
    if (passedTime >= 1000 / fps) {
        timer.update();

        update(passedTime);
        render();
    }
}