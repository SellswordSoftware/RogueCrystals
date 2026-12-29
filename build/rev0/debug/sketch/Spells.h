#line 1 "/home/mike/code/chgame/roguecrystals/Spells.h"
#pragma once

#include "Dungeon.h"
#include "Reactions.h"

namespace rogue {

enum class Starter : uint8_t { Ice, Fire, Gale, Arc, Earth, Nature, Poison, Count };
constexpr uint8_t StarterCount = uint8_t(Starter::Arc);
constexpr uint8_t SpellCount = uint8_t(Starter::Count);
constexpr uint8_t SpellFrameRate = 60;

struct SpellSpec {
    const char *name;
    const char *description;
    uint8_t cooldown;
    uint8_t duration;
    uint8_t range;
};

extern const SpellSpec Spells[SpellCount];

struct Enemy;
struct Scenery;
struct Passives;

struct CastEffect {
    int16_t x, y;
    int8_t dx, dy;
    uint8_t remaining;
    uint16_t targetsHit, thornHits;
    uint8_t thornRays, thornDepth, travel, flightCarry;
    bool gritEmitted, uprooted, toxicFlareEmitted, needle, faultstone, ember, jet, twinDraft;
};

constexpr bool isBolt(Starter spell) { return spell == Starter::Ice || spell == Starter::Arc || spell == Starter::Earth || spell == Starter::Nature || spell == Starter::Poison; }

struct SpellCast {
    Starter starter;
    int8_t aimX, aimY;
    uint8_t cooldown, cooldownLength, tempo;
    CastEffect effects[2];
    Reactions reactions;

    void begin(Starter choice);
    void face(int8_t dx, int8_t dy);
    void tick(const Explorer &mage, const RoomTemplate &room, bool held, Enemy *enemies = nullptr,
              uint8_t enemyCount = 0, Scenery *scenery = nullptr, Passives *passives = nullptr);
    bool addTempo();
    void clearRoom();
};

void thornPosition(const CastEffect &effect, uint8_t ray, uint8_t depth, int16_t &x, int16_t &y);
int16_t fanReach(const SpellSpec &spell, const CastEffect &effect);
uint8_t fanSpread(Starter spell, const CastEffect &effect);
bool spellFootprintOpen(const RoomTemplate &room, int16_t x, int16_t y, int16_t radius = 4);
bool spellPathOpen(const RoomTemplate &room, int16_t x, int16_t y, int16_t dx, int16_t dy);
bool spellPointOpen(const RoomTemplate &room, int16_t x, int16_t y);

}
