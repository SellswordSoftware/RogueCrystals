#line 1 "/home/mike/code/chgame/roguecrystals/Passives.cpp"
#include "Passives.h"
#include "Enemy.h"

namespace rogue {

bool Passives::has(Passive crystal) const {
    return owned & (1u << uint8_t(crystal));
}

void Passives::take(Passive crystal) {
    owned |= uint8_t(1u << uint8_t(crystal));
}

static bool auraReaches(const Explorer &mage, const RoomTemplate &room, const Enemy &enemy,
                        uint8_t radius) {
    if (!enemy.hp || enemy.emerging)
        return false;
    const int16_t dx = enemy.x - mage.x;
    const int16_t dy = enemy.y - mage.y;
    return int32_t(dx) * dx + int32_t(dy) * dy <= radius * radius
        && spellPathOpen(room, mage.x, mage.y, dx, dy);
}

void Passives::tickRime(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count) {
    if (rimePulse)
        --rimePulse;
    if (!has(Passive::RimeHalo))
        return;
    if (rimeCooldown && --rimeCooldown)
        return;

    rimeCooldown = 2 * SpellFrameRate;
    rimePulse = RimeHaloPulseFrames;
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &enemy = enemies[i];
        if (!enemy.frozen && auraReaches(mage, room, enemy, RimeHaloRadius)) {
            enemy.rimeChill = 2 * SpellFrameRate;
            if (enemy.chill < enemy.rimeChill)
                enemy.chill = enemy.rimeChill;
        }
    }
}

void Passives::tickPearl(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count) {
    if (pearlFlash.remaining)
        --pearlFlash.remaining;
    if (!has(Passive::StaticPearl) || (pearlCooldown && --pearlCooldown))
        return;

    int32_t bestDistance = StaticPearlRadius * StaticPearlRadius + 1;
    Enemy *target = nullptr;
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &enemy = enemies[i];
        if (!enemy.hp || enemy.emerging)
            continue;
        const int16_t dx = enemy.x - mage.x;
        const int16_t dy = enemy.y - mage.y;
        const int32_t distance = int32_t(dx) * dx + int32_t(dy) * dy;
        if (distance < bestDistance && spellPathOpen(room, mage.x, mage.y, dx, dy)) {
            target = &enemy;
            bestDistance = distance;
        }
    }
    if (!target)
        return;
    if (!target->blockFrom(mage.x, mage.y)) {
        target->takeDamage(1);
        if (target->hp)
            target->charged = 2 * SpellFrameRate;
    }
    pearlCooldown = 5 * SpellFrameRate / 2;
    pearlFlash = {mage.x, mage.y, target->x, target->y, StaticPearlFlashFrames, JumpKind::Lightning};
}

bool Passives::beginEmberCast() {
    if (!has(Passive::EmberGlass))
        return false;
    if (++emberCasts < 3)
        return false;
    emberCasts = 0;
    return true;
}

void Passives::clearRoom() {
    huskPatch = {};
    rimePulse = 0;
    pearlFlash.remaining = 0;
    sporePulse.remaining = 0;
}

void Passives::plantFromKills(Enemy *enemies, uint8_t count) {
    for (uint8_t i = 0; i < count; ++i) {
        Enemy &enemy = enemies[i];
        if (!enemy.directKilled)
            continue;
        enemy.directKilled = false;
        if (has(Passive::SeedHusk) && !huskCooldown) {
            huskPatch = {enemy.x, enemy.y, 3 * SpellFrameRate / 2, 13, 0};
            huskCooldown = 3 * SpellFrameRate;
        }
    }
}

void Passives::tickSpore(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count) {
    if (sporePulse.remaining)
        --sporePulse.remaining;
    if (!has(Passive::SporeBead) || (sporeCooldown && --sporeCooldown))
        return;

    bool applied = false;
    for (uint8_t i = 0; i < count; ++i) {
        if (auraReaches(mage, room, enemies[i], SporeBeadRadius)) {
            enemies[i].applyVenom(4 * SpellFrameRate);
            applied = true;
        }
    }
    if (applied) {
        sporeCooldown = 3 * SpellFrameRate;
        sporePulse = {mage.x, mage.y, SporeBeadRadius, ReactionBurstFrames, BurstKind::Venom};
    }
}

void Passives::tick(const Explorer &mage, const RoomTemplate &room, Enemy *enemies, uint8_t count) {
    tickRime(mage, room, enemies, count);
    tickPearl(mage, room, enemies, count);
    tickSpore(mage, room, enemies, count);
    if (huskCooldown)
        --huskCooldown;
    tickBriarPatch(huskPatch, enemies, count, room);
}

}
