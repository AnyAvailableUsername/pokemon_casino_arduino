#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

#include "../../Logic/SlotMachine/Symbol/Symbol.h"
#include "../../Logic/SlotMachine/Wheel/Wheel.h"
#include "../../Logic/SlotMachine/WheelBox/WheelBox.h"
#include "Drawable.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128

class Display {
public:
  Display();

  bool begin();
  void clear();
  void print(
    const char* msg, int size, int x, int y,
    const Drawable& subject, uint8_t pageId
  );
  void print(
    const String& msg, int size, int x, int y,
    const Drawable& subject, uint8_t pageId
  );
  void point(int x, int y, const Drawable& subject, uint8_t pageId);
  void present();
  void firstPage();
  bool nextPage();
  uint8_t currentPageId();
  void beginFrame(WheelBox& wheelBox, unsigned long credit, int payout);
  bool pageNeedsDraw(uint8_t pageId) const;
  bool skipPage();

  void draw(
    const Wheel& wheel,
    bool smoothAnimation, uint8_t pageId, long timePassedMs,
    int atX, int atY
  );
  void draw(
    const WheelBox& wheelBox,
    uint8_t pageId, long timePassedMs,
    int atX, int atY
  );
  void drawCreditAndPayout(
    unsigned long credit, int payout, uint8_t pageId
  );

private:
  U8G2_SH1107_PIMORONI_128X128_2_HW_I2C _display;
  uint8_t _pageBuffer[SCREEN_WIDTH * 5];
  unsigned long _lastCredit;
  int _lastPayout;
  bool _hasLastStats;
  uint8_t _dirtyPages;
};
