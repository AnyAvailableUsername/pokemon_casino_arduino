#pragma once

#include <stdint.h>

class CreditStorage {
public:
    static uint32_t load(uint32_t defaultCredit);
    static void save(uint32_t credit);
};
