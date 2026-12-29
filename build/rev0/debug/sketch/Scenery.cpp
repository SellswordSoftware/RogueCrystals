#line 1 "/home/mike/code/chgame/roguecrystals/Scenery.cpp"
#include "Scenery.h"
#include "Sounds.h"
#include "SeedRandom.h"
#include "Spells.h"
#include <stdlib.h>

namespace rogue {

static uint8_t propBit(uint8_t index) {
    return uint8_t(1u << index);
}

void Scenery::enter(const Dungeon &dungeon, uint8_t room) {
    roomIndex = room;
    count = 0;
    const Room &layout = dungeon.rooms[room];
    if (room < MainRooms || layout.layout == GrandCavern)
        return;
    Random random{dungeon.floorSeed() ^ (0x7f4a7c15u * (room + 1))};
    if (random.pick(3) == 0)
        return;

    const RoomTemplate &shape = Templates[layout.layout];
    const Rect &bounds = shape.bounds;
    const uint8_t desired = 2 + random.pick(3);
    for (uint8_t attempt = 0; count < desired && attempt < 64; ++attempt) {
        const int16_t x = bounds.left + 9 + random.pick(bounds.right - bounds.left - 17);
        const int16_t y = bounds.top + 9 + random.pick(bounds.bottom - bounds.top - 17);
        if (!spellFootprintOpen(shape, x, y, 5))
            continue;
        bool spaced = true;
        for (uint8_t i = 0; i < count; ++i)
            if (abs(props[i].x - x) < 13 && abs(props[i].y - y) < 13)
                spaced = false;
        if (!spaced)
            continue;
        const PropKind kind = random.pick(2) ? PropKind::Crate : PropKind::Pot;
        const uint8_t roll = random.pick(100);
        const DropKind drop = roll < 8 ? DropKind::ChickenLeg
            : roll < 13 ? DropKind::TempoChip : DropKind::None;
        props[count++] = {x, y, kind, drop};
    }
}

bool Scenery::intact(uint8_t index) const {
    return !(broken[roomIndex] & propBit(index));
}

DropKind Scenery::dropAt(uint8_t index) const {
    if (intact(index) || (collected[roomIndex] & propBit(index)))
        return DropKind::None;
    return props[index].drop;
}

int8_t Scenery::intactAt(int16_t x, int16_t y) const {
    for (uint8_t i = 0; i < count; ++i) {
        if (intact(i) && abs(props[i].x - x) <= 4 && abs(props[i].y - y) <= 4)
            return i;
    }
    return -1;
}

bool Scenery::breakAt(int16_t x, int16_t y) {
    const int8_t index = intactAt(x, y);
    if (index < 0)
        return false;
    smash(index);
    return true;
}

void Scenery::smash(uint8_t index) {
    queueSfx(Sfx::Impact);
    broken[roomIndex] |= propBit(index);
}

void Scenery::collect(uint8_t index) {
    collected[roomIndex] |= propBit(index);
}

}
