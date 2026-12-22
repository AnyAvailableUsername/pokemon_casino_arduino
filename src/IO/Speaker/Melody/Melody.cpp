#include "Melody.h"

#include <avr/pgmspace.h>

Melody::Melody(const MelodyEntry* melody, int size) {
    content = melody;
    this->size = size;
}

Note Melody::next() {
    if (size <= 0) {
        return {0, 0, 0};
    }

    Note note;
    note.frequency = static_cast<int>(
        pgm_read_word(&content[currentIndex].frequency)
    );
    const uint16_t packedTiming = pgm_read_word(
        &content[currentIndex].packedTiming
    );
    note.duration = ((packedTiming >> 7) & 0x7F) * 8;
    note.pause = (packedTiming & 0x7F) * 8;
    currentIndex = (currentIndex + 1) % size;
    pauseTillNext = note.duration + note.pause;
    return note;
}

bool Melody::isPausing(unsigned long timePassedMs) {
    if (timePassedMs >= static_cast<unsigned long>(pauseTillNext)) {
        pauseTillNext = 0;
        return false;
    }

    pauseTillNext -= static_cast<int>(timePassedMs);
    return pauseTillNext > 0;
}
