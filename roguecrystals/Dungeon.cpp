#include "Dungeon.h"
#include "SeedRandom.h"

namespace rogue {

// Later floors share the basic door positions and use their own chamber cutouts.
static constexpr RoomTemplate Templates[] = {
    // Cave entrance, wide cavern, and narrow grotto.
    {{17, 28, 110, 117}, {{13, 24, 50, 49}}, 1, CenterX, CenterY},
    {{8, 36, 119, 109}, {{79, 86, 123, 113}}, 1, CenterX, CenterY},
    {{27, 23, 100, 122}, {{23, 19, 50, 61}, {78, 86, 104, 126}}, 2, CenterX, CenterY},
    {{12, 27, 115, 118}, {{34, 51, 44, 63}, {83, 83, 93, 95}}, 2, CenterX, CenterY},
    {{19, 29, 108, 116}, {{32, 42, 42, 53}, {86, 91, 96, 102}}, 2, CenterX, CenterY},
    {{27, 38, 100, 108}, {{36, 46, 48, 54}, {80, 93, 92, 100}}, 2, CenterX, CenterY},
    {{8, 25, 119, 120}, {{26, 44, 37, 57}, {90, 44, 101, 57}}, 2, CenterX, CenterY},
    {{8, 25, 231, 200}, {{96, 90, 109, 104}, {129, 121, 145, 137}}, 2, 120, 113},
    // Cistern. Recessed banks make a bent landing, broad basin, and narrow channel.
    {{17, 28, 110, 117}, {{79, 22, 117, 60}, {10, 89, 47, 123}}, 2, CenterX, CenterY},
    {{8, 36, 119, 109}, {{1, 30, 42, 59}, {89, 30, 126, 54}}, 2, CenterX, CenterY},
    {{27, 23, 100, 122}, {{81, 17, 107, 56}, {20, 86, 52, 128}}, 2, CenterX, CenterY},
    // Keep. Squared alcoves shape the gatehouse, cross hall, and guard gallery.
    {{17, 28, 110, 117}, {{12, 23, 48, 50}, {80, 23, 115, 50}}, 2, CenterX, CenterY},
    {{8, 36, 119, 109}, {{3, 86, 47, 114}, {81, 86, 124, 114}}, 2, CenterX, CenterY},
    {{27, 23, 100, 122}, {{22, 18, 47, 52}, {81, 87, 105, 127}}, 2, CenterX, CenterY},
};

const RoomTemplate &Dungeon::shape(Layout layout) const {
    static constexpr uint8_t offsets[] = {0, LayoutCount, LayoutCount + 3};
    return Templates[layout + (layout <= Tall ? offsets[uint8_t(floor)] : 0)];
}

static const int8_t StepX[] = {0, 1, 0, -1};
static const int8_t StepY[] = {-1, 0, 1, 0};
static const Layout BranchLayouts[] = {Wide, Tall, Pillars, Alcove};

static Direction opposite(Direction direction) {
    return Direction((direction + 2) % DirectionCount);
}

int8_t Room::doorCellX(uint8_t slot) const {
    const uint8_t side = slot % DirectionCount;
    return x + (side == East ? span() - 1 : (side == West ? 0 : slot / DirectionCount));
}

int8_t Room::doorCellY(uint8_t slot) const {
    const uint8_t side = slot % DirectionCount;
    return y + (side == South ? span() - 1 : (side == North ? 0 : slot / DirectionCount));
}

int Room::doorCenter(uint8_t slot) const {
    const RoomTemplate &shape = Templates[layout];
    const uint8_t side = slot % DirectionCount;
    const bool horizontalWall = side == North || side == South;
    const int center = horizontalWall ? shape.doorX : shape.doorY;
    if (span() == 1)
        return center;
    const RoomRect &r = shape.bounds;
    const int quarter = horizontalWall ? (r.right - r.left + 1) / 4
                                          : (r.bottom - r.top + 1) / 4;
    return slot < DirectionCount ? center - quarter : center + quarter;
}

static bool vacant(const Dungeon &dungeon, int8_t x, int8_t y) {
    if (x < -GridHalfWidth || x > GridHalfWidth || y < -GridHalfHeight || y > GridHalfHeight)
        return false;
    for (uint8_t i = 0; i < dungeon.count; ++i) {
        const Room &room = dungeon.rooms[i];
        if (x >= room.x && x < room.x + room.span() && y >= room.y && y < room.y + room.span())
            return false;
    }
    return true;
}

static bool branchCell(const Dungeon &dungeon, int8_t x, int8_t y) {
    const Room &boss = dungeon.rooms[MainRooms - 1];
    return vacant(dungeon, x, y) && !(x == boss.x && y == boss.y - 1);
}

static void addRoom(Dungeon &dungeon, uint8_t parent, uint8_t door, Layout layout,
                    uint8_t entryLane = 0) {
    const uint8_t index = dungeon.count++;
    Room &from = dungeon.rooms[parent];
    const Direction side = Direction(door % DirectionCount);
    int8_t x = from.doorCellX(door) + StepX[side];
    int8_t y = from.doorCellY(door) + StepY[side];
    if (layout == GrandCavern) {
        x -= side == West ? 1 : (side == East ? 0 : entryLane);
        y -= side == North ? 1 : (side == South ? 0 : entryLane);
    }
    dungeon.rooms[index] = {x, y, layout,
        {NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom}};
    from.doors[door] = index;
    dungeon.rooms[index].doors[opposite(side) + entryLane * DirectionCount] = parent;
}

static bool placeGrandCavern(Dungeon &dungeon, Random &random) {
    uint8_t options[MainRooms * 2 * DirectionCount];
    uint8_t optionCount = 0;
    for (uint8_t i = 0; i < MainRooms - 1; ++i) {
        const Room &from = dungeon.rooms[i];
        for (uint8_t d = 0; d < DirectionCount; ++d) {
            for (uint8_t lane = 0; lane < 2; ++lane) {
                const int8_t x = from.x + StepX[d] - (d == West ? 1 : (d == East ? 0 : lane));
                const int8_t y = from.y + StepY[d] - (d == North ? 1 : (d == South ? 0 : lane));
                if (branchCell(dungeon, x, y) && branchCell(dungeon, x + 1, y)
                    && branchCell(dungeon, x, y + 1) && branchCell(dungeon, x + 1, y + 1)) {
                    const Room cavern{x, y, GrandCavern, {}};
                    for (uint8_t slot = 0; slot < cavern.doorCount(); ++slot) {
                        const uint8_t side = slot % DirectionCount;
                        if (branchCell(dungeon, cavern.doorCellX(slot) + StepX[side],
                                       cavern.doorCellY(slot) + StepY[side])) {
                            options[optionCount++] = (i * DirectionCount + d) * 2 + lane;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (!optionCount)
        return false;
    const uint8_t choice = options[random.pick(optionCount)];
    addRoom(dungeon, choice / (2 * DirectionCount), (choice / 2) % DirectionCount,
            GrandCavern, choice % 2);
    return true;
}

uint32_t Dungeon::floorSeed() const {
    if (floor == Floor::Keep)
        return seed ^ 0x647ea913u;
    return floor == Floor::Cistern ? seed ^ 0x9fc35d2bu : seed;
}

void Dungeon::generate(uint32_t runSeed, Floor theme) {
    seed = runSeed;
    floor = theme;
    Random random{floorSeed()};
    // Retry a boxed-in path. The last attempt is a straight path with space for the cavern.
    for (uint8_t attempt = 0; attempt <= 16; ++attempt) {
        count = 1;
        rooms[0] = {0, 0, Entrance, {NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom, NoRoom}};
        while (count < MainRooms) {
            Direction options[DirectionCount];
            uint8_t optionCount = 0;
            const Room &from = rooms[count - 1];
            const bool bossNext = count == MainRooms - 1;
            for (uint8_t d = 0; d < DirectionCount; ++d) {
                if (attempt == 16 && d != East)
                    continue;
                if (bossNext && d != East && d != West)
                    continue;
                const int8_t x = from.x + StepX[d];
                const int8_t y = from.y + StepY[d];
                if (vacant(*this, x, y) && (!bossNext || vacant(*this, x, y - 1)))
                    options[optionCount++] = Direction(d);
            }
            if (!optionCount)
                break;
            const Direction direction = options[random.pick(optionCount)];
            const Layout layout = bossNext ? Guardian
                : count == 2 ? Cache : Layout(Wide + random.pick(3));
            addRoom(*this, count - 1, direction, layout);
        }
        if (count == MainRooms && placeGrandCavern(*this, random))
            break;
    }

    rooms[MainRooms - 1].doors[North] = FloorExit;
    const uint8_t targetCount = MinRooms + random.pick(MaxRooms - MinRooms + 1);
    constexpr uint8_t DoorSlots = 2 * DirectionCount;
    while (count < targetCount) {
        uint8_t candidates[MaxRooms * DirectionCount + DirectionCount];
        uint8_t candidateCount = 0;
        for (uint8_t i = count == MainRooms + 1 ? MainRooms : 0; i < count; ++i) {
            if (i == MainRooms - 1)
                continue;
            const Room &room = rooms[i];
            for (uint8_t slot = 0; slot < room.doorCount(); ++slot) {
                const uint8_t d = slot % DirectionCount;
                const int8_t x = room.doorCellX(slot) + StepX[d];
                const int8_t y = room.doorCellY(slot) + StepY[d];
                if (room.doors[slot] == NoRoom && branchCell(*this, x, y))
                    candidates[candidateCount++] = i * DoorSlots + slot;
            }
        }
        if (!candidateCount)
            break;
        const uint8_t choice = candidates[random.pick(candidateCount)];
        const Layout layout = BranchLayouts[random.pick(sizeof BranchLayouts / sizeof BranchLayouts[0])];
        addRoom(*this, choice / DoorSlots, choice % DoorSlots, layout);
    }
}

bool Explorer::discovered(int8_t index) const {
    return index >= 0 && index < MaxRooms && (visited & (uint32_t(1) << index));
}

void Explorer::begin() {
    room = 0;
    visited = 1;
    x = CenterX;
    y = CenterY;
    atExit = false;
}

static int8_t doorAt(const Room &room, Direction side, int x, int y) {
    const int position = side == North || side == South ? x : y;
    for (uint8_t slot = side; slot < room.doorCount(); slot += DirectionCount) {
        const int offset = position - room.doorCenter(slot);
        if (room.doors[slot] != NoRoom
            && offset >= MageRadius - DoorHalfWidth && offset <= DoorHalfWidth - MageRadius)
            return room.doors[slot];
    }
    return NoRoom;
}

void Explorer::move(const Dungeon &dungeon, int8_t dx, int8_t dy, bool doorsLocked) {
    if (atExit)
        return;

    // Resolve one axis at a time so the mage slides along walls and rocks.
    for (uint8_t axis = 0; axis < 2; ++axis) {
        const int nextX = x + (axis == 0 ? dx : 0);
        const int nextY = y + (axis == 1 ? dy : 0);
        const Room &current = dungeon.rooms[room];
        const RoomTemplate &shape = dungeon.shape(current.layout);
        const RoomRect &bounds = shape.bounds;
        Direction wall = DirectionCount;
        if (nextX < bounds.left + MageRadius)
            wall = West;
        else if (nextX > bounds.right - MageRadius)
            wall = East;
        else if (nextY < bounds.top + MageRadius)
            wall = North;
        else if (nextY > bounds.bottom - MageRadius)
            wall = South;

        if (wall != DirectionCount) {
            const int8_t target = doorAt(current, wall, nextX, nextY);
            if (doorsLocked || target == NoRoom)
                continue;
            if (target == FloorExit) {
                atExit = true;
                return;
            }
            const Room &arrival = dungeon.rooms[target];
            uint8_t entrySlot = opposite(wall);
            if (arrival.span() == 2 && arrival.doors[entrySlot] != room)
                entrySlot += DirectionCount;
            room = target;
            visited |= uint32_t(1) << room;
            const RoomTemplate &destination = Templates[arrival.layout];
            const RoomRect &entry = destination.bounds;
            const int center = arrival.doorCenter(entrySlot);
            constexpr int inset = MageRadius + 2;
            if (wall == North || wall == South) {
                x = center;
                y = wall == North ? entry.bottom - inset : entry.top + inset;
            } else {
                x = wall == East ? entry.left + inset : entry.right - inset;
                y = center;
            }
            return;
        }

        bool blocked = false;
        for (uint8_t i = 0; i < shape.rockCount; ++i) {
            const RoomRect &rock = shape.rocks[i];
            if (nextX >= rock.left - MageRadius && nextX <= rock.right + MageRadius
                && nextY >= rock.top - MageRadius && nextY <= rock.bottom + MageRadius) {
                blocked = true;
                break;
            }
        }
        if (!blocked) {
            x = nextX;
            y = nextY;
        }
    }
}

}
