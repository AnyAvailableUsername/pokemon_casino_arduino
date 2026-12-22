#include "WheelBox.h"

#include "../../../Constants/Symbols.h"

WheelBox::WheelBox()
    : wheels{
          Wheel(wheel1Symbols, sizeof(wheel1Symbols) / sizeof(wheel1Symbols[0])),
          Wheel(wheel2Symbols, sizeof(wheel2Symbols) / sizeof(wheel2Symbols[0])),
          Wheel(wheel3Symbols, sizeof(wheel3Symbols) / sizeof(wheel3Symbols[0])),
      },
      nextWheelToStop(0),
      bet(1),
      mode(Mode::Good),
      lastPayout(0) {}

bool WheelBox::setBet(int coins) {
    if (coins < 1 || coins > 3) {
        return false;
    }

    bet = coins;
    return true;
}

void WheelBox::setMode(Mode newMode) {
    mode = newMode;
}

void WheelBox::start() {
    nextWheelToStop = 0;
    lastPayout = 0;
    for (int i = 0; i < WheelCount; ++i) {
        wheels[i].start();
    }
}

void WheelBox::spin(unsigned long timePassedMs) {
    for (int i = 0; i < WheelCount; ++i) {
        wheels[i].spin(timePassedMs);
    }
}

void WheelBox::stopNextWheel() {
    if (nextWheelToStop < WheelCount) {
        wheels[nextWheelToStop].stop();
        ++nextWheelToStop;
        if (nextWheelToStop == WheelCount) {
            lastPayout = calculatePayout();
        }
    }
}

const Wheel& WheelBox::wheelAt(int index) const {
    return wheels[index];
}

int WheelBox::payout() const {
    return lastPayout;
}

int WheelBox::calculatePayout() const {
    if (mode == Mode::Bad) {
        return 0;
    }

    if (bet == 3) {
        const int firstDiagonalPayout = payoutForLine(1, 0, -1);
        if (firstDiagonalPayout > 0) {
            return firstDiagonalPayout;
        }

        const int secondDiagonalPayout = payoutForLine(-1, 0, 1);
        if (secondDiagonalPayout > 0) {
            return secondDiagonalPayout;
        }
    }

    if (bet >= 2) {
        const int topPayout = payoutForLine(-1, -1, -1);
        if (topPayout > 0) {
            return topPayout;
        }

        const int bottomPayout = payoutForLine(1, 1, 1);
        if (bottomPayout > 0) {
            return bottomPayout;
        }
    }

    return payoutForLine(0, 0, 0);
}

int WheelBox::payoutForLine(
    int firstRow,
    int secondRow,
    int thirdRow
) const {
    const Symbol& first =
        wheels[0].symbolAt(static_cast<int>(wheels[0].wheelPosition()) + firstRow);
    const Symbol& second =
        wheels[1].symbolAt(static_cast<int>(wheels[1].wheelPosition()) + secondRow);
    const Symbol& third =
        wheels[2].symbolAt(static_cast<int>(wheels[2].wheelPosition()) + thirdRow);

    if (&first != &second || &second != &third) {
        return 0;
    }

    if (mode == Mode::Good && (&first == &seven || &first == &bar)) {
        return 0;
    }

    if (&first == &seven) {
        return 300;
    }
    if (&first == &bar) {
        return 100;
    }
    if (&first == &cherries) {
        return 8;
    }
    return 15;
}
