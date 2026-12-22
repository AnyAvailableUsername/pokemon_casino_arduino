#include "Joystick.h"

// Constructor
Joystick::Joystick(int vrxPin, int vryPin, int swPin)
    : VRxPin(vrxPin),
      VRyPin(vryPin),
      SWPin(swPin),
      lastPressState(false),
      pressState(false),
      lastDebounceTime(0),
      lastVerticalDirection(0) {}

// Initialize joystick
void Joystick::begin() {
    pinMode(VRxPin, INPUT);
    pinMode(VRyPin, INPUT);
    pinMode(SWPin, INPUT_PULLUP); // Use pull-up resistor for the button
    lastPressState = isButtonPressed();
    pressState = lastPressState;
    lastDebounceTime = millis();
    lastVerticalDirection = 0;
}

float Joystick::normalize(int readValue) {
    int centered = readValue - 512;
    int antiDrift = 16;
    int sign = centered >= 0 ? 1 : -1;
    centered = sign * centered > antiDrift ? centered - sign * antiDrift: 0;
    return (centered) / (512.0 - antiDrift);
}

// Read joystick X-axis value
float Joystick::readX() {
    return normalize(analogRead(VRxPin));
}

// Read joystick Y-axis value
float Joystick::readY() {
    return normalize(analogRead(VRyPin));
}

int Joystick::verticalMove() {
    const float verticalValue = readY();
    int direction = 0;

    if (verticalValue > 0.65f) {
        direction = 1;
    } else if (verticalValue < -0.65f) {
        direction = -1;
    }

    if (direction == 0) {
        lastVerticalDirection = 0;
        return 0;
    }

    if (direction == lastVerticalDirection) {
        return 0;
    }

    lastVerticalDirection = direction;
    return direction;
}

// Read joystick button state
bool Joystick::isButtonPressed() {
    return digitalRead(SWPin) == LOW; // Button pressed is LOW
}

bool Joystick::wasClicked() {
    const unsigned long debounceDelayMs = 10;
    const bool currentPressState = isButtonPressed();
    const unsigned long currentTimeMs = millis();

    if (currentPressState != lastPressState) {
        lastPressState = currentPressState;
        lastDebounceTime = currentTimeMs;
    }

    if (
        currentPressState != pressState &&
        currentTimeMs - lastDebounceTime >= debounceDelayMs
    ) {
        pressState = currentPressState;
        return pressState;
    }

    return false;
}

// Debug output
void Joystick::print() {
    float x = readX();
    float y = readY();
    bool buttonPressed = isButtonPressed();

    // Debug output
    Serial.print("Joystick X: ");
    Serial.print(x);
    Serial.print(" Y: ");
    Serial.print(y);
    Serial.print(" Button: ");
    Serial.println(buttonPressed ? "Pressed" : "Released");
}
