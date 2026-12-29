#line 1 "/home/mike/code/chgame/roguecrystals/Scenery.h"
#pragma once

#include "Dungeon.h"

namespace rogue {

enum class PropKind : uint8_t { Pot, Crate };
enum class DropKind : uint8_t { None, ChickenLeg, TempoChip };
constexpr uint8_t MaxProps = 4;

struct Prop {
    int16_t x, y;
    PropKind kind;
    DropKind drop;
};

struct Scenery {
    Prop props[MaxProps];
    uint8_t broken[MaxRooms], collected[MaxRooms];
    uint8_t roomIndex, count;

    void enter(const Dungeon &dungeon, uint8_t room);
    bool intact(uint8_t index) const;
    DropKind dropAt(uint8_t index) const;
    int8_t intactAt(int16_t x, int16_t y) const;
    bool breakAt(int16_t x, int16_t y);
    void smash(uint8_t index);
    void collect(uint8_t index);
};

}
