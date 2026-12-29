#line 1 "/home/mike/code/chgame/roguecrystals/Enemy.h"
#pragma once

#include "Spells.h"

namespace rogue {

constexpr uint8_t GrandEnemyMax = 10;
constexpr uint8_t RoomEnemyCount = GrandEnemyMax + 1;  // One slot for the second split blob.
constexpr int16_t GrandAggroRange = 48;
constexpr uint8_t GuardianHP = 24;
constexpr uint8_t BroodHP = 30;
constexpr uint8_t BulwarkHP = 26;
constexpr uint8_t HierophantHP = 24;
constexpr int16_t GuardianRadius = 10;
constexpr uint8_t ClubRecoveryFrames = 32;
constexpr uint8_t SquireRecoveryFrames = 38;
constexpr uint8_t WispBlinkFrames = 24;
constexpr uint8_t AdeptRecoveryFrames = 88;
constexpr uint8_t RuneBurstFrames = 6;
constexpr uint8_t RuneRadius = 12;
constexpr int16_t HuskPuddleX = 7;
constexpr int16_t HuskPuddleY = 4;
enum class EnemyKind : uint8_t { Goblin, Bat, Sling, Slime, Blob, Guardian, Crawler, BrineSpitter, Larva, Brood, Bulwark, Hierophant, Sentinel, Archer, Squire, Wisp, Adept, Skater, Husk };

constexpr EnemyKind CisternRoster[] = {
    EnemyKind::Crawler, EnemyKind::BrineSpitter, EnemyKind::Larva, EnemyKind::Skater, EnemyKind::Husk
};
constexpr EnemyKind KeepRoster[] = {
    EnemyKind::Sentinel, EnemyKind::Archer, EnemyKind::Squire, EnemyKind::Wisp, EnemyKind::Adept
};

struct SpellPower {
    uint8_t pickups;
    uint8_t damageTenths;
};
extern SpellPower spellPower;

struct Enemy {
    EnemyKind kind;
    int16_t x, y;
    uint8_t hp, windup, recovery, chill, rimeChill, frozen, freezeImmunity, burn, flash, charged, fractured, displaced, snare;
    uint16_t venom;
    uint8_t nextVenomTick;
    int8_t facing;
    bool alert, stoneReflected, directKilled, wardenShot;
    uint8_t swoop, stoneLife, emerging, guardianShots, broodBatches, broodTimer, guardFlash, huskPuddle;
    int16_t stoneX, stoneY;
    int8_t velocityX, velocityY, fractionX, fractionY;

    void spawn(EnemyKind type, int16_t spawnX, int16_t spawnY, const Explorer &mage, bool startsAlert);
    bool tick(const RoomTemplate &room, const Explorer &mage, uint32_t frame);
    bool tickGoblin(const RoomTemplate &room, int16_t dx, int16_t dy, uint32_t frame);
    bool tickBat(const RoomTemplate &room, const Explorer &mage, int16_t dx, int16_t dy,
                 uint32_t frame);
    bool tickSling(const RoomTemplate &room, const Explorer &mage, int16_t dx, int16_t dy,
                   uint32_t frame);
    bool tickAdept(const RoomTemplate &room, const Explorer &mage, uint32_t frame);
    bool tickWisp(const RoomTemplate &room, const Explorer &mage, uint32_t frame);
    bool tickSlime(const RoomTemplate &room, int16_t dx, int16_t dy, uint32_t frame);
    void clearChill();
    void endFreeze();
    void reflectStone(int8_t aimX = 0, int8_t aimY = 0);
    bool tickStone(const RoomTemplate &room, const Explorer &mage, Enemy *target = nullptr);
    bool tickGuardian(const RoomTemplate &room, const Explorer &mage, int16_t dx, int16_t dy,
                      uint32_t frame);
    bool boss() const { return kind == EnemyKind::Guardian || kind == EnemyKind::Brood
            || kind == EnemyKind::Bulwark || kind == EnemyKind::Hierophant; }
    bool blockFrom(int16_t sourceX, int16_t sourceY);
    bool touchesMage(const Explorer &mage) const;
    bool slowed() const { return chill || snare; }
    uint8_t movementInterval(uint8_t base) const {
        return snare ? 4 * base : chill ? 2 * base : base;
    }
    bool pushStep(const RoomTemplate &room, int8_t dx, int8_t dy);
    void applyVenom(uint16_t duration);
    void clearVenom();
    void takeDamage(uint8_t amount);
    void hit(Starter spell, uint8_t bonus = 0);
};

void populateEncounter(Enemy (&enemies)[RoomEnemyCount], const Dungeon &dungeon, const Explorer &mage, bool cacheReinforcements = false);
void updateBroodSummons(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room, const Explorer &mage);
bool updateWarden(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room, const Explorer &mage);
void splitDefeatedSlime(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room);

}
