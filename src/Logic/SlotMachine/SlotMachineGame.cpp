#include "SlotMachineGame.h"

#include <Arduino.h>

#include "CreditStorage.h"

SlotMachineGame::SlotMachineGame(
    WheelBox& wheelBox,
    uint32_t startingCoins
)
    : wheelBox(wheelBox),
      initialCoinBalance(
          startingCoins > MaximumCoinBalance
              ? MaximumCoinBalance
              : startingCoins
      ),
      coinBalance(initialCoinBalance),
      luckyStreakWinsRemaining(0),
      currentBet(1),
      stoppedWheelCount(0),
      lastPayout(0),
      currentMode(WheelBox::Mode::Bad),
      currentState(State::Ready),
      superModeActive(false) {}

void SlotMachineGame::begin() {
    coinBalance = CreditStorage::load(initialCoinBalance);
    if (coinBalance == 0) {
        coinBalance = initialCoinBalance;
        CreditStorage::save(coinBalance);
    }
    luckyStreakWinsRemaining = 0;
    currentBet = 1;
    stoppedWheelCount = 0;
    lastPayout = 0;
    currentMode = WheelBox::Mode::Bad;
    currentState = State::Ready;
    superModeActive = false;
    wheelBox.setBet(currentBet);
}

void SlotMachineGame::adjustBet(int direction) {
    if (currentState != State::Ready || coinBalance == 0) {
        return;
    }

    const int maximumBet = coinBalance < 3
        ? static_cast<int>(coinBalance)
        : 3;

    const int previousBet = currentBet;
    if (direction > 0 && currentBet < maximumBet) {
        ++currentBet;
    } else if (direction < 0 && currentBet > 1) {
        --currentBet;
    }

    if (currentBet != previousBet) {
        wheelBox.setBet(currentBet);
    }
}

void SlotMachineGame::pressButton() {
    if (currentState == State::Ready) {
        if (coinBalance < static_cast<uint32_t>(currentBet)) {
            currentState = State::OutOfCoins;
            return;
        }

        coinBalance -= currentBet;
        CreditStorage::save(coinBalance);
        lastPayout = 0;
        stoppedWheelCount = 0;
        currentMode = chooseMode();
        wheelBox.setBet(currentBet);
        wheelBox.setMode(currentMode);
        wheelBox.start();
        currentState = State::Spinning;
        return;
    }

    if (currentState != State::Spinning) {
        return;
    }

    wheelBox.stopNextWheel();
    ++stoppedWheelCount;

    if (stoppedWheelCount == WheelBox::WheelCount) {
        finishSpin();
    }
}

void SlotMachineGame::update(unsigned long timePassedMs) {
    if (currentState == State::Spinning) {
        wheelBox.spin(timePassedMs);
    }
}

uint32_t SlotMachineGame::coins() const {
    return coinBalance;
}

int SlotMachineGame::bet() const {
    return currentBet;
}

int SlotMachineGame::payout() const {
    return lastPayout;
}

WheelBox::Mode SlotMachineGame::mode() const {
    return currentMode;
}

SlotMachineGame::State SlotMachineGame::state() const {
    return currentState;
}

WheelBox::Mode SlotMachineGame::chooseMode() {
    if (superModeActive) {
        return WheelBox::Mode::Super;
    }

    if (luckyStreakWinsRemaining > 0) {
        return WheelBox::Mode::Good;
    }

    const long roll = random(256);
    if (roll == 0) {
        luckyStreakWinsRemaining = 60;
        return currentMode;
    }

    if (roll > 253) {
        superModeActive = true;
        return WheelBox::Mode::Super;
    }

    // This is the regular-machine probability from the mechanics reference.
    if (random(52) < 3) {
        return WheelBox::Mode::Good;
    }

    return WheelBox::Mode::Bad;
}

void SlotMachineGame::finishSpin() {
    lastPayout = wheelBox.payout();
    const uint32_t winnings = static_cast<uint32_t>(lastPayout);
    if (coinBalance > MaximumCoinBalance - winnings) {
        coinBalance = MaximumCoinBalance;
    } else {
        coinBalance += winnings;
    }
    if (coinBalance == 0) {
        coinBalance = initialCoinBalance;
    }
    CreditStorage::save(coinBalance);
    if (lastPayout == 100) {
        superModeActive = false;
    } else if (lastPayout == 300) {
        luckyStreakWinsRemaining = 0;
        if (random(2) == 0) {
            superModeActive = false;
        }
    } else if (
        (lastPayout == 8 || lastPayout == 15) &&
        luckyStreakWinsRemaining > 0
    ) {
        --luckyStreakWinsRemaining;
    }

    const int maximumBet = coinBalance < 3
        ? static_cast<int>(coinBalance)
        : 3;
    if (currentBet > maximumBet) {
        currentBet = maximumBet;
        wheelBox.setBet(currentBet);
    }

    currentState = coinBalance == 0 ? State::OutOfCoins : State::Ready;
}
