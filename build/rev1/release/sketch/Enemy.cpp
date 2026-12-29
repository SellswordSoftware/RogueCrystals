#line 1 "/home/mike/code/chgame/roguecrystals/Enemy.cpp"
#include "Enemy.h"
#include "Sounds.h"
#include "SeedRandom.h"
#include <stdlib.h>

namespace rogue {

SpellPower spellPower;

static int longestAxis(int dx, int dy) {
    return abs(dx) > abs(dy) ? abs(dx) : abs(dy);
}

void Enemy::spawn(EnemyKind type, int spawnX, int spawnY, const Explorer &mage, bool startsAlert) {
    *this = {};
    kind = type;
    x = spawnX;
    y = spawnY;
    alert = startsAlert;
    hp = kind == EnemyKind::Guardian ? GuardianHP : kind == EnemyKind::Brood ? BroodHP
        : kind == EnemyKind::Bulwark ? BulwarkHP : kind == EnemyKind::Hierophant ? HierophantHP
        : kind == EnemyKind::Larva ? 2 : kind == EnemyKind::Bat || kind == EnemyKind::Crawler ? 4 : 6;
    if (kind == EnemyKind::Brood) {
        broodBatches = 3;
        broodTimer = 100;
    }
    if (kind != EnemyKind::Goblin && kind != EnemyKind::Sentinel)
        recovery = 24;
    facing = mage.x < x ? -1 : 1;
}

bool Enemy::touchesMage(const Explorer &mage) const {
    if (!boss() || !hp || emerging)
        return false;
    const int dx = mage.x - x;
    const int dy = mage.y - y;
    constexpr int radius = GuardianRadius + MageRadius;
    return abs(dx) <= radius && abs(dy) <= radius && dx * dx + dy * dy <= radius * radius;
}

bool Enemy::tick(const RoomTemplate &room, const Explorer &mage, uint32_t frame) {
    if (!hp)
        return false;
    if (emerging) {
        --emerging;
        return false;
    }
    if (flash)
        --flash;
    if (guardFlash)
        --guardFlash;
    if (charged)
        --charged;
    if (fractured)
        --fractured;
    if (displaced)
        --displaced;
    if (snare)
        --snare;
    if (burn && --burn % 60 == 0) {
        takeDamage(1);
        if (!hp)
            return false;
    }
    if (venom) {
        --venom;
        if (--nextVenomTick == 0) {
            nextVenomTick = SpellFrameRate;
            takeDamage(1);
            if (!hp)
                return false;
        }
        if (!venom)
            nextVenomTick = 0;
    }
    const bool puddleHit = huskPuddle && --huskPuddle
        && abs(mage.x - stoneX) <= HuskPuddleX && abs(mage.y - stoneY) <= HuskPuddleY;
    if (frozen) {
        if (--frozen == 0)
            endFreeze();
        return puddleHit;
    }
    if (freezeImmunity)
        --freezeImmunity;
    if (chill)
        --chill;
    if (rimeChill)
        --rimeChill;

    const int dx = mage.x - x;
    const int dy = mage.y - y;
    if (!alert) {
        if (int32_t(dx) * dx + int32_t(dy) * dy > GrandAggroRange * GrandAggroRange)
            return false;
        alert = true;
    }
    switch (kind) {
    case EnemyKind::Hierophant: return false;
    case EnemyKind::Wisp: return tickWisp(room, mage, frame);
    case EnemyKind::Adept: return tickAdept(room, mage, frame);
    case EnemyKind::Bulwark:
    case EnemyKind::Guardian: return tickGuardian(room, mage, dx, dy, frame);
    case EnemyKind::Skater:
    case EnemyKind::Sentinel:
    case EnemyKind::Bat:
    case EnemyKind::Crawler: return tickBat(room, mage, dx, dy, frame);
    case EnemyKind::Husk: return tickSling(room, mage, dx, dy, frame) || puddleHit;
    case EnemyKind::Sling:
    case EnemyKind::Archer:
    case EnemyKind::BrineSpitter:
    case EnemyKind::Brood: return tickSling(room, mage, dx, dy, frame);
    case EnemyKind::Squire:
    case EnemyKind::Goblin: return tickGoblin(room, dx, dy, frame);
    case EnemyKind::Slime:
    case EnemyKind::Blob:
    case EnemyKind::Larva: return tickSlime(room, dx, dy, frame);
    }
    return false;
}

// Resolve X first so an enemy can slide along a wall on the other axis.
[[gnu::noinline]] static void stepEnemy(Enemy &enemy, const RoomTemplate &room, int8_t dx, int8_t dy) {
    if (spellFootprintOpen(room, enemy.x + dx, enemy.y))
        enemy.x += dx;
    if (spellFootprintOpen(room, enemy.x, enemy.y + dy))
        enemy.y += dy;
}

bool Enemy::tickGoblin(const RoomTemplate &room, int dx, int dy, uint32_t frame) {
    const bool squire = kind == EnemyKind::Squire;
    if (windup) {
        if (--windup)
            return false;
        recovery = squire ? SquireRecoveryFrames : ClubRecoveryFrames;
        if (squire)
            return dx * facing >= -2 && abs(dx) <= 18 && abs(dy) <= 15
                && spellPathOpen(room, x, y, dx, dy);
        return abs(dx) <= 12 && abs(dy) <= 12;
    }
    if (recovery) {
        --recovery;
        return false;
    }
    if (dx)
        facing = dx < 0 ? -1 : 1;
    if (abs(dx) <= (squire ? 14 : 10) && abs(dy) <= (squire ? 12 : 10)
        && (!squire || spellPathOpen(room, x, y, dx, dy))) {
        windup = squire ? 26 : 24;
        return false;
    }
    if (frame % movementInterval(squire ? 5 : 3))
        return false;
    const int8_t stepX = (dx > 0) - (dx < 0);
    const int8_t stepY = (dy > 0) - (dy < 0);
    stepEnemy(*this, room, stepX, stepY);
    return false;
}

bool Enemy::tickBat(const RoomTemplate &room, const Explorer &mage,
                    int dx, int dy, uint32_t frame) {
    const bool sentinel = kind == EnemyKind::Sentinel;
    const bool skater = kind == EnemyKind::Skater;
    const uint8_t lungeFrames = skater ? 19 : sentinel || kind == EnemyKind::Crawler ? 16 : 12;
    const int trigger = skater ? 38 : sentinel ? 27 : 32;
    if (swoop) {
        if (frame % movementInterval(1))
            return false;
        const int nextX = fractionX + velocityX;
        const int nextY = fractionY + velocityY;
        const int targetX = x + nextX / 16;
        const int targetY = y + nextY / 16;
        if (spellFootprintOpen(room, targetX, targetY)) {
            x = targetX;
            y = targetY;
            fractionX = nextX % 16;
            fractionY = nextY % 16;
            --swoop;
        } else {
            swoop = 0;
        }
        const bool hit = abs(mage.x - x) <= 7 && abs(mage.y - y) <= 7;
        if (hit)
            swoop = 0;
        if (!swoop)
            recovery = sentinel ? 54 : 42;
        return hit;
    }
    if (windup) {
        if (--windup == 0)
            swoop = lungeFrames;
        return false;
    }
    if (recovery) {
        --recovery;
        if (skater && recovery > 8 && frame % movementInterval(2) == 0 &&
            !pushStep(room, facing, 0))
            facing = -facing;
        return false;
    }
    if ((sentinel || skater) && dx)
        facing = dx < 0 ? -1 : 1;
    const int longest = longestAxis(dx, dy);
    if (longest > trigger) {
        if (frame % movementInterval(5) == 0) {
            const int8_t stepX = (dx > 0) - (dx < 0);
            const int8_t stepY = (dy > 0) - (dy < 0);
            stepEnemy(*this, room, stepX, stepY);
        }
        return false;
    }
    if (!longest && !sentinel)
        return false;
    const int speed = skater ? 42 : 32;
    velocityX = longest ? dx * speed / longest : speed * facing;
    velocityY = longest ? dy * speed / longest : 0;
    fractionX = fractionY = 0;
    windup = sentinel ? 32 : 24;
    return false;
}

void Enemy::reflectStone(int8_t aimX, int8_t aimY) {
    queueSfx(Sfx::Clack);
    stoneReflected = true;
    if (aimX || aimY) {
        velocityX = 40 * aimX;
        velocityY = 40 * aimY;
        fractionX = fractionY = 0;
    } else {
        velocityX = -velocityX;
        velocityY = -velocityY;
        fractionX = -fractionX;
        fractionY = -fractionY;
    }
    stoneLife = 65;
}

bool Enemy::tickStone(const RoomTemplate &room, const Explorer &mage, Enemy *target) {
    bool hitMage = false;
    if (stoneLife) {
        const int nextX = fractionX + velocityX;
        const int nextY = fractionY + velocityY;
        const int stepX = nextX / 16;
        const int stepY = nextY / 16;
        const Rect &bounds = room.bounds;
        const int targetX = stoneX + stepX;
        const int targetY = stoneY + stepY;
        // Prism bolts cross the throne room columns so they cannot provide permanent cover.
        const bool open = wardenShot
            ? targetX >= bounds.left && targetX <= bounds.right && targetY >= bounds.top && targetY <= bounds.bottom
            : spellPathOpen(room, stoneX, stoneY, stepX, stepY);
        if (!open) {
            stoneLife = 0;
        } else {
            stoneX += stepX;
            stoneY += stepY;
            fractionX = nextX % 16;
            fractionY = nextY % 16;
            --stoneLife;
            if (stoneReflected) {
                Enemy &recipient = target ? *target : *this;
                const int radius = recipient.boss() ? GuardianRadius : 5;
                if (longestAxis(stoneX - recipient.x, stoneY - recipient.y) <= radius) {
                    recipient.takeDamage(2);
                    stoneLife = 0;
                }
            } else {
                hitMage = abs(mage.x - stoneX) <= 4 && abs(mage.y - stoneY) <= 4;
                if (hitMage)
                    stoneLife = 0;
            }
        }
    }
    return hitMage;
}

bool Enemy::tickSling(const RoomTemplate &room, const Explorer &mage,
                      int dx, int dy, uint32_t frame) {
    struct SlingSpec { uint8_t retreat, range, recovery, speed, windup; bool mobile; };
    static constexpr SlingSpec common{26, 70, 115, 40, 23, true};
    static constexpr SlingSpec archer{36, 70, 85, 64, 21, true};
    static constexpr SlingSpec spitter{26, 70, 100, 40, 23, true};
    static constexpr SlingSpec brood{26, 70, 82, 40, 23, false};
    static constexpr SlingSpec huskSpec{26, 58, 115, 18, 23, false};
    const SlingSpec &spec = kind == EnemyKind::Husk ? huskSpec : kind == EnemyKind::Brood ? brood
        : kind == EnemyKind::BrineSpitter ? spitter
        : kind == EnemyKind::Archer || kind == EnemyKind::Wisp ? archer : common;
    const bool husk = kind == EnemyKind::Husk;
    const bool flying = stoneLife != 0;
    const bool hitMage = tickStone(room, mage);
    if (!hp)
        return false;
    if (husk && flying && !stoneLife && !stoneReflected) {
        huskPuddle = 48;
        if (longestAxis(mage.x - stoneX, mage.y - stoneY) <= 20)
            queueSfx(Sfx::Impact);
    }

    if (windup) {
        if (--windup == 0) {
            stoneX = x;
            stoneY = y;
            fractionX = fractionY = 0;
            stoneReflected = false;
            stoneLife = 52;
            recovery = spec.recovery;
            if (kind == EnemyKind::Brood)
                queueSfx(Sfx::Clack);
        }
        return hitMage;
    }
    if (recovery)
        --recovery;
    if (dx)
        facing = dx < 0 ? -1 : 1;
    const int distance = longestAxis(dx, dy);
    const bool retreat = distance < spec.retreat;
    const bool canShoot = !stoneLife && !huskPuddle && !recovery && distance > 0 && distance <= spec.range
        && spellPathOpen(room, x, y, dx, dy);
    const int8_t direction = retreat ? -1 : 1;
    const int8_t stepX = direction * ((dx > 0) - (dx < 0));
    const int8_t stepY = direction * ((dy > 0) - (dy < 0));
    const bool canRetreat = spec.mobile && retreat && ((stepX && spellFootprintOpen(room, x + stepX, y))
                                      || (stepY && spellFootprintOpen(room, x, y + stepY)));
    if (canShoot && !canRetreat) {
        velocityX = dx * spec.speed / distance;
        velocityY = dy * spec.speed / distance;
        windup = spec.windup;
    } else if (spec.mobile && (retreat || distance > spec.range || !spellPathOpen(room, x, y, dx, dy))
               && frame % movementInterval(3) == 0) {
        stepEnemy(*this, room, stepX, stepY);
    }
    return hitMage;
}

bool Enemy::tickAdept(const RoomTemplate &room, const Explorer &mage, uint32_t frame) {
    if (windup) {
        if (--windup)
            return false;
        recovery = AdeptRecoveryFrames;
        const int range = abs(mage.x - stoneX) + abs(mage.y - stoneY);
        if (range <= 20)
            queueSfx(Sfx::Impact);
        return range <= RuneRadius;
    }
    if (recovery) {
        --recovery;
        return false;
    }

    const int dx = mage.x - x;
    const int dy = mage.y - y;
    if (dx)
        facing = dx < 0 ? -1 : 1;
    if (longestAxis(dx, dy) <= 56 && spellPathOpen(room, x, y, dx, dy)) {
        stoneX = mage.x;
        stoneY = mage.y;
        windup = 36;
        queueSfx(Sfx::Warning);
    } else if (frame % movementInterval(5) == 0) {
        stepEnemy(*this, room, (dx > 0) - (dx < 0), (dy > 0) - (dy < 0));
    }
    return false;
}

bool Enemy::tickWisp(const RoomTemplate &room, const Explorer &mage, uint32_t frame) {
    if (windup)
        return tickSling(room, mage, mage.x - x, mage.y - y, frame);

    const bool hitMage = tickStone(room, mage);
    if (!hp || stoneLife)
        return hitMage;
    if (recovery) {
        --recovery;
        return hitMage;
    }

    if (swoop) {
        if (--swoop)
            return hitMage;
        x = stoneX;
        y = stoneY;
    } else {
        static const int8_t offsets[][2] = {
            {-34, 0}, {34, 0}, {0, -34}, {0, 34}, {-26, -26}, {26, -26}, {-26, 26}, {26, 26}
        };
        for (uint8_t i = 0; i < 8; ++i) {
            const auto &offset = offsets[(frame + i) & 7];
            const int targetX = mage.x + offset[0];
            const int targetY = mage.y + offset[1];
            if (longestAxis(targetX - x, targetY - y) < 12 ||
                !spellFootprintOpen(room, targetX, targetY) ||
                !spellPathOpen(room, targetX, targetY, -offset[0], -offset[1]))
                continue;
            stoneX = targetX;
            stoneY = targetY;
            swoop = WispBlinkFrames;
            return hitMage;
        }
    }

    const int dx = mage.x - x;
    const int dy = mage.y - y;
    const int distance = longestAxis(dx, dy);
    if (distance && spellPathOpen(room, x, y, dx, dy)) {
        velocityX = dx * 64 / distance;
        velocityY = dy * 64 / distance;
        windup = 21;
    } else {
        recovery = 24;
    }
    return hitMage;
}

bool Enemy::tickGuardian(const RoomTemplate &room, const Explorer &mage,
                         int dx, int dy, uint32_t frame) {
    const bool hitMage = tickStone(room, mage);
    if (!hp)
        return false;
    if (swoop) {
        if (slowed() && frame % 4 == 0)
            return false;
        const int nextX = fractionX + velocityX;
        const int nextY = fractionY + velocityY;
        const int targetX = x + nextX / 16;
        const int targetY = y + nextY / 16;
        if (spellFootprintOpen(room, targetX, targetY, GuardianRadius)) {
            x = targetX;
            y = targetY;
            fractionX = nextX % 16;
            fractionY = nextY % 16;
            --swoop;
        } else {
            swoop = 0;
        }
        const bool chargeHit = longestAxis(mage.x - x, mage.y - y) <= GuardianRadius + 2;
        if (chargeHit)
            swoop = 0;
        if (!swoop) {
            recovery = 48;
            guardianShots = kind == EnemyKind::Bulwark ? 0 : 3;
        }
        return chargeHit;
    }

    if (windup) {
        if (--windup == 0) {
            queueSfx(Sfx::Clack);
            fractionX = fractionY = 0;
            if (guardianShots) {
                stoneX = x;
                stoneY = y;
                stoneReflected = false;
                stoneLife = 65;
                --guardianShots;
                recovery = guardianShots ? 16 : 52;
            } else if (kind == EnemyKind::Bulwark && !velocityX && !velocityY) {
                recovery = 44;
                return longestAxis(dx, dy) <= 19;
            } else {
                swoop = 25;
            }
        }
        return hitMage;
    }
    if (recovery) {
        --recovery;
        return hitMage;
    }
    if (stoneLife)
        return hitMage;

    queueSfx(Sfx::Warning);
    const int distance = longestAxis(dx, dy);
    if (kind == EnemyKind::Bulwark && distance <= 17) {
        velocityX = velocityY = 0;
        windup = 24;
        return hitMage;
    }
    const int speed = kind == EnemyKind::Bulwark ? 37 : guardianShots ? 40 : 48;
    velocityX = distance ? dx * speed / distance : speed;
    velocityY = distance ? dy * speed / distance : 0;
    windup = guardianShots ? 23 : 36;
    return hitMage;
}

bool Enemy::tickSlime(const RoomTemplate &room, int dx, int dy, uint32_t frame) {
    if (recovery)
        --recovery;
    if (abs(dx) <= 7 && abs(dy) <= 6) {
        if (recovery)
            return false;
        recovery = 45;
        return true;
    }
    const uint8_t interval = kind == EnemyKind::Larva ? 4 : kind == EnemyKind::Blob ? 5 : 6;
    if (frame % movementInterval(interval))
        return false;
    const int8_t stepX = (dx > 0) - (dx < 0);
    const int8_t stepY = (dy > 0) - (dy < 0);
    stepEnemy(*this, room, stepX, stepY);
    return false;
}

static bool validSpawn(const Enemy *enemies, uint8_t count, const RoomTemplate &room,
                       const Explorer &mage, int x, int y, int safeRadius,
                       int spacing) {
    const int32_t dx = x - mage.x;
    const int32_t dy = y - mage.y;
    if (dx * dx + dy * dy < int32_t(safeRadius) * safeRadius || !spellFootprintOpen(room, x, y))
        return false;
    for (uint8_t i = 0; i < count; ++i)
        if (longestAxis(x - enemies[i].x, y - enemies[i].y) < spacing)
            return false;
    return true;
}

static bool findSpawn(Random &random, const Enemy *enemies, uint8_t count, const RoomTemplate &room,
                      const Explorer &mage, bool grand, int &x, int &y) {
    const Rect &r = room.bounds;
    const int safeRadius = grand ? GrandAggroRange + 10 : 27;
    const int spacing = grand ? 26 : 15;
    for (uint8_t attempt = 0; attempt < 80; ++attempt) {
        x = r.left + 7 + random.pick(r.right - r.left - 13);
        y = r.top + 7 + random.pick(r.bottom - r.top - 13);
        if (validSpawn(enemies, count, room, mage, x, y, safeRadius, spacing))
            return true;
    }
    for (y = r.top + 7; y <= r.bottom - 7; y += 4)
        for (x = r.left + 7; x <= r.right - 7; x += 4)
            if (validSpawn(enemies, count, room, mage, x, y, safeRadius, spacing))
                return true;
    return false;
}

void populateEncounter(Enemy (&enemies)[RoomEnemyCount], const Dungeon &dungeon, const Explorer &mage,
                       bool cacheReinforcements) {
    for (Enemy &enemy : enemies)
        enemy = {};
    const Room &layout = dungeon.rooms[mage.room];
    const RoomTemplate &room = Templates[layout.layout];
    if (layout.layout == Guardian) {
        const EnemyKind kind = dungeon.floor == Floor::Keep ? EnemyKind::Bulwark
            : dungeon.floor == Floor::Cistern ? EnemyKind::Brood : EnemyKind::Guardian;
        enemies[0].spawn(kind, room.doorX, room.doorY, mage, true);
        return;
    }
    const bool grand = layout.layout == GrandCavern;
    Random roster{dungeon.floorSeed() ^ (0x85ebca6bu * (mage.room + 1))};
    const bool cache = layout.layout == Cache;
    Random placement{roster.next() ^ (cacheReinforcements ? 0xa9964ef1u : 0)};
    const uint8_t count = cache ? 2 : grand ? 6 + roster.pick(5) : 1 + roster.pick(mage.room == 0 ? 1 : 3);
    static const EnemyKind kinds[] = {EnemyKind::Goblin, EnemyKind::Bat, EnemyKind::Sling, EnemyKind::Slime};
    const bool cistern = dungeon.floor == Floor::Cistern;
    bool hasSlime = false;
    for (uint8_t i = 0; i < count; ++i) {
        // Reserve capacity for a split by allowing one parent slime per encounter.
        EnemyKind kind = kinds[roster.pick(hasSlime ? 3 : 4)];
        if (cache) {
            static constexpr EnemyKind waves[][2][2] = {
                {{EnemyKind::Goblin, EnemyKind::Goblin}, {EnemyKind::Sling, EnemyKind::Bat}},
                {{EnemyKind::Crawler, EnemyKind::Skater}, {EnemyKind::BrineSpitter, EnemyKind::Husk}},
                {{EnemyKind::Sentinel, EnemyKind::Archer}, {EnemyKind::Sentinel, EnemyKind::Squire}}
            };
            kind = waves[uint8_t(dungeon.floor)][cacheReinforcements][i];
        } else if (cistern) {
            kind = CisternRoster[roster.pick(sizeof CisternRoster)];
        } else if (dungeon.floor == Floor::Keep && ((i == 0 && !grand) || roster.pick(4) == 0)) {
            kind = KeepRoster[mage.room ? roster.pick(sizeof KeepRoster) : 0];
        }
        int x, y;
        if (!findSpawn(placement, enemies, i, room, mage, grand, x, y))
            break;
        enemies[i].spawn(kind, x, y, mage, !grand);
        hasSlime |= kind == EnemyKind::Slime;
    }
}

bool updateWarden(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room,
                  const Explorer &mage) {
    Enemy &warden = enemies[0];
    if (warden.kind == EnemyKind::Bulwark && !warden.hp) {
        // Keep the room locked through the phase change.
        const int spawnY = room.doorY + (mage.y < room.doorY ? 18 : -18);
        warden.spawn(EnemyKind::Hierophant, room.doorX, spawnY, mage, true);
        warden.emerging = 48;
        warden.guardianShots = 1;
        queueSfx(Sfx::Warning);
        return false;
    }
    if (warden.kind != EnemyKind::Hierophant)
        return false;
    if (!warden.hp) {
        for (uint8_t i = 1; i < RoomEnemyCount; ++i)
            enemies[i] = {};
        return false;
    }

    bool hitMage = false;
    // The rest of the room's slots hold projectiles only, with zero HP.
    for (uint8_t i = 1; i < RoomEnemyCount; ++i)
        hitMage |= enemies[i].tickStone(room, mage, &warden);
    if (!warden.hp) {
        for (uint8_t i = 1; i < RoomEnemyCount; ++i)
            enemies[i] = {};
        return hitMage;
    }
    if (warden.emerging)
        return hitMage;
    if (warden.recovery) {
        --warden.recovery;
        return hitMage;
    }

    const uint8_t pattern = warden.guardianShots;
    if (!warden.windup) {
        const int dx = mage.x - warden.x;
        const int dy = mage.y - warden.y;
        const int distance = longestAxis(dx, dy);
        warden.velocityX = distance ? dx * 22 / distance : 0;
        warden.velocityY = distance ? dy * 22 / distance : 22;
        warden.windup = 30;
        queueSfx(Sfx::Warning);
        return hitMage;
    }
    if (--warden.windup)
        return hitMage;

    static const int8_t spokes[2][8][2] = {
        {{21, 0}, {15, 15}, {0, 21}, {-15, 15}, {-21, 0}, {-15, -15}, {0, -21}, {15, -15}},
        {{19, 8}, {8, 19}, {-8, 19}, {-19, 8}, {-19, -8}, {-8, -19}, {8, -19}, {19, -8}}
    };
    const uint8_t count = pattern == 1 ? 5 : pattern == 2 ? 9 : 8;
    const int originX = warden.x;
    const int originY = warden.y;
    const int8_t aimX = warden.velocityX;
    const int8_t aimY = warden.velocityY;
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &shot = enemies[i + 1];
        shot.stoneX = originX;
        shot.stoneY = originY;
        shot.fractionX = shot.fractionY = 0;
        shot.stoneReflected = false;
        shot.wardenShot = true;
        if (pattern == 1 || i == 8) {
            const int8_t spread = i == 8 ? 0 : int8_t(i) - 2;
            shot.velocityX = aimX - spread * aimY / 4;
            shot.velocityY = aimY + spread * aimX / 4;
        } else {
            shot.velocityX = spokes[pattern == 2][i][0];
            shot.velocityY = spokes[pattern == 2][i][1];
        }
        shot.velocityX = shot.velocityX * 3 / 4;
        shot.velocityY = shot.velocityY * 3 / 4;
        shot.stoneLife = 68;
    }
    queueSfx(Sfx::Reaction);
    warden.guardianShots = (pattern + 1) % 3;
    warden.recovery = pattern == 2 ? 85 : 38;
    return hitMage;
}

void updateBroodSummons(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room,
                         const Explorer &mage) {
    Enemy &brood = enemies[0];
    if (brood.kind != EnemyKind::Brood)
        return;
    if (!brood.hp) {
        for (uint8_t i = 1; i < RoomEnemyCount; ++i)
            enemies[i] = {};
        return;
    }
    if (!brood.broodBatches || --brood.broodTimer)
        return;

    uint8_t spawned = 0;
    for (uint8_t i = 1; i <= 4 && spawned < 2; ++i) {
        if (enemies[i].hp)
            continue;
        const int y = brood.y + (i <= 2 ? 22 : -22);
        const int x = brood.x + (i % 2 ? -22 : 22);
        if (!spellFootprintOpen(room, x, y) || longestAxis(x - mage.x, y - mage.y) < 14)
            continue;
        enemies[i].spawn(EnemyKind::Larva, x, y, mage, true);
        enemies[i].emerging = 18;
        ++spawned;
    }
    if (spawned) {
        --brood.broodBatches;
        queueSfx(Sfx::Reaction);
    }
    brood.broodTimer = spawned ? 150 : 35;
}

void splitDefeatedSlime(Enemy (&enemies)[RoomEnemyCount], const RoomTemplate &room) {
    for (Enemy &parent : enemies) {
        if (parent.kind != EnemyKind::Slime || parent.hp)
            continue;
        const int originX = parent.x;
        const int originY = parent.y;
        const bool alert = parent.alert;
        Enemy &second = enemies[RoomEnemyCount - 1];
        Enemy *blobs[] = {&parent, &second};
        static const int8_t offsets[][2] = {{-9, 0}, {9, 0}, {0, -9}, {0, 9},
                                            {-7, -7}, {7, 7}, {-7, 7}, {7, -7}, {0, 0}};
        for (Enemy *blob : blobs) {
            *blob = {};
            blob->kind = EnemyKind::Blob;
            blob->hp = 2;
            blob->alert = alert;
            blob->emerging = 16;
            blob->x = originX;
            blob->y = originY;
            for (const auto &offset : offsets) {
                const int x = originX + offset[0];
                const int y = originY + offset[1];
                if (spellFootprintOpen(room, x, y)
                    && (blob == &parent || longestAxis(x - parent.x, y - parent.y) >= 8)) {
                    blob->x = x;
                    blob->y = y;
                    break;
                }
            }
        }
        return;
    }
}

void Enemy::clearChill() {
    chill = 0;
    rimeChill = 0;
}

void Enemy::endFreeze() {
    frozen = 0;
    clearChill();
    freezeImmunity = SpellFrameRate;
}

bool Enemy::pushStep(const RoomTemplate &room, int8_t dx, int8_t dy) {
    if (kind == EnemyKind::Husk || !spellFootprintOpen(room, x + dx, y + dy))
        return false;
    x += dx;
    y += dy;
    return true;
}

void Enemy::applyVenom(uint16_t duration) {
    if (!venom)
        nextVenomTick = SpellFrameRate;
    if (venom < duration)
        venom = duration;
}

void Enemy::clearVenom() {
    venom = 0;
    nextVenomTick = 0;
}

bool Enemy::blockFrom(int sourceX, int sourceY) {
    if (kind != EnemyKind::Sentinel || recovery || frozen)
        return false;
    const int forward = (sourceX - x) * facing;
    if (forward <= 0 || abs(sourceY - y) > forward)
        return false;
    guardFlash = 8;
    queueSfx(Sfx::Clack);
    alert = true;
    return true;
}

void Enemy::takeDamage(uint8_t amount) {
    if (!hp || emerging)
        return;
    hp = hp > amount ? hp - amount : 0;
    flash = 6;
    alert = true;
}

void Enemy::hit(Starter spell, uint8_t bonus) {
    if (!hp || emerging)
        return;
    queueSfx(Sfx::Impact);
    const uint8_t damage = spell == Starter::Earth ? 3
        : spell == Starter::Gale || spell == Starter::Arc || spell == Starter::Nature || spell == Starter::Poison ? 1 : 2;
    // Carry fractional damage between hits so every pickup benefits low-damage spells.
    const uint8_t tenths = spellPower.damageTenths + damage * spellPower.pickups;
    spellPower.damageTenths = tenths % 10;
    takeDamage(damage + bonus + tenths / 10);
    directKilled = !hp;
    switch (spell) {
    case Starter::Ice:
        if (boss() || freezeImmunity) {
            chill = 2 * SpellFrameRate;
        } else if (!frozen) {
            frozen = 2 * SpellFrameRate;
            clearChill();
        }
        break;
    case Starter::Fire: if (!burn) burn = 180; break;
    case Starter::Arc: charged = 2 * SpellFrameRate; break;
    case Starter::Earth: fractured = 2 * SpellFrameRate; break;
    case Starter::Poison: applyVenom((snare ? 5 : 4) * SpellFrameRate); break;
    case Starter::Gale:
        if (kind == EnemyKind::Bat || kind == EnemyKind::Crawler || kind == EnemyKind::Skater) {
            windup = swoop = 0;
            recovery = 30;
        }
        break;
    default: break;
    }
}

}
