#include "./Display.h"

#include <stdio.h>

bool Drawable::onPage(uint8_t pageId) const {
  return (_pageMask & (1U << pageId)) != 0;
}

Display::Display()
  : _display(U8G2_R1),
    _lastCredit(0),
    _lastPayout(0),
    _hasLastStats(false),
    _dirtyPages(0) {
  _display.getU8g2()->tile_buf_ptr = _pageBuffer;
  _display.getU8g2()->tile_buf_height = 5;
}

bool Display::begin() {
  Wire.begin();
  Wire.setClock(400000);

  _display.begin();

  _display.firstPage();
  do {
    _display.setFont(u8g2_font_6x10_tr);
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
  int x, int y,
  const Drawable& subject,
  uint8_t pageId
) {
  if (!subject.onPage(pageId)) {
    return;
  }

  const char* font =
    size == 3 ? u8g2_font_8x13_tr : u8g2_font_6x10_tr;

  _display.setFont(font);
  _display.drawStr(x, y, str);
}

void Display::print(
  const String& str,
  int size,
  int x, int y,
  const Drawable& subject,
  uint8_t pageId
) {
  print(str.c_str(), size, x, y, subject, pageId);
}

void Display::point(
  int x,
  int y,
  const Drawable& subject,
  uint8_t pageId
) {
  x = constrain(x, 0, SCREEN_WIDTH-1);
  y = constrain(y, 0, SCREEN_HEIGHT-1);

  if (subject.onPage(pageId)) {
    _display.drawPixel(x, y);
  }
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

uint8_t Display::currentPageId() {
  return _display.getBufferCurrTileRow() / 5;
}

void Display::beginFrame(
  WheelBox& wheelBox,
  unsigned long credit,
  int payout
) {
  _dirtyPages = 0;
  if (!_hasLastStats || credit != _lastCredit) {
    _dirtyPages |= 0x03;
  }
  if (!_hasLastStats || payout != _lastPayout) {
    _dirtyPages |= 0x04;
  }
  _lastCredit = credit;
  _lastPayout = payout;
  _hasLastStats = true;

  _dirtyPages |= wheelBox.takeChangedPages();
}

bool Display::pageNeedsDraw(uint8_t pageId) const {
  return (_dirtyPages & (1U << pageId)) != 0;
}

bool Display::skipPage() {
  const uint8_t nextTileRow =
    _display.getBufferCurrTileRow() + _display.getBufferTileHeight();
  if (nextTileRow >= SCREEN_HEIGHT / 8) {
    return false;
  }

  _display.setBufferCurrTileRow(nextTileRow);
  return true;
}

void Display::draw(
  const Wheel& wheel,
  bool smoothAnimation,
  uint8_t pageId,
  long timePassedMs,
  int atX,
  int atY
) {
  if (!wheel.onPage(pageId)) {
    return;
  }

  const int viewportX = atX + 2;
  const int viewportY = atY + 2;
  const float wheelPosition =
    wheel.wheelPosition(timePassedMs, smoothAnimation);
  const int firstIndex = static_cast<int>(wheelPosition);
  const float offset = wheelPosition - firstIndex;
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
    const bool overlapsViewport =
      symbolY < viewportY + viewportHeight &&
      symbolY + symbol.height > viewportY;
    if (overlapsViewport) {
      _display.drawXBMP(
        symbolX, symbolY,
        symbol.width, symbol.height,
        symbol.bitmap
      );
    }
  }

  _display.setMaxClipWindow();
}

void Display::draw(
  const WheelBox& wheelBox,
  uint8_t pageId,
  long timePassedMs,
  int atX,
  int atY
) {
  const Symbol& symbol = wheelBox.wheelAt(0).symbolAt(0);
  const int wheelGap = 4;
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
    draw(
      wheelBox.wheelAt(i),
      wheelBox.isActiveWheel(i),
      pageId,
      timePassedMs,
      atX + i * wheelStepX,
      atY
    );
  }
}

void Display::drawCreditAndPayout(
  unsigned long credit,
  int payout,
  uint8_t pageId
) {
  char creditText[5];
  char payoutText[5];
  snprintf(creditText, sizeof(creditText), "%04lu", credit);
  snprintf(payoutText, sizeof(payoutText), "%04d", payout);

  const int leftCenterX = SCREEN_WIDTH / 4;
  const int rightCenterX = leftCenterX * 3;

  const Drawable creditLabelPages(0x03);
  const Drawable payoutLabelPages(0x06);
  const Drawable creditValuePages(0x03);
  const Drawable payoutValuePages(0x04);

  _display.setFont(u8g2_font_6x10_tr);
  const int creditLabelWidth = _display.getStrWidth("CREDIT");
  const int payoutLabelWidth = _display.getStrWidth("PAYOUT");
  print(
    "CREDIT", 1,
    leftCenterX - creditLabelWidth / 2,
    10,
    creditLabelPages,
    pageId
  );
  print(
    "PAYOUT", 1,
    rightCenterX - payoutLabelWidth / 2,
    10,
    payoutLabelPages,
    pageId
  );

  _display.setFont(u8g2_font_8x13_tr);
  const int creditValueWidth = _display.getStrWidth(creditText);
  const int payoutValueWidth = _display.getStrWidth(payoutText);
  print(
    creditText, 3,
    leftCenterX - creditValueWidth / 2,
    26,
    creditValuePages,
    pageId
  );
  print(
    payoutText, 3,
    rightCenterX - payoutValueWidth / 2,
    26,
    payoutValuePages,
    pageId
  );
}
