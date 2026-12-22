#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

#include "../../Logic/SlotMachine/Symbol/Symbol.h"
#include "../../Logic/SlotMachine/Wheel/Wheel.h"
#include "../../Logic/SlotMachine/WheelBox/WheelBox.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128

class Display {
public:
  Display();

  bool begin();
  void clear();
  void print(const char* msg, int size, int x, int y);
  void print(const String &msg, int size, int x, int y);
  void point(int x, int y);
  void present();
  void firstPage();
  bool nextPage();

  void draw(const Symbol& symbol, int atX, int atY);
  void draw(const Wheel& wheel, int atX, int atY);
  void draw(const WheelBox& wheelBox, int atX, int atY);
  void drawCreditAndPayout(unsigned long credit, int payout);

private:
  U8G2_SH1107_PIMORONI_128X128_2_HW_I2C _display;

  static const char* const U8G_FONT_SIZES[4];
};
