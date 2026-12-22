#include "./Display.h"

#include <stdio.h>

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
  _display.drawXBMP(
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

void Display::draw(const WheelBox& wheelBox, int atX, int atY) {
  const Symbol& symbol = wheelBox.wheelAt(0).symbolAt(0);
  const int wheelGap = 8;
  const int frameBorder = 2;
  const int wheelStepX =
    symbol.width + frameBorder * 2 + wheelGap;
  const int firstCenterX =
    atX + frameBorder + symbol.width / 2;
  const int lastCenterX =
    firstCenterX + (WheelBox::WheelCount - 1) * wheelStepX;
  const int firstCenterY =
    atY + frameBorder + symbol.height / 2;
  const int middleCenterY = firstCenterY + symbol.height;
  const int lastCenterY = middleCenterY + symbol.height;

  _display.setDrawColor(1);
  if (wheelBox.bet() >= 2) {
    _display.drawLine(
      firstCenterX, firstCenterY, lastCenterX, firstCenterY
    );
    _display.drawLine(
      firstCenterX, lastCenterY, lastCenterX, lastCenterY
    );
  }
  _display.drawLine(
    firstCenterX, middleCenterY, lastCenterX, middleCenterY
  );
  if (wheelBox.bet() >= 3) {
    _display.drawLine(
      firstCenterX, firstCenterY, lastCenterX, lastCenterY
    );
    _display.drawLine(
      firstCenterX, lastCenterY, lastCenterX, firstCenterY
    );
  }

  _display.setDrawColor(0);
  for (int i = 0; i < WheelBox::WheelCount; ++i) {
    const int frameX = atX + i * wheelStepX;
    _display.drawBox(
      frameX + 1, atY + 1,
      symbol.width + 2, symbol.height * 3 + 2
    );
  }
  _display.setDrawColor(1);

  for (int i = 0; i < WheelBox::WheelCount; ++i) {
    draw(wheelBox.wheelAt(i), atX + i * wheelStepX, atY);
  }
}

void Display::drawCreditAndPayout(unsigned long credit, int payout) {
  char creditText[5];
  char payoutText[5];

  snprintf(creditText, sizeof(creditText), "%04lu", credit);
  snprintf(payoutText, sizeof(payoutText), "%04d", payout);

  const int leftCenterX = SCREEN_WIDTH / 4;
  const int rightCenterX = leftCenterX * 3;

  _display.setFont(U8G_FONT_SIZES[1]);
  print(
    "CREDIT", 1,
    leftCenterX - _display.getStrWidth("CREDIT") / 2,
    10
  );
  print(
    "PAYOUT", 1,
    rightCenterX - _display.getStrWidth("PAYOUT") / 2,
    10
  );

  _display.setFont(U8G_FONT_SIZES[3]);
  print(
    creditText, 3,
    leftCenterX - _display.getStrWidth(creditText) / 2,
    26
  );
  print(
    payoutText, 3,
    rightCenterX - _display.getStrWidth(payoutText) / 2,
    26
  );
}
