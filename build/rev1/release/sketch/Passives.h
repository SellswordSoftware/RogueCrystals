#line 1 "/home/mike/code/chgame/roguecrystals/Passives.h"
#pragma once

#include "Reactions.h"

namespace rogue {

struct Enemy;

enum class Passive : uint8_t { RimeHalo, StaticPearl, SeedHusk, Faultstone, EmberGlass, JetShard, SporeBead, Count };
static_assert(uint8_t(Passive::Count) <= 8, "Passives must fit in the inventory mask");
constexpr uint8_t RimeHaloRadius = 29;
constexpr uint8_t RimeHaloPulseFrames = 14;
constexpr uint8_t StaticPearlRadius = 38;
constexpr uint8_t StaticPearlFlashFrames = 10;
constexpr uint8_t SporeBeadRadius = 32;

struct Passives {
    uint8_t owned, emberCasts;
    uint8_t rimeCooldown, rimePulse;
    uint8_t pearlCooldown;
    ReactionJump pearlFlash;
    uint8_t huskCooldown;
    BriarPatch huskPatch;
    uint8_t sporeCooldown;
    ReactionBurst sporePulse;

    bool has(Passive crystal) const;
    void take(Passive crystal);
    bool beginEmberCast();
    void clearRoom();
    void plantFromKills(Enemy *enemies, uint8_t count);
    void tickRime(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count);
    void tickPearl(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count);
    void tickSpore(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count);
    void tick(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count);
};

}
