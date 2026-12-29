#line 1 "/home/mike/code/chgame/roguecrystals/Dungeon.h"
#pragma once

#include <stdint.h>

namespace rogue {

enum Direction : uint8_t { North, East, South, West, DirectionCount };
enum class Floor : uint8_t { Cave, Cistern, Keep };
enum Layout : uint8_t { Entrance, Wide, Tall, Pillars, Cache, Alcove, Guardian, GrandCavern, LayoutCount };

constexpr int8_t NoRoom = -1;
constexpr int8_t FloorExit = -2;
constexpr uint8_t MinRooms = 24;
constexpr uint8_t MaxRooms = 28;
constexpr int8_t GridHalfWidth = 4;
constexpr int8_t GridHalfHeight = 3;
static_assert(MaxRooms <= 32, "Visited rooms must fit the discovery mask");
constexpr uint8_t MainRooms = 5;
constexpr int16_t CenterX = 64;
constexpr int16_t CenterY = 73;
constexpr int16_t DoorHalfWidth = 8;
constexpr int16_t MageRadius = 3;

struct Rect {
    int16_t left, top, right, bottom;
};

struct RoomTemplate {
    Rect bounds;
    Rect rocks[2];
    uint8_t rockCount;
    int16_t doorX, doorY;
};

struct Room {
    int8_t x, y;
    Layout layout;
    int8_t doors[2 * DirectionCount];

    uint8_t span() const { return layout == GrandCavern ? 2 : 1; }
    uint8_t doorCount() const { return span() * DirectionCount; }
    int8_t doorCellX(uint8_t slot) const;
    int8_t doorCellY(uint8_t slot) const;
    int16_t doorCenter(uint8_t slot) const;
};

struct Dungeon {
    Room rooms[MaxRooms];
    uint8_t count;
    uint32_t seed;
    Floor floor;

    uint32_t floorSeed() const;
    void generate(uint32_t runSeed, Floor theme = Floor::Cave);
};

struct Explorer {
    uint8_t room;
    uint32_t visited;
    int16_t x, y;
    bool atExit;

    bool discovered(int8_t index) const;
    void begin();
    void move(const Dungeon &dungeon, int8_t dx, int8_t dy, bool doorsLocked = false);
};

extern const RoomTemplate Templates[LayoutCount];

}
