#line 1 "/home/mike/code/chgame/roguecrystals/CrystalRewards.h"
#pragma once

#include "Passives.h"
#include "Spells.h"

namespace rogue {

// Active IDs come first, followed by the passives in inventory order.
using CrystalId = uint8_t;
constexpr uint8_t RewardCrystalCount = SpellCount + uint8_t(Passive::Count);
constexpr bool isPassiveCrystal(CrystalId crystal) { return crystal >= SpellCount; }
constexpr Passive crystalPassive(CrystalId crystal) { return Passive(crystal - SpellCount); }

struct CrystalOffers {
    CrystalId choices[2];
    uint8_t count;
};

CrystalOffers rollCrystalOffers(uint32_t seed, uint8_t room, Starter first,
                                Starter second, const Passives &passives);

}
