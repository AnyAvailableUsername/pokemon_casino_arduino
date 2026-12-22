#pragma once

#include <stdint.h>

#include "../../Constants/GameSettings.h"
#include "WheelBox/WheelBox.h"

class SlotMachineGame {
public:
    enum class State {
        Ready,
        Spinning,
        OutOfCoins
    };

    explicit SlotMachineGame(
        WheelBox& wheelBox,
        uint32_t startingCoins = StartingCoinBalance
    );

    void begin();
    void adjustBet(int direction);
    void pressButton();
    void update(unsigned long timePassedMs);

    uint32_t coins() const;
    int bet() const;
    int payout() const;
    WheelBox::Mode mode() const;
    State state() const;

private:
    WheelBox::Mode chooseMode();
    void finishSpin();

    WheelBox& wheelBox;
    uint32_t initialCoinBalance;
    uint32_t coinBalance;
    uint8_t luckyStreakWinsRemaining;
    int currentBet;
    int stoppedWheelCount;
    int lastPayout;
    WheelBox::Mode currentMode;
    State currentState;
    bool superModeActive;
};
