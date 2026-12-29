#line 1 "/home/mike/code/chgame/roguecrystals/CrystalRewards.cpp"
#include "CrystalRewards.h"
#include "SeedRandom.h"

namespace rogue {

CrystalOffers rollCrystalOffers(uint32_t seed, uint8_t room, Starter first,
                                Starter second, const Passives &passives) {
    CrystalId eligible[RewardCrystalCount];
    uint8_t count = 0;
    for (CrystalId crystal = 0; crystal < RewardCrystalCount; ++crystal) {
        if (isPassiveCrystal(crystal) ? passives.has(crystalPassive(crystal))
                                      : Starter(crystal) == first || Starter(crystal) == second)
            continue;
        eligible[count++] = crystal;
    }

    Random random{seed ^ (0x51e124bbu * (room + 1))};
    CrystalOffers offers{};
    while (offers.count < 2 && count) {
        const uint8_t index = random.pick(count);
        offers.choices[offers.count++] = eligible[index];
        eligible[index] = eligible[--count];
    }
    return offers;
}

}
