#pragma once
#include <Arduino.h>
#include "../Note/Note.h"

class Melody {
private:
    const MelodyEntry* content;
    int currentIndex=0;
    int size;
    int pauseTillNext=0;

public:
    Melody(const MelodyEntry* melody, int size);
    Note next();
    bool isPausing(unsigned long timePassedMs);

};
