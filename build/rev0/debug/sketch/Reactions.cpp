#line 1 "/home/mike/code/chgame/roguecrystals/Reactions.cpp"
#include "Reactions.h"
#include "Enemy.h"
#include <stdlib.h>

namespace rogue {

constexpr uint8_t BriarSnareFrames = 2 * SpellFrameRate;

static int32_t distanceSquared(int16_t dx, int16_t dy) {
    return int32_t(dx) * dx + int32_t(dy) * dy;
}

static Enemy *nearestOther(Enemy &source, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                           int16_t originX, int16_t originY, int8_t forwardX = 0,
                           int8_t forwardY = 0, uint8_t burnThreshold = 0, bool snaredOnly = false, uint16_t excluded = 0) {
    int32_t bestDistance = 36 * 36 + 1;
    Enemy *best = nullptr;
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &candidate = enemies[i];
        if ((excluded & (uint16_t(1) << i)) || &candidate == &source || !candidate.hp || candidate.emerging
            || (burnThreshold && candidate.burn >= burnThreshold) || (snaredOnly && !candidate.snare))
            continue;
        if ((forwardX || forwardY)
            && (candidate.x - originX) * forwardX + (candidate.y - originY) * forwardY <= 0)
            continue;
        const int16_t dx = candidate.x - source.x;
        const int16_t dy = candidate.y - source.y;
        const int32_t distance = distanceSquared(dx, dy);
        if (distance < bestDistance && spellPathOpen(room, source.x, source.y, dx, dy)) {
            bestDistance = distance;
            best = &candidate;
        }
    }
    return best;
}

static Enemy *laneTarget(const Enemy &source, Enemy *enemies, uint8_t count,
                         const RoomTemplate &room, int8_t dx, int8_t dy, int8_t slope,
                         const Enemy *exclude = nullptr, uint16_t excluded = 0) {
    int16_t bestDepth = 33;
    Enemy *best = nullptr;
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &candidate = enemies[i];
        if ((excluded & (uint16_t(1) << i)) || &candidate == &source || &candidate == exclude
            || !candidate.hp || candidate.emerging)
            continue;
        const int16_t x = candidate.x - source.x;
        const int16_t y = candidate.y - source.y;
        const int16_t depth = x * dx + y * dy;
        const int16_t cross = y * dx - x * dy;
        if (depth > 0 && depth < bestDepth && abs(cross - depth * slope / 3) <= 5
            && spellPathOpen(room, source.x, source.y, x, y)) {
            bestDepth = depth;
            best = &candidate;
        }
    }
    return best;
}

static int16_t clampToSegment(int16_t value, int16_t start, int16_t end) {
    const int16_t low = start < end ? start : end;
    const int16_t high = start < end ? end : start;
    return value < low ? low : value > high ? high : value;
}

void scatterPosition(const StoneScatter &scatter, uint8_t ray, uint8_t depth,
                     int16_t &x, int16_t &y) {
    const int16_t across = (ray ? depth : -int16_t(depth)) / 2;
    x = scatter.x + scatter.dx * depth - scatter.dy * across;
    y = scatter.y + scatter.dy * depth + scatter.dx * across;
}

void Reactions::scattershot(const Enemy &target, uint8_t index, int8_t dx, int8_t dy) {
    scatter = {target.x, target.y, dx, dy, 3, 0, uint16_t(1u << index)};
}

static void advanceScatter(StoneScatter &scatter, Enemy *enemies, uint8_t count,
                           const RoomTemplate &room) {
    constexpr uint8_t Range = 23;
    for (uint8_t step = 0; step < 5 && scatter.rays && scatter.depth < Range; ++step) {
        ++scatter.depth;
        for (uint8_t ray = 0; ray < 2; ++ray) {
            const uint8_t rayBit = 1u << ray;
            if (!(scatter.rays & rayBit))
                continue;
            int16_t x, y;
            scatterPosition(scatter, ray, scatter.depth, x, y);
            if (!spellPointOpen(room, x, y)) {
                scatter.rays &= ~rayBit;
                continue;
            }
            for (uint8_t i = 0; i < count; ++i) {
                const uint16_t bit = uint16_t(1) << i;
                Enemy &enemy = enemies[i];
                const int16_t radius = enemy.boss() ? GuardianRadius : 5;
                if (!(scatter.targetsHit & bit) && enemy.hp && !enemy.emerging
                    && abs(enemy.x - x) <= radius && abs(enemy.y - y) <= radius) {
                    scatter.targetsHit |= bit;
                    scatter.rays &= ~rayBit;
                    enemy.takeDamage(1);
                    break;
                }
            }
        }
    }
    if (scatter.depth == Range)
        scatter.rays = 0;
}

void Reactions::tick(Enemy *enemies, uint8_t count, const RoomTemplate &room) {
    advanceScatter(scatter, enemies, count, room);
    if (burst.remaining)
        --burst.remaining;
    if (jump.remaining)
        --jump.remaining;
    if (secondShard.remaining)
        --secondShard.remaining;
    for (SparkMine &mine : mines) {
        if (!mine.fuse || --mine.fuse)
            continue;
        constexpr uint8_t Radius = 20;
        burst = {mine.x, mine.y, Radius, ReactionBurstFrames, BurstKind::Mine};
        for (uint8_t i = 0; i < count; ++i) {
            const int16_t dx = enemies[i].x - mine.x;
            const int16_t dy = enemies[i].y - mine.y;
            if (distanceSquared(dx, dy) <= Radius * Radius && spellPathOpen(room, mine.x, mine.y, dx, dy))
                enemies[i].takeDamage(2);
        }
    }
    for (HotTile &tile : hotTiles) {
        if (!tile.remaining)
            continue;
        --tile.remaining;
        for (uint8_t i = 0; i < count; ++i) {
            const uint16_t bit = uint16_t(1) << i;
            Enemy &enemy = enemies[i];
            if (!(tile.targetsHit & bit) && enemy.hp && !enemy.emerging
                && distanceSquared(enemy.x - tile.x, enemy.y - tile.y) <= tile.radius * tile.radius
                && spellPathOpen(room, tile.x, tile.y, enemy.x - tile.x, enemy.y - tile.y)) {
                tile.targetsHit |= bit;
                enemy.takeDamage(1);
            }
        }
    }
    for (SporeTrail &trail : sporeTrails) {
        if (!trail.remaining)
            continue;
        --trail.remaining;
        for (uint8_t i = 0; i < count; ++i) {
            const uint16_t bit = uint16_t(1) << i;
            Enemy &enemy = enemies[i];
            if ((trail.targetsHit & bit) || !enemy.hp || enemy.emerging)
                continue;
            const int16_t x = clampToSegment(enemy.x, trail.x, trail.endX);
            const int16_t y = clampToSegment(enemy.y, trail.y, trail.endY);
            const int16_t dx = enemy.x - x;
            const int16_t dy = enemy.y - y;
            if (distanceSquared(dx, dy) <= 5 * 5 && spellPathOpen(room, x, y, dx, dy)) {
                trail.targetsHit |= bit;
                enemy.takeDamage(1);
            }
        }
    }
    tickBriarPatch(briar, enemies, count, room);
}

void tickBriarPatch(BriarPatch &briar, Enemy *enemies, uint8_t count, const RoomTemplate &room) {
    if (briar.remaining) {
        --briar.remaining;
        for (uint8_t i = 0; i < count; ++i) {
            const uint16_t bit = uint16_t(1) << i;
            Enemy &enemy = enemies[i];
            if (!(briar.targetsHit & bit) && enemy.hp && !enemy.emerging
                && distanceSquared(enemy.x - briar.x, enemy.y - briar.y) <= briar.radius * briar.radius
                && spellPathOpen(room, briar.x, briar.y, enemy.x - briar.x, enemy.y - briar.y)) {
                briar.targetsHit |= bit;
                if (enemy.snare < BriarSnareFrames)
                    enemy.snare = BriarSnareFrames;
            }
        }
    }
}

uint16_t Reactions::arcHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                       int8_t dx, int8_t dy, uint16_t excluded) {
    if (target.frozen || target.chill) {
        Enemy *next = nearestOther(target, enemies, count, room, target.x, target.y, 0, 0, 0, false, excluded);
        if (next) {
            if (target.frozen)
                target.endFreeze();
            else
                target.clearChill();
            jump = {target.x, target.y, next->x, next->y, 10, JumpKind::Lightning};
            next->takeDamage(1);
            ++triggered;
            return uint16_t(1) << (next - enemies);
        }
    }
    if (target.burn) {
        const uint8_t ticks = (target.burn + SpellFrameRate - 1) / SpellFrameRate;
        target.takeDamage(ticks < 2 ? ticks : 2);
        target.burn = 0;
        ++triggered;
        burst = {target.x, target.y, 9, ReactionBurstFrames, BurstKind::Flashover};
        return 0;
    }
    if (target.snare) {
        Enemy *next = nearestOther(target, enemies, count, room, target.x, target.y, 0, 0, 0, true, excluded);
        if (next) {
            target.snare = 0;
            jump = {target.x, target.y, next->x, next->y, 10, JumpKind::Vine};
            next->takeDamage(1);
            ++triggered;
            return uint16_t(1) << (next - enemies);
        }
    }
    if (target.fractured) {
        Enemy *next = laneTarget(target, enemies, count, room, dx, dy, 0, nullptr, excluded);
        if (next) {
            target.fractured = 0;
            jump = {target.x, target.y, next->x, next->y, 10, JumpKind::Lightning};
            next->takeDamage(1);
            ++triggered;
            return uint16_t(1) << (next - enemies);
        }
    }
    return 0;
}

void Reactions::iceHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                       int8_t dx, int8_t dy, bool newlyFrozen) {
    if (target.snare && newlyFrozen) {
        target.snare = 0;
        target.frozen += 30;
        ++triggered;
        burst = {target.x, target.y, 11, ReactionBurstFrames, BurstKind::Briar};
        return;
    }
    if (!target.fractured)
        return;
    Enemy *left = laneTarget(target, enemies, count, room, dx, dy, -1);
    Enemy *right = laneTarget(target, enemies, count, room, dx, dy, 1, left);
    if (!left && !right)
        return;
    ++triggered;
    target.fractured = 0;
    if (left) {
        jump = {target.x, target.y, left->x, left->y, 10, JumpKind::Ice};
        left->takeDamage(1);
    }
    if (right) {
        secondShard = {target.x, target.y, right->x, right->y, 10, JumpKind::Ice};
        right->takeDamage(1);
    }
}

void Reactions::plantBriar(int16_t x, int16_t y) {
    briar = {x, y, 3 * SpellFrameRate, 14, 0};
}

void Reactions::natureHit(Enemy &target, uint8_t index) {
    plantBriar(target.x, target.y);
    briar.targetsHit = uint16_t(1) << index;
    uint8_t duration = BriarSnareFrames;
    if (target.frozen) {
        target.endFreeze();
        briar.radius = 24;
        ++triggered;
        burst = {target.x, target.y, 24, ReactionBurstFrames, BurstKind::Briar};
    } else if (target.fractured) {
        target.fractured = 0;
        duration += SpellFrameRate / 2;
        ++triggered;
        burst = {target.x, target.y, 12, ReactionBurstFrames, BurstKind::Briar};
    }
    if (target.snare < duration)
        target.snare = duration;
}

void Reactions::earthHit(Enemy &target, const RoomTemplate &room, int8_t dx, int8_t dy) {
    bool reacted = false;
    if (target.frozen) {
        target.endFreeze();
        target.takeDamage(3);
        ++triggered;
        burst = {target.x, target.y, 11, ReactionBurstFrames, BurstKind::Stone};
        reacted = true;
    } else if (target.burn) {
        for (HotTile &tile : hotTiles) {
            if (!tile.remaining) {
                ++triggered;
                tile = {target.x, target.y, 54, 12, 0};
                target.burn = 0;
                reacted = true;
                break;
            }
        }
    }
    if (!reacted && target.charged) {
        target.charged = 0;
        reacted = true;
        ++triggered;
        burst = {target.x, target.y, 6, ReactionBurstFrames, BurstKind::Stone};
    }
    if (target.boss())
        return;

    const bool displaced = target.displaced;
    const int16_t x = target.x;
    const int16_t y = target.y;
    bool hitWall = false;
    for (uint8_t step = 0; step < 12; ++step) {
        if (!target.pushStep(room, dx, dy)) {
            hitWall = true;
            break;
        }
    }
    if (!reacted && displaced && hitWall) {
        target.takeDamage(2);
        target.displaced = 0;
        ++triggered;
        burst = {target.x, target.y, 11, ReactionBurstFrames, BurstKind::Stone};
    } else if (target.x != x || target.y != y) {
        target.displaced = 36;
    }
}

enum FireSetup : uint8_t {
    FrozenSetup = 1, ChargeSetup = 2, SnareSetup = 4, VenomSetup = 8,
};

uint8_t fireSetup(const Enemy &target) {
    return (target.frozen ? FrozenSetup : 0) | (target.charged ? ChargeSetup : 0)
        | (target.snare ? SnareSetup : 0) | (target.venom ? VenomSetup : 0);
}

void Reactions::fireHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                        bool &toxicFlareEmitted, uint8_t setup) {
    if ((setup & FrozenSetup) && target.frozen) {
        constexpr uint8_t Radius = 19;
        target.endFreeze();
        ++triggered;
        burst = {target.x, target.y, Radius, ReactionBurstFrames, BurstKind::Steam};
        for (uint8_t i = 0; i < count; ++i) {
            const int16_t dx = enemies[i].x - target.x;
            const int16_t dy = enemies[i].y - target.y;
            if (distanceSquared(dx, dy) <= Radius * Radius)
                enemies[i].takeDamage(2);
        }
        return;
    }
    if ((setup & ChargeSetup) && target.charged) {
        for (SparkMine &mine : mines) {
            if (!mine.fuse) {
                ++triggered;
                mine = {target.x, target.y, SparkMineFuse};
                target.charged = 0;
                return;
            }
        }
    }
    if ((setup & SnareSetup) && target.snare) {
        for (HotTile &tile : hotTiles) {
            if (!tile.remaining) {
                ++triggered;
                tile = {target.x, target.y, 45, 17, 0};
                target.snare = 0;
                return;
            }
        }
    }
    if ((setup & VenomSetup) && target.venom && !toxicFlareEmitted) {
        constexpr uint8_t Radius = 26;
        toxicFlareEmitted = true;
        target.clearVenom();
        ++triggered;
        burst = {target.x, target.y, Radius, ReactionBurstFrames, BurstKind::Venom};
        for (uint8_t i = 0; i < count; ++i) {
            const int16_t dx = enemies[i].x - target.x;
            const int16_t dy = enemies[i].y - target.y;
            if (distanceSquared(dx, dy) <= Radius * Radius && spellPathOpen(room, target.x, target.y, dx, dy))
                enemies[i].takeDamage(2);
        }
    }
}

void Reactions::galeHit(Enemy &target, Enemy *enemies, uint8_t count, const RoomTemplate &room,
                        int8_t dx, int8_t dy, uint8_t pushDistance, bool &gritEmitted, bool &uprooted) {
    const int16_t startX = target.x;
    const int16_t startY = target.y;
    const bool coldWake = target.rimeChill && !target.frozen;
    if (!target.boss()) {
        const uint8_t distance = pushDistance + (coldWake ? 10 : 0);
        for (uint8_t step = 0; step < distance; ++step) {
            Enemy *collision = nullptr;
            if (target.frozen) {
                for (uint8_t i = 0; i < count; ++i) {
                    Enemy &other = enemies[i];
                    const int16_t acrossX = other.x - target.x;
                    const int16_t acrossY = other.y - target.y;
                    const int16_t radius = other.boss() ? GuardianRadius + 4 : 9;
                    if (&other != &target && other.hp && !other.emerging
                        && acrossX * dx + acrossY * dy > 0
                        && distanceSquared(acrossX - dx, acrossY - dy) <= radius * radius
                        && spellPathOpen(room, target.x, target.y, acrossX, acrossY)) {
                        collision = &other;
                        break;
                    }
                }
            }
            if (collision || !target.pushStep(room, dx, dy)) {
                if (target.frozen) {
                    target.endFreeze();
                    target.takeDamage(2);
                    if (collision)
                        collision->takeDamage(2);
                    ++triggered;
                    burst = {target.x, target.y, 11, ReactionBurstFrames, BurstKind::Impact};
                    jump = {startX, startY, target.x, target.y, 10, JumpKind::Ice};
                    if (target.x != startX || target.y != startY)
                        target.displaced = 36;
                    return;
                }
                break;
            }
        }
    }

    const bool moved = target.x != startX || target.y != startY;
    if (moved) {
        target.displaced = 36;
        if (target.frozen)
            jump = {startX, startY, target.x, target.y, 10, JumpKind::Ice};
    }
    if (coldWake && moved) {
        ++triggered;
        target.clearChill();
        jump = {startX, startY, target.x, target.y, 10, JumpKind::Ice};
        return;
    }
    if (target.burn) {
        Enemy *next = nearestOther(target, enemies, count, room, startX, startY, dx, dy, target.burn);
        if (next) {
            next->burn = target.burn;
            ++triggered;
            jump = {target.x, target.y, next->x, next->y, 10, JumpKind::Flame};
            return;
        }
    }
    if (target.charged && moved) {
        Enemy *next = nearestOther(target, enemies, count, room, startX, startY);
        if (next) {
            ++triggered;
            target.charged = 0;
            jump = {target.x, target.y, next->x, next->y, 10, JumpKind::Lightning};
            next->takeDamage(1);
            return;
        }
    }
    if (target.snare && moved && !uprooted) {
        target.snare = 0;
        ++triggered;
        uprooted = true;
        briar = {target.x, target.y, 2 * SpellFrameRate, 11, uint16_t(1u << (&target - enemies))};
        jump = {startX, startY, target.x, target.y, 10, JumpKind::Vine};
        return;
    }
    if (target.fractured && !gritEmitted) {
        bool hit = false;
        for (uint8_t i = 0; i < count; ++i) {
            Enemy &other = enemies[i];
            if (&other == &target || !other.hp || other.emerging)
                continue;
            const int16_t x = other.x - startX;
            const int16_t y = other.y - startY;
            const int16_t depth = x * dx + y * dy;
            if (depth > 0 && depth <= 25 && abs(y * dx - x * dy) <= 3 + depth / 2
                && spellPathOpen(room, startX, startY, x, y)) {
                jump = {startX, startY, other.x, other.y, 10, JumpKind::Grit};
                other.takeDamage(1);
                hit = true;
            }
        }
        if (hit) {
            ++triggered;
            gritEmitted = true;
            target.fractured = 0;
            return;
        }
    }
    if (target.venom && moved) {
        for (SporeTrail &trail : sporeTrails) {
            if (!trail.remaining) {
                target.clearVenom();
                ++triggered;
                trail = {startX, startY, target.x, target.y, SpellFrameRate, 0};
                jump = {startX, startY, target.x, target.y, 10, JumpKind::Venom};
                return;
            }
        }
    }
}

}
