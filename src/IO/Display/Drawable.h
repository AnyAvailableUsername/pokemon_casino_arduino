#pragma once

#include <stdint.h>

class Drawable {
public:
  explicit Drawable(uint8_t pageMask = 0x0F)
      : _pageMask(pageMask), is_changed(true) {}

  bool onPage(uint8_t pageId) const;
  void markChanged() { is_changed = true; }
  uint8_t takeChangedPages() {
    if (!is_changed) {
      return 0;
    }
    is_changed = false;
    return _pageMask;
  }

  bool is_changed;

private:
  uint8_t _pageMask;
};
