#line 1 "/home/mike/code/chgame/roguecrystals/Spells.cpp"
#include "Sounds.h"
#include "Enemy.h"
#include "Scenery.h"
#include "Passives.h"
#include <stdlib.h>

namespace rogue {

const SpellSpec Spells[SpellCount] = {
    {"ICE", "LONG-RANGE FROSTBOLT", 27, 28, 84},
    {"FIRE", "CLOSE FLAME CONE", 51, 15, 29},
    {"GALE", "WIDE GUST OF WIND", 39, 14, 37},
    {"ARC", "FAST LIGHTNING BOLT", 21, 19, 80},
    {"FLINT", "HEAVY STONE LANCE", 60, 32, 66},
    {"BRIAR", "SEED PLANTS A SNARE", 72, 26, 79},
    {"VENOM", "SLOW POISON ORB", 45, 32, 66},
};

static bool contains(const Rect &r, int16_t x, int16_t y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool spellPointOpen(const RoomTemplate &room, int16_t x, int16_t y) {
    if (!contains(room.bounds, x, y))
        return false;
    for (uint8_t i = 0; i < room.rockCount; ++i)
        if (contains(room.rocks[i], x, y))
            return false;
    return true;
}

bool spellFootprintOpen(const RoomTemplate &room, int16_t x, int16_t y, int16_t radius) {
    return spellPointOpen(room, x - radius, y - radius) && spellPointOpen(room, x + radius, y - radius)
        && spellPointOpen(room, x - radius, y + radius) && spellPointOpen(room, x + radius, y + radius)
        && spellPointOpen(room, x, y);
}

bool spellPathOpen(const RoomTemplate &room, int16_t x, int16_t y, int16_t dx, int16_t dy) {
    const int16_t steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    for (int16_t step = 1; step <= steps; ++step)
        if (!spellPointOpen(room, x + dx * step / steps, y + dy * step / steps))
            return false;
    return true;
}

void SpellCast::begin(Starter choice) {
    starter = choice;
    aimX = 1;
    aimY = 0;
    cooldown = 0;
    cooldownLength = Spells[uint8_t(starter)].cooldown;
    tempo = 0;
    clearRoom();
}

bool SpellCast::addTempo() {
    if (tempo >= 3)
        return false;
    ++tempo;
    return true;
}

void SpellCast::face(int8_t dx, int8_t dy) {
    if (dx) {
        aimX = dx;
        aimY = 0;
    } else if (dy) {
        aimX = 0;
        aimY = dy;
    }
}

void SpellCast::clearRoom() {
    reactions = {};
    for (CastEffect &effect : effects)
        effect.remaining = 0;
}

int16_t fanReach(const SpellSpec &spell, const CastEffect &effect) {
    const int16_t extent = 11 + (effect.twinDraft ? 4 : 3) * (spell.duration - effect.remaining);
    const int16_t range = effect.twinDraft ? 55 : spell.range;
    return extent < range ? extent : range;
}

uint8_t fanSpread(Starter spell, const CastEffect &effect) {
    if (spell == Starter::Fire)
        return 6;
    return effect.twinDraft ? 8 : 4;
}

static uint8_t flightSteps(CastEffect &effect, Starter starter) {
    const uint8_t speed = starter == Starter::Arc ? 4
        : starter == Starter::Earth || starter == Starter::Poison ? 2 : 3;
    if (!effect.jet)
        return speed;
    const uint8_t fifths = effect.flightCarry + 6 * speed;
    effect.flightCarry = fifths % 5;
    return fifths / 5;
}

static int8_t boltEnemyAt(const Enemy *enemies, uint8_t count, int16_t x, int16_t y,
                           uint16_t ignored) {
    for (uint8_t i = 0; i < count; ++i) {
        const Enemy &enemy = enemies[i];
        const int16_t radius = enemy.boss() ? GuardianRadius : enemy.kind == EnemyKind::Sentinel ? 8 : 5;
        if (!(ignored & (uint16_t(1) << i)) && enemy.hp && !enemy.emerging
            && abs(x - enemy.x) <= radius && abs(y - enemy.y) <= radius)
            return i;
    }
    return -1;
}

static uint16_t nextPiercingTarget(const CastEffect &effect, uint8_t range, const RoomTemplate &room,
                                   const Enemy *enemies, uint8_t count, const Scenery *scenery) {
    int16_t x = effect.x;
    int16_t y = effect.y;
    for (uint8_t step = 0; step < range; ++step) {
        x += effect.dx;
        y += effect.dy;
        if (!spellPointOpen(room, x, y) || (scenery && scenery->intactAt(x, y) >= 0))
            break;
        const int8_t index = boltEnemyAt(enemies, count, x, y, effect.targetsHit);
        if (index >= 0)
            return uint16_t(1) << index;
    }
    return 0;
}

[[gnu::noinline]] static void finishEmberHit(CastEffect &effect, Enemy &target, Enemy *enemies, uint8_t count,
                           const RoomTemplate &room, Reactions &reactions, uint8_t setup,
                           uint8_t reactionsBefore) {
    if (effect.ember) {
        effect.ember = false;
        if (setup && reactions.triggered == reactionsBefore)
            reactions.fireHit(target, enemies, count, room, effect.toxicFlareEmitted, setup);
        if (target.hp) {
            if (!target.burn)
                target.burn = 3 * SpellFrameRate;
            else
                target.burn += (3 * SpellFrameRate - target.burn) / SpellFrameRate * SpellFrameRate;
        }
    }
    if (reactions.triggered != reactionsBefore)
        queueSfx(Sfx::Reaction);
}

static void advanceBolt(CastEffect &effect, Starter starter, uint8_t steps, const RoomTemplate &room,
                        Enemy *enemies, uint8_t enemyCount, Scenery *scenery, Reactions &reactions) {
    const uint8_t range = Spells[uint8_t(starter)].range;
    for (uint8_t step = 0; step < steps && effect.travel < range; ++step) {
        const int16_t x = effect.x + effect.dx;
        const int16_t y = effect.y + effect.dy;
        if (!spellPointOpen(room, x, y))
            break;
        effect.x = x;
        effect.y = y;
        ++effect.travel;
        if (scenery && scenery->breakAt(x, y))
            break;
        const int8_t index = boltEnemyAt(enemies, enemyCount, x, y, effect.targetsHit);
        if (index >= 0) {
            Enemy &enemy = enemies[index];
            if (enemy.blockFrom(x - effect.dx * effect.travel, y - effect.dy * effect.travel)) {
                effect.remaining = 0;
                return;
            }
            const bool wasFrozen = enemy.frozen;
            const uint8_t setup = effect.ember ? fireSetup(enemy) : 0;
            const uint8_t reactionsBefore = reactions.triggered;
            const bool willPierce = effect.needle && !effect.targetsHit;
            effect.targetsHit |= uint16_t(1) << index;
            const bool faultstoneHit = effect.faultstone && effect.travel <= 24;
            enemy.hit(starter, faultstoneHit ? 1 : 0);
            if (starter == Starter::Arc) {
                uint16_t excluded = effect.targetsHit;
                if (willPierce && (enemy.frozen || enemy.chill || enemy.snare || enemy.fractured)) {
                    excluded |= nextPiercingTarget(effect, range - effect.travel, room, enemies, enemyCount, scenery);
                }
                effect.targetsHit |= reactions.arcHit(enemy, enemies, enemyCount, room, effect.dx, effect.dy, excluded);
            } else if (starter == Starter::Ice) {
                reactions.iceHit(enemy, enemies, enemyCount, room, effect.dx, effect.dy,
                                 !wasFrozen && enemy.frozen);
            } else if (starter == Starter::Nature) {
                reactions.natureHit(enemy, index);
            } else if (starter == Starter::Earth) {
                if (faultstoneHit)
                    reactions.scattershot(enemy, index, effect.dx, effect.dy);
                reactions.earthHit(enemy, room, effect.dx, effect.dy);
            } else if (enemy.snare) {
                reactions.burst = {enemy.x, enemy.y, 9, ReactionBurstFrames, BurstKind::Venom};
            }
            finishEmberHit(effect, enemy, enemies, enemyCount, room, reactions, setup, reactionsBefore);
            if (!willPierce) {
                effect.remaining = 0;
                return;
            }
        }
        if (step + 1 == steps && effect.travel < range)
            return;
    }
    if (starter == Starter::Nature)
        reactions.plantBriar(effect.x, effect.y);
    effect.remaining = 0;
}

void thornPosition(const CastEffect &effect, uint8_t ray, uint8_t depth, int16_t &x, int16_t &y) {
    const int16_t across = (int16_t(ray) - 1) * depth / (effect.twinDraft ? 6 : 3);
    x = effect.x + effect.dx * depth - effect.dy * across;
    y = effect.y + effect.dy * depth + effect.dx * across;
}

static void advanceThorns(CastEffect &effect, const RoomTemplate &room, Enemy *enemies,
                          uint8_t count, const Scenery *scenery) {
    constexpr uint8_t Range = 24;
    for (uint8_t step = 0; step < 8 && effect.thornRays && effect.thornDepth < Range; ++step) {
        ++effect.thornDepth;
        for (uint8_t ray = 0; ray < 3; ++ray) {
            const uint8_t bit = 1u << ray;
            if (!(effect.thornRays & bit))
                continue;
            int16_t x, y;
            thornPosition(effect, ray, effect.thornDepth, x, y);
            if (!spellPointOpen(room, x, y) || (scenery && scenery->intactAt(x, y) >= 0)) {
                effect.thornRays &= ~bit;
                continue;
            }
            const int8_t index = boltEnemyAt(enemies, count, x, y, 0);
            if (index >= 0) {
                const uint16_t targetBit = uint16_t(1) << index;
                if (!(effect.thornHits & targetBit)) {
                    effect.thornHits |= targetBit;
                    if (!enemies[index].blockFrom(effect.x, effect.y))
                        enemies[index].takeDamage(1);
                }
                effect.thornRays &= ~bit;
            }
        }
    }
    if (effect.thornDepth == Range)
        effect.thornRays = 0;
}

static bool fanCanHit(const CastEffect &effect, Starter starter, const SpellSpec &spell,
                      const RoomTemplate &room, int16_t targetX, int16_t targetY) {
    const int16_t dx = targetX - effect.x;
    const int16_t dy = targetY - effect.y;
    const int16_t forward = dx * effect.dx + dy * effect.dy;
    const int16_t across = dx * -effect.dy + dy * effect.dx;
    const int16_t spread = fanSpread(starter, effect);
    if (forward < 1 || forward > fanReach(spell, effect) || abs(across) * spread > forward * 3 + 12)
        return false;
    for (int16_t step = 1; step <= forward; ++step) {
        const int16_t x = effect.x + dx * step / forward;
        const int16_t y = effect.y + dy * step / forward;
        if (!spellPointOpen(room, x, y))
            return false;
    }
    return true;
}

static void hitWithFan(CastEffect &effect, Starter starter, const SpellSpec &spell,
                       const RoomTemplate &room, Enemy *enemies, uint8_t enemyCount, Scenery *scenery,
                       Reactions &reactions) {
    for (uint8_t i = 0; i < enemyCount; ++i) {
        const uint16_t bit = uint16_t(1) << i;
        Enemy &enemy = enemies[i];
        if (starter == Starter::Gale && (enemy.hp || enemy.wardenShot) && enemy.stoneLife && !enemy.stoneReflected
            && fanCanHit(effect, starter, spell, room, enemy.stoneX, enemy.stoneY)) {
            if (effect.twinDraft)
                enemy.reflectStone(effect.dx, effect.dy);
            else
                enemy.reflectStone();
        }
        if (enemy.hp && !enemy.emerging && !(effect.targetsHit & bit)
            && fanCanHit(effect, starter, spell, room, enemy.x, enemy.y)) {
            effect.targetsHit |= bit;
            if (enemy.blockFrom(effect.x, effect.y))
                continue;
            const uint8_t setup = effect.ember ? fireSetup(enemy) : 0;
            const uint8_t reactionsBefore = reactions.triggered;
            enemy.hit(starter);
            if (starter == Starter::Fire)
                reactions.fireHit(enemy, enemies, enemyCount, room, effect.toxicFlareEmitted);
            else
                reactions.galeHit(enemy, enemies, enemyCount, room, effect.dx, effect.dy, effect.twinDraft ? 45 : 30,
                                  effect.gritEmitted, effect.uprooted);
            finishEmberHit(effect, enemy, enemies, enemyCount, room, reactions, setup, reactionsBefore);
        }
    }
    if (scenery) {
        for (uint8_t i = 0; i < scenery->count; ++i) {
            const Prop &prop = scenery->props[i];
            if (scenery->intact(i) && fanCanHit(effect, starter, spell, room, prop.x, prop.y))
                scenery->smash(i);
        }
    }
}

void SpellCast::tick(const Explorer &mage, const RoomTemplate &room, bool held, Enemy *enemies,
                     uint8_t enemyCount, Scenery *scenery, Passives *passives) {
    if (cooldown)
        --cooldown;
    reactions.tick(enemies, enemyCount, room);
    const SpellSpec &spell = Spells[uint8_t(starter)];
    for (CastEffect &effect : effects) {
        if (!effect.remaining)
            continue;
        if (isBolt(starter)) {
            advanceBolt(effect, starter, flightSteps(effect, starter), room, enemies, enemyCount, scenery, reactions);
        } else {
            advanceThorns(effect, room, enemies, enemyCount, scenery);
            hitWithFan(effect, starter, spell, room, enemies, enemyCount, scenery, reactions);
            --effect.remaining;
        }
    }

    if (!held || cooldown || (effects[0].remaining && effects[1].remaining))
        return;

    const uint16_t speed = 100 + 10 * tempo;
    const bool needle = passives && passives->has(Passive::StaticPearl) && starter == Starter::Arc;
    const uint8_t interval = needle ? SpellFrameRate / 2 : spell.cooldown;
    cooldownLength = (100 * interval + speed / 2) / speed;
    cooldown = cooldownLength;
    CastEffect &effect = effects[0].remaining ? effects[1] : effects[0];
    effect = {};
    effect.x = mage.x;
    effect.y = mage.y;
    effect.dx = aimX;
    effect.dy = aimY;
    effect.remaining = isBolt(starter) ? 1 : spell.duration;
    effect.needle = needle;
    effect.faultstone = passives && passives->has(Passive::Faultstone);
    effect.ember = passives && passives->beginEmberCast();
    effect.jet = passives && passives->has(Passive::JetShard);
    effect.twinDraft = effect.jet && starter == Starter::Gale;
    if (passives && passives->has(Passive::SeedHusk) && starter == Starter::Gale)
        effect.thornRays = 7;
    if (isBolt(starter))
        advanceBolt(effect, starter, 4, room, enemies, enemyCount, scenery, reactions);
    else {
        advanceThorns(effect, room, enemies, enemyCount, scenery);
        hitWithFan(effect, starter, spell, room, enemies, enemyCount, scenery, reactions);
    }
    queueSfx(Sfx::Cast);
}

}
