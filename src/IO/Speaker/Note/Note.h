#pragma once

#include <stdint.h>

struct Note {
  uint16_t frequency;
  uint16_t duration;
  uint16_t pause;
};

struct MelodyEntry {
  uint16_t frequency;
  uint16_t packedTiming;
};
