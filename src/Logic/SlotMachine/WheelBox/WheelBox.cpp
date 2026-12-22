#include "WheelBox.h"

#include "../../../Constants/Symbols.h"

WheelBox::WheelBox()
    : wheels{
          Wheel(wheel1Symbols, sizeof(wheel1Symbols) / sizeof(wheel1Symbols[0])),
          Wheel(wheel2Symbols, sizeof(wheel2Symbols) / sizeof(wheel2Symbols[0])),
          Wheel(wheel3Symbols, sizeof(wheel3Symbols) / sizeof(wheel3Symbols[0])),
      },
      nextWheelToStop(0),
      betCoins(1),
      mode(Mode::Good),
      lastPayout(0) {}

bool WheelBox::setBet(int coins) {
    if (coins < 1 || coins > 3) {
        return false;
    }

    betCoins = coins;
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
            enforceModeOnThirdWheel();
            lastPayout = calculatePayout();
        }
    }
}

const Wheel& WheelBox::wheelAt(int index) const {
    return wheels[index];
}

int WheelBox::bet() const {
    return betCoins;
}

int WheelBox::payout() const {
    return lastPayout;
}

int WheelBox::calculatePayout() const {
    return calculatePayout(mode);
}

int WheelBox::calculatePayout(Mode payoutMode) const {
    if (payoutMode == Mode::Bad) {
        return 0;
    }

    if (betCoins == 3) {
        const int firstDiagonalPayout =
            payoutForLine(1, 0, -1, payoutMode);
        if (firstDiagonalPayout > 0) {
            return firstDiagonalPayout;
        }

        const int secondDiagonalPayout =
            payoutForLine(-1, 0, 1, payoutMode);
        if (secondDiagonalPayout > 0) {
            return secondDiagonalPayout;
        }
    }

    if (betCoins >= 2) {
        const int topPayout = payoutForLine(-1, -1, -1, payoutMode);
        if (topPayout > 0) {
            return topPayout;
        }

        const int bottomPayout = payoutForLine(1, 1, 1, payoutMode);
        if (bottomPayout > 0) {
            return bottomPayout;
        }
    }

    return payoutForLine(0, 0, 0, payoutMode);
}

int WheelBox::payoutForLine(
    int firstRow,
    int secondRow,
    int thirdRow,
    Mode payoutMode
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

    if (payoutMode == Mode::Good && (&first == &seven || &first == &bar)) {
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

void WheelBox::enforceModeOnThirdWheel() {
    const int maximumAdvances = wheels[2].symbolCount();
    if (mode == Mode::Bad) {
        for (int advance = 0; advance < maximumAdvances; ++advance) {
            if (calculatePayout(Mode::Super) == 0) {
                return;
            }

            wheels[2].advanceSymbols(1);
        }
        return;
    }

    if (mode == Mode::Good) {
        int ordinaryWinSearchesRemaining = 4;
        for (int advance = 0; advance < maximumAdvances; ++advance) {
            const int unrestrictedPayout = calculatePayout(Mode::Super);
            if (
                unrestrictedPayout == 0 ||
                (unrestrictedPayout != 100 && unrestrictedPayout != 300)
            ) {
                if (calculatePayout(Mode::Good) > 0) {
                    return;
                }

                if (ordinaryWinSearchesRemaining == 0) {
                    return;
                }
                --ordinaryWinSearchesRemaining;
            }

            wheels[2].advanceSymbols(1);
        }
        return;
    }

    if (calculatePayout(Mode::Super) > 0) {
        return;
    }
    for (int attempt = 0; attempt < 4; ++attempt) {
        wheels[2].advanceSymbols(1);
        if (calculatePayout(Mode::Super) > 0) {
            return;
        }
    }
}
