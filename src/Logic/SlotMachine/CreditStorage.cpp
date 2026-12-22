#include "CreditStorage.h"

#include <EEPROM.h>

#include "../../Constants/GameSettings.h"

uint32_t CreditStorage::load(uint32_t defaultCredit) {
    uint16_t credit;
    EEPROM.get(0, credit);

    if (credit <= MaximumCoinBalance) {
        return credit;
    }

    save(defaultCredit);
    return defaultCredit;
}

void CreditStorage::save(uint32_t credit) {
    if (credit > MaximumCoinBalance) {
        credit = MaximumCoinBalance;
    }

    EEPROM.put(0, static_cast<uint16_t>(credit));
}
