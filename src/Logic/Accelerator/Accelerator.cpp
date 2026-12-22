#include "Accelerator.h"

void Accelerator::update(
    float accelerationX,
    float accelerationY,
    int passedTimeMs,
    float maxPositionX,
    float maxPositionY
) {
    accX = accelerationX / mass;
    accY = accelerationY / mass;
    velX += accX * passedTimeMs;
    velY += accY * passedTimeMs;
    velX /= friction;
    velY /= friction;
    posX += velX * passedTimeMs;
    posY += velY * passedTimeMs;

    if (posX < 0.0f) {
        posX = 0.0f;
        if (velX < 0.0f) velX = 0.0f;
    } else if (posX > maxPositionX) {
        posX = maxPositionX;
        if (velX > 0.0f) velX = 0.0f;
    }

    if (posY < 0.0f) {
        posY = 0.0f;
        if (velY < 0.0f) velY = 0.0f;
    } else if (posY > maxPositionY) {
        posY = maxPositionY;
        if (velY > 0.0f) velY = 0.0f;
    }
}

float Accelerator::positionX() {
    return posX;
}

float Accelerator::positionY() {
    return posY;
}
