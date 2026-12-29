#line 1 "/home/mike/code/chgame/roguecrystals/SeedRandom.h"
#pragma once

#include <stdint.h>

namespace rogue {

struct Random {
    uint32_t state;

    uint32_t next() {
        state += 0x9e3779b9u;
        uint32_t value = state;
        value = (value ^ (value >> 16)) * 0x21f0aaadu;
        value = (value ^ (value >> 15)) * 0x735a2d97u;
        return value ^ (value >> 15);
    }

    uint8_t pick(uint8_t count) {
        return uint8_t(next() % count);
    }
};

}
