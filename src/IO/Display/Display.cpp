#include "./Display.h"

const char* const Display::U8G_FONT_SIZES[4] = {
  u8g2_font_5x7_tr,
  u8g2_font_6x10_tr,
  u8g2_font_7x13_tr,
  u8g2_font_8x13_tr
};

Display::Display()
  : _display(U8G2_R0) {}

bool Display::begin() {
  Wire.begin();
  Wire.setClock(400000);

  _display.begin();

  _display.firstPage();
  do {
    _display.setFont(U8G_FONT_SIZES[1]);
    _display.drawStr(0, 12, "SH1107 OK");
  } while (_display.nextPage());

  return true;
}

void Display::clear() {
  _display.clearBuffer();
}

void Display::print(
  const char* str,
  int size,
  int x, int y
) {
  int fidx = constrain(size, 0, 3);
  const char* font = U8G_FONT_SIZES[fidx];

  _display.setFont(font);
  _display.drawStr(x, y, str);
}

void Display::print(
  const String& str,
  int size,
  int x, int y
) {
  print(str.c_str(), size, x, y);
}

void Display::point(int x, int y) {
  x = constrain(x, 0, SCREEN_WIDTH-1);
  y = constrain(y, 0, SCREEN_HEIGHT-1);

  _display.drawPixel(x, y);
}

void Display::present() {
  _display.sendBuffer();
}

void Display::firstPage() {
  _display.firstPage();
}

bool Display::nextPage() {
  return _display.nextPage();
}

void Display::draw(const Symbol& symbol, int atX, int atY) {
  _display.drawXBM(
    atX, atY,
    symbol.width, symbol.height,
    symbol.bitmap
  );
}

void Display::draw(const Wheel& wheel, int atX, int atY) {
  const int viewportX = atX + 2;
  const int viewportY = atY + 2;
  const int firstIndex = static_cast<int>(wheel.wheelPosition());
  const float offset = wheel.wheelPosition() - firstIndex;
  const Symbol& centerSymbol = wheel.symbolAt(firstIndex);
  const int viewportHeight = centerSymbol.height * 3;
  const int viewportWidth = centerSymbol.width;

  _display.drawFrame(
    atX, atY,
    viewportWidth + 4, viewportHeight + 4
  );
  _display.setClipWindow(
    viewportX, viewportY,
    viewportX + viewportWidth - 1, viewportY + viewportHeight - 1
  );

  for (int row = -1; row <= 2; ++row) {
    const Symbol& symbol = wheel.symbolAt(firstIndex + row);
    const int symbolY =
      viewportY + (viewportHeight - symbol.height) / 2
      + static_cast<int>((row - offset) * symbol.height);
    const int symbolX = viewportX + (viewportWidth - symbol.width) / 2;
    draw(symbol, symbolX, symbolY);
  }

  _display.setMaxClipWindow();
}
