#line 1 "/home/mike/code/chgame/roguecrystals/Reactions.h"
#pragma once

#include "Dungeon.h"

namespace rogue {

struct Enemy;

enum class BurstKind : uint8_t { Steam, Impact, Mine, Flashover, Stone, Briar, Venom };
struct ReactionBurst {
    int16_t x, y;
    uint8_t radius, remaining;
    BurstKind kind;
};

enum class JumpKind : uint8_t { Lightning, Flame, Ice, Grit, Vine, Venom };
struct ReactionJump {
    int16_t x, y, targetX, targetY;
    uint8_t remaining;
    JumpKind kind;
};

struct SparkMine {
    int16_t x, y;
    uint8_t fuse;
};
struct HotTile {
    int16_t x, y;
    uint8_t remaining, radius;
    uint16_t targetsHit;
};
struct BriarPatch {
    int16_t x, y;
    uint8_t remaining, radius;
    uint16_t targetsHit;
};
struct SporeTrail {
    int16_t x, y, endX, endY;
    uint8_t remaining;
    uint16_t targetsHit;
};
uint8_t fireSetup(const Enemy &target);
void tickBriarPatch(BriarPatch &patch, Enemy *enemies, uint8_t count, const RoomTemplate &room);

struct StoneScatter {
    int16_t x, y;
    int8_t dx, dy;
    uint8_t rays, depth;
    uint16_t targetsHit;
};
void scatterPosition(const StoneScatter &scatter, uint8_t ray, uint8_t depth, int16_t &x, int16_t &y);

constexpr uint8_t SparkMineFuse = 30;
constexpr uint8_t ReactionBurstFrames = 14;

struct Reactions {
    ReactionBurst burst;
    uint8_t triggered;
    ReactionJump jump, secondShard;
    SparkMine mines[3];
    HotTile hotTiles[2];
    BriarPatch briar;
    StoneScatter scatter;
    SporeTrail sporeTrails[2];

    void tick(Enemy *enemies, uint8_t count, const RoomTemplate &room);
    uint16_t arcHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                int8_t dx, int8_t dy, uint16_t excluded = 0);
    void iceHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                int8_t dx, int8_t dy, bool newlyFrozen);
    void plantBriar(int16_t x, int16_t y);
    void natureHit(Enemy &target, uint8_t index);
    void scattershot(const Enemy &target, uint8_t index, int8_t dx, int8_t dy);
    void earthHit(Enemy &target, const RoomTemplate &room, int8_t dx, int8_t dy);
    void fireHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                 bool &toxicFlareEmitted, uint8_t setup = 0xff);
    void galeHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                 int8_t dx, int8_t dy, uint8_t pushDistance, bool &gritEmitted, bool &uprooted);
};

}
