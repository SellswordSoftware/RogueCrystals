#include <Arduino.h>
#line 1 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
#include <CHGame.h>
#include "Enemy.h"
#include "Scenery.h"
#include "CrystalRewards.h"
#include "WardenSprites.h"
#include "VictoryArt.h"
#include "TitleArt.h"
#include "Sounds.h"

using namespace rogue;

enum Colour : uint8_t {
    Void, StoneDark, Stone, StoneEdge, FloorDark, FloorLight, Ink, White,
    Amethyst, Lilac, Turquoise, Gold, GoblinGreen, Ember, Oak, Slate
};

struct PaintRect { int8_t dx, dy; uint8_t width, height; Colour colour; };

[[gnu::noinline]] static void drawPaint(int, int, const PaintRect *, uint8_t);

static const uint16_t Palette[16] = {
    0x112, 0x223, 0x445, 0x667, 0x334, 0x455, 0x212, 0xeed,
    0x84a, 0xc9e, 0x6dc, 0xeb6, 0x8a4, 0xf63, 0x653, 0x789
};

static const uint16_t CisternPalette[16] = {
    0x123, 0x234, 0x356, 0x587, 0x344, 0x466, 0x212, 0xeed,
    0x84a, 0xc9e, 0x6dc, 0xeb6, 0x8a4, 0xf63, 0x653, 0x789
};

static const uint16_t KeepPalette[16] = {
    0x212, 0x324, 0x657, 0x989, 0x434, 0x545, 0x212, 0xeed,
    0x84a, 0xc9e, 0x6dc, 0xeb6, 0x8a4, 0xf63, 0x653, 0x789
};

static const char RoomNames[] =
    "CAVE ENTRANCE\0"
    "WIDE CAVERN\0"
    "NARROW GROTTO\0"
    "STONE PILLARS\0"
    "PROSPECTOR'S CACHE\0"
    "SIDE ALCOVE\0"
    "GUARDIAN CHAMBER\0"
    "GRAND CAVERN\0";

static const char CisternNames[] =
    "CISTERN ENTRY\0"
    "SLUICE WALK\0"
    "FLOODED ARCHES\0"
    "VALVE GALLERY\0"
    "SLUICE AMBUSH\0"
    "SERVICE NICHE\0"
    "DRAINED BASIN\0"
    "RESERVOIR HALL\0";

static const char KeepNames[] =
    "PRISM KEEP\0"
    "CASTLE HALL\0"
    "ARCHED PASSAGE\0"
    "COLUMN COURT\0"
    "SENTINEL VAULT\0"
    "GUARD POST\0"
    "THRONE ROOM\0"
    "GRAND GALLERY\0";

static const Colour SpellColours[SpellCount] = {Turquoise, Ember, Lilac, Gold, Slate, GoblinGreen, Amethyst};
static const char *const PassiveNames[] = {"RIME HALO", "STATIC PEARL", "SEED HUSK", "FAULTSTONE", "EMBER GLASS", "JET SHARD", "SPORE BEAD"};
static const Colour PassiveColours[] = {Turquoise, Gold, GoblinGreen, Slate, Ember, Turquoise, Lilac};
static_assert(sizeof PassiveNames / sizeof PassiveNames[0] == uint8_t(Passive::Count),
              "Each passive must have a pickup label");

enum class Screen : uint8_t { Title, Picker, CrystalReward, Cave, Descent, FloorEnd, Defeat };
static Screen screen = Screen::Title;
static Dungeon dungeon;
static Explorer mage;
static SpellCast cast, secondary;
static Passives passives;
static bool secondaryEquipped, waitForSecondaryRelease;
static uint32_t claimedRewards;
static CrystalOffers rewardOffers;
static bool oldestOnA;
static uint32_t savedRunSeed;
static Starter savedStarter;
static uint8_t rewardChoice, rewardHold, cacheWave, cacheWaveDelay;
static bool rewardReady;
constexpr uint8_t RewardHoldFrames = 24;
constexpr uint8_t CacheWaveGap = 42;
static Scenery scenery;
static DropKind pickupNotice;
static uint8_t pickupFrames;
static Enemy roomEnemies[RoomEnemyCount];
static uint32_t clearedEncounters;
static uint8_t hearts, invulnerable, roomGrace;
static uint32_t combatFrame;
static Starter selected = Starter::Ice;
static Screen pickerReturn = Screen::Title;
static bool waitForCastRelease;
static uint32_t titleFrames;
static uint32_t descentStarted;
static bool hasSeed;

#line 102 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool encounterActive();
#line 109 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool doorsLocked();
#line 113 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void enterEncounter();
#line 125 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void enterFloor(Floor floor, uint32_t runSeed);
#line 146 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void startCave(uint32_t seed, Starter starter);
#line 161 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool nextActiveGoesOnA();
#line 165 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void equipActive(Starter spell);
#line 230 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void centered(int y, const char *label, Colour colour);
#line 234 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawArtwork(const uint8_t *pixels, uint8_t width, uint8_t height, uint8_t left, uint8_t top, uint8_t scale);
#line 267 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawTitle();
#line 277 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawPickerCrystal(int x, int y, uint8_t starter);
#line 311 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCrystalCard(int x, uint8_t index, bool focused);
#line 319 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawPicker();
#line 329 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawPassiveIcon(Passive passive, int x, int y);
#line 496 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawRewardCard(int x, CrystalId crystal, bool focused);
#line 512 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCrystalReward();
#line 545 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawWindupDots(int x, int y, int vx, int vy, int first, int count, uint8_t width, uint8_t height, Colour colour);
#line 554 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawKeepGuard(const Enemy &enemy, const RoomTemplate &room, int x, int y);
#line 764 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawGoblin(const Enemy &enemy, int x, int y);
#line 859 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawBat(const Enemy &enemy, int x, int y);
#line 895 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawSlime(const Enemy &enemy, int x, int y);
#line 937 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawWarden(const Enemy &enemy, const RoomTemplate &room, int x, int y);
#line 972 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawGuardian(const Enemy &enemy, int x, int y);
#line 1015 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCisternEnemy(const Enemy &enemy, int x, int y);
#line 1148 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawRimeHalo(int x, int y);
#line 1161 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawSporePulse(int viewX, int viewY);
#line 1179 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawReactionJump(const ReactionJump &jump, int viewX, int viewY);
#line 1196 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawBriarPatch(const BriarPatch &patch, const RoomTemplate &room, int viewX, int viewY);
#line 1219 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawPaint(int x, int y, const PaintRect *rects, uint8_t count);
#line 1226 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawSpells(const SpellCast &cast, const RoomTemplate &room, int viewX, int viewY);
#line 1373 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawMap();
#line 1396 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawSpellSlot(int x, const char *button, const SpellCast &slot, bool equipped);
#line 1418 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool rewardClaimedHere();
#line 1422 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool chestRewardPending();
#line 1428 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static bool nearRewardChest();
#line 1432 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static int cameraOffset(int follow, int maxOffset);
#line 1438 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawScenery(int viewX, int viewY);
#line 1504 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void collectSceneryDrop();
#line 1527 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawObstacle(const Rect &rock, int viewX, int viewY, bool carved, bool mirror);
#line 1582 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawRewardChest();
#line 1611 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCacheMarker(uint8_t side, int center, const Rect &r);
#line 1626 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCisternFloor(const Rect &bounds, const Rect &r, int viewX, int viewY, Layout layout);
#line 1656 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawKeepFloor(const Rect &bounds, const Rect &r, int viewX, int viewY);
#line 1693 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawCave();
#line 1903 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawVictory();
#line 1909 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
static void drawDescent();
#line 1935 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
void setup();
#line 1948 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
void loop();
#line 102 "/home/mike/code/chgame/roguecrystals/roguecrystals.ino"
[[gnu::noinline]] static bool encounterActive() {
    for (const Enemy &enemy : roomEnemies)
        if (enemy.hp)
            return true;
    return false;
}

static bool doorsLocked() {
    return cacheWaveDelay || encounterActive();
}

static void enterEncounter() {
    roomGrace = SpellFrameRate;
    cacheWaveDelay = 0;
    cacheWave = dungeon.rooms[mage.room].layout == Cache ? 1 : 0;
    if (clearedEncounters & (uint32_t(1) << mage.room)) {
        for (Enemy &enemy : roomEnemies)
            enemy = {};
    } else {
        populateEncounter(roomEnemies, dungeon, mage);
    }
}

static void enterFloor(Floor floor, uint32_t runSeed) {
    dungeon.generate(runSeed, floor);
    mage.begin();
    cast.clearRoom();
    secondary.clearRoom();
    passives.clearRoom();
    claimedRewards = 0;
    clearedEncounters = 0;
    scenery = {};
    scenery.enter(dungeon, mage.room);
    pickupFrames = 0;
    invulnerable = 0;
    combatFrame = 0;
    waitForCastRelease = true;
    waitForSecondaryRelease = true;
    enterEncounter();
    pal::init(floor == Floor::Keep ? KeepPalette : floor == Floor::Cistern ? CisternPalette : Palette);
    pal::setCycling(false);
    screen = Screen::Cave;
}

static void startCave(uint32_t seed, Starter starter) {
    cast.begin(starter);
    spellPower = {};
    secondary = {};
    passives = {};
    oldestOnA = true;
    secondaryEquipped = false;
    rewardChoice = 0;
    hearts = 3;
    savedRunSeed = seed;
    savedStarter = starter;
    hasSeed = true;
    enterFloor(Floor::Cave, seed);
}

static bool nextActiveGoesOnA() {
    return secondaryEquipped && oldestOnA;
}

static void equipActive(Starter spell) {
    ++spellPower.pickups;
    SpellCast &slot = nextActiveGoesOnA() ? cast : secondary;
    const uint8_t tempo = cast.tempo;
    const int8_t dx = cast.aimX;
    const int8_t dy = cast.aimY;
    slot.begin(spell);
    slot.face(dx, dy);
    slot.tempo = tempo;
    if (secondaryEquipped)
        oldestOnA = !oldestOnA;
    secondaryEquipped = true;
}

#if CHGAME_DEBUG
static bool debugHook(char command, const char *args) {
    if (command != 'G')
        return false;
    startCave(dbg::parseNum(args, 16), selected);
    return true;
}
#endif

// Each byte stores a palette index and a horizontal run length minus one.
static void drawSpriteRuns(const uint8_t *run, const Colour *colours, int x, int y,
                           uint8_t width, uint8_t height, bool flash, bool mirror = false) {
    SpriteReader reader{run};
    for (uint8_t row = 0; row < height; ++row) {
        for (uint8_t col = 0; col < width;) {
            const uint8_t packed = reader.next();
            const uint8_t index = packed >> 4;
            const uint8_t length = (packed & 15) + 1;
            if (index) {
                const int spriteX = mirror ? width - col - length : col;
                gfx_fillRect(x + spriteX, y + row, length, 1,
                             flash && index != 1 ? White : colours[index]);
            }
            col += length;
        }
    }
}

static void drawMage(int x, int y, bool facingLeft = false) {
    static constexpr uint8_t spriteRuns[] = {
        0x0b,
        0x04, 0x10, 0x05,
        0x03, 0x10, 0x30, 0x10, 0x04,
        0x02, 0x10, 0x20, 0x31, 0x10, 0x03,
        0x01, 0x10, 0x21, 0x31, 0x10, 0x01, 0x50, 0x00,
        0x01, 0x10, 0x20, 0x11, 0x20, 0x10, 0x00, 0x10, 0x50, 0x10,
        0x01, 0x10, 0x20, 0x10, 0x60, 0x11, 0x01, 0x40, 0x00,
        0x02, 0x10, 0x30, 0x11, 0x20, 0x10, 0x41, 0x00,
        0x01, 0x10, 0x21, 0x31, 0x20, 0x10, 0x41, 0x00,
        0x01, 0x10, 0x23, 0x11, 0x00, 0x40, 0x00,
        0x01, 0x10, 0x30, 0x22, 0x10, 0x01, 0x40, 0x00,
        0x02, 0x10, 0x21, 0x10, 0x02, 0x40, 0x00,
        0x02, 0x10, 0x00, 0x11, 0x04,
        0x0b,
    };
    PACK_SPRITE(sprite);
    static const Colour colours[] = {Void, Ink, Amethyst, Lilac, Oak, Turquoise, White};
    gfx_fillRect(x - 4, y + 5, 8, 2, Ink);
    drawSpriteRuns(sprite, colours, x - 6, y - 7, 12, 14, false, facingLeft);
}

static void centered(int y, const char *label, Colour colour) {
    text35((128 - text35Width(label)) / 2, y, label, colour);
}

[[gnu::noinline]] static void drawArtwork(const uint8_t *pixels, uint8_t width, uint8_t height,
                                          uint8_t left, uint8_t top, uint8_t scale) {
    SpriteReader stream{pixels};
    uint8_t row[128];
    uint8_t remaining = 0;
    uint8_t colour = 0;
    bool copyAbove = false;
    for (uint8_t y = 0; y < height; ++y) {
        for (uint8_t x = 0; x < width; ++x) {
            if (!remaining) {
                copyAbove = !stream.read(1);
                if (copyAbove) {
                    remaining = stream.read(5) + 1;
                } else {
                    const bool repeated = stream.read(1);
                    colour = stream.read(4);
                    remaining = repeated ? stream.read(4) + 2 : 1;
                }
            }
            if (!copyAbove)
                row[x] = colour;
            --remaining;
        }
        for (uint8_t x = 0; x < width;) {
            const uint8_t start = x++;
            while (x < width && row[x] == row[start])
                ++x;
            gfx_fillRect(left + start * scale, top + y * scale,
                         (x - start) * scale, scale, row[start]);
        }
    }
}

static void drawTitle() {
    gfx_clear(Void);
    text35x2(45, 4, "ROGUE", Colour(11));
    text35x2(33, 17, "CRYSTALS", Colour(7));
    drawArtwork(TitlePixels, 126, 72, 1, 31, 1);
    centered(108, "A  NEW RUN", Colour(15));
    if (hasSeed)
        centered(119, "B  REPLAY SEED", Colour(7));
}

static void drawPickerCrystal(int x, int y, uint8_t starter) {
    static constexpr uint8_t facetsRuns[] = {
        0x09, 0x40, 0x07,
        0x08, 0x40, 0x30, 0x20, 0x06,
        0x07, 0x40, 0x31, 0x20, 0x10, 0x05,
        0x06, 0x40, 0x32, 0x21, 0x10, 0x04,
        0x06, 0x40, 0x32, 0x21, 0x10, 0x04,
        0x06, 0x40, 0x32, 0x21, 0x10, 0x04,
        0x02, 0x40, 0x02, 0x40, 0x32, 0x21, 0x10, 0x04,
        0x01, 0x40, 0x30, 0x20, 0x01, 0x33, 0x21, 0x10, 0x01, 0x40, 0x01,
        0x01, 0x32, 0x20, 0x00, 0x33, 0x21, 0x10, 0x00, 0x40, 0x30, 0x20, 0x00,
        0x01, 0x10, 0x32, 0x20, 0x10, 0x32, 0x21, 0x10, 0x40, 0x31, 0x20, 0x00,
        0x02, 0x10, 0x32, 0x20, 0x32, 0x21, 0x10, 0x31, 0x20, 0x10, 0x00,
        0x02, 0x10, 0x32, 0x20, 0x32, 0x21, 0x32, 0x20, 0x10, 0x00,
        0x03, 0x10, 0x30, 0x21, 0x32, 0x21, 0x32, 0x10, 0x01,
        0x03, 0x10, 0x30, 0x21, 0x32, 0x21, 0x31, 0x20, 0x10, 0x01,
        0x04, 0x10, 0x21, 0x32, 0x21, 0x30, 0x20, 0x10, 0x02,
        0x05, 0x10, 0x21, 0x31, 0x22, 0x10, 0x03,
        0x06, 0x10, 0x23, 0x11, 0x04,
        0x07, 0x14, 0x05,
    };
    PACK_SPRITE(facets);
    static const Colour shades[SpellCount][5] = {
        {Void, Slate, Turquoise, White, White},
        {Void, Oak, Ember, Gold, White},
        {Void, Amethyst, Lilac, White, White},
        {Void, Oak, Gold, Ember, White},
        {Void, Stone, Slate, StoneEdge, White},
        {Void, Oak, GoblinGreen, Turquoise, White},
        {Void, Amethyst, Lilac, Amethyst, White},
    };
    drawSpriteRuns(facets, shades[starter], x, y, 19, 18, false);
}

static void drawCrystalCard(int x, uint8_t index, bool focused) {
    gfx_fillRect(x, 34, 36, 43, focused ? SpellColours[index] : Stone);
    gfx_fillRect(x + 1, 35, 34, 41, FloorDark);
    drawPickerCrystal(x + 8, 40, index);
    const char *name = Spells[index].name;
    text35(x + (36 - text35Width(name)) / 2, 63, name, focused ? White : Slate);
}

static void drawPicker() {
    gfx_clear(Void);
    centered(13, "CHOOSE YOUR CRYSTAL", White);
    for (uint8_t i = 0; i < StarterCount; ++i)
        drawCrystalCard(6 + i * 40, i, i == uint8_t(selected));
    centered(85, Spells[uint8_t(selected)].description, SpellColours[uint8_t(selected)]);
    centered(106, "LEFT / RIGHT TO CHOOSE", Slate);
    centered(117, "A  START   B  BACK", Gold);
}

static void drawPassiveIcon(Passive passive, int x, int y) {
    static constexpr uint8_t StaticPearlRuns[] = {
        0x0a,
        0x01, 0x16, 0x01,
        0x00, 0x12, 0x22, 0x10, 0x41, 0x00,
        0x00, 0x10, 0x20, 0x32, 0x22, 0x10, 0x00,
        0x00, 0x10, 0x20, 0x32, 0x22, 0x10, 0x00,
        0x00, 0x10, 0x26, 0x10, 0x00,
        0x00, 0x10, 0x26, 0x10, 0x00,
        0x00, 0x10, 0x26, 0x10, 0x00,
        0x00, 0x12, 0x22, 0x12, 0x00,
        0x01, 0x16, 0x01,
    };
    PACK_SPRITE(StaticPearl);
    static constexpr uint8_t SeedHuskRuns[] = {
        0x0a,
        0x02, 0x54, 0x02,
        0x02, 0x50, 0x21, 0x51, 0x02,
        0x00, 0x10, 0x61, 0x21, 0x62, 0x10, 0x00,
        0x00, 0x10, 0x61, 0x21, 0x62, 0x10, 0x00,
        0x00, 0x10, 0x63, 0x51, 0x60, 0x10, 0x00,
        0x00, 0x10, 0x63, 0x51, 0x60, 0x10, 0x00,
        0x00, 0x10, 0x66, 0x10, 0x00,
        0x02, 0x54, 0x02,
        0x02, 0x54, 0x02,
    };
    PACK_SPRITE(SeedHusk);
    static constexpr uint8_t EmberGlassRuns[] = {
        0x0a,
        0x02, 0x14, 0x02,
        0x02, 0x10, 0x30, 0x41, 0x10, 0x02,
        0x00, 0x10, 0x40, 0x20, 0x30, 0x21, 0x41, 0x10, 0x00,
        0x00, 0x10, 0x41, 0x30, 0x43, 0x10, 0x00,
        0x00, 0x10, 0x41, 0x30, 0x43, 0x10, 0x00,
        0x00, 0x10, 0x46, 0x10, 0x00,
        0x00, 0x12, 0x42, 0x12, 0x00,
        0x02, 0x14, 0x02,
        0x02, 0x14, 0x02,
    };
    PACK_SPRITE(EmberGlass);
    static constexpr uint8_t JetShardRuns[] = {
        0x0a,
        0x06, 0x32, 0x00,
        0x06, 0x32, 0x00,
        0x04, 0x84, 0x00,
        0x00, 0x92, 0x00, 0x84, 0x00,
        0x02, 0x85, 0x01,
        0x02, 0x85, 0x01,
        0x00, 0x74, 0x04,
        0x00, 0x74, 0x04,
        0x0a,
    };
    PACK_SPRITE(JetShard);
    static constexpr uint8_t SporeBeadRuns[] = {
        0x0a,
        0x02, 0x14, 0x02,
        0x02, 0x10, 0xa2, 0x10, 0x02,
        0x00, 0x10, 0xa0, 0x91, 0xa3, 0x10, 0x00,
        0x00, 0x10, 0xa0, 0x90, 0x30, 0xa3, 0x10, 0x00,
        0x00, 0x10, 0xa6, 0x10, 0x00,
        0x00, 0x10, 0xa3, 0x91, 0xa0, 0x10, 0x00,
        0x00, 0x10, 0xa6, 0x10, 0x00,
        0x02, 0x10, 0xa2, 0x10, 0x02,
        0x02, 0x14, 0x02,
    };
    PACK_SPRITE(SporeBead);
    static constexpr uint8_t FaultstoneRuns[] = {
        0x0a,
        0x02, 0x74, 0x02,
        0x02, 0x72, 0x10, 0x70, 0x02,
        0x00, 0x10, 0xb3, 0x10, 0xb1, 0x10, 0x00,
        0x00, 0x10, 0xb1, 0x12, 0xb1, 0x10, 0x00,
        0x00, 0x10, 0xb0, 0x30, 0xb4, 0x10, 0x00,
        0x00, 0x10, 0xb0, 0x30, 0xb4, 0x10, 0x00,
        0x00, 0x10, 0xb0, 0x30, 0xb4, 0x10, 0x00,
        0x00, 0x11, 0x74, 0x11, 0x00,
        0x02, 0x74, 0x02,
    };
    PACK_SPRITE(Faultstone);
    static constexpr uint8_t RimeHaloRuns[] = {
        0x04, 0x80, 0x04,
        0x04, 0x80, 0x04,
        0x01, 0xc1, 0x82, 0xc1, 0x01,
        0x01, 0xc1, 0x82, 0xc1, 0x01,
        0x01, 0x82, 0x30, 0x82, 0x01,
        0x84, 0x30, 0x84,
        0x01, 0x82, 0x30, 0x82, 0x01,
        0x01, 0xc1, 0x82, 0xc1, 0x01,
        0x01, 0xc1, 0x82, 0xc1, 0x01,
        0x04, 0x80, 0x04,
    };
    PACK_SPRITE(RimeHalo);
    static const uint8_t *const sprites[] = {
        RimeHalo, StaticPearl, SeedHusk, Faultstone, EmberGlass, JetShard, SporeBead
    };
    static const Colour colours[] = {
        Void, Ink, Gold, White, Ember, Oak, GoblinGreen, Stone, Turquoise, Lilac, Amethyst, Slate, StoneDark
    };
    drawSpriteRuns(sprites[uint8_t(passive)], colours, x - 5, y - 5, 11, 10, false);
}

// Store each reward line as a five-bit length followed by five-bit glyphs.
static constexpr char RewardAlphabet[] = " %+,-012ABCDEFGHIJKLMNOPRSTUVWYZ";
static constexpr char RewardText[] =
    "FIRES A LONG-RANGE BOLT\0" "FREEZES REGULAR ENEMIES\0"
    "CASTS A SHORT FLAME CONE\0" "BURNS ENEMIES OVER TIME\0"
    "CASTS A WIDE GUST\0" "PUSHES FOES, REFLECTS SHOTS\0"
    "FIRES A FAST SPARK\0" "CHAINS OFF CHILLED FOES\0"
    "FIRES A HEAVY STONE SPIKE\0" "FRACTURES AND PUSHES FOES\0"
    "PLANTS A PATCH OF BRIARS\0" "SLOWS ENEMIES THAT TOUCH IT\0"
    "FIRES A SLOW ORB\0" "POISONS FOR FOUR SECONDS\0"
    "CHILLS NEARBY ENEMIES\0" "SETS UP COLD ARC AND GALE\0"
    "ZAPS AND CHARGES A NEARBY FOE\0" "ARC PIERCES TWO TARGETS\0"
    "DIRECT SPELL KILLS PLANT BRIARS\0" "GALE ADDS THREE THORNS\0"
    "+1 DAMAGE ON CLOSE BOLT HITS\0" "CLOSE FLINT HITS LAUNCH SHARDS\0"
    "EVERY THIRD CAST ADDS FIRE\0" "ICE CAN BURST FROZEN FOES\0"
    "PROJECTILES FLY 20% FASTER\0" "GALE REACHES AND PUSHES FARTHER\0"
    "POISONS NEARBY ENEMIES\0" "FIRE BURSTS, GALE LEAVES TRAIL\0";

struct RewardBlurbs {
    uint8_t data[(sizeof RewardText * 5 + 7) / 8 + 1] = {};
    uint16_t offsets[RewardCrystalCount] = {};

    constexpr RewardBlurbs() {
        uint16_t bit = 0;
        uint16_t first = 0;
        for (uint8_t line = 0; line < 2 * RewardCrystalCount; ++line) {
            if (!(line & 1))
                offsets[line / 2] = bit;
            uint8_t length = 0;
            while (RewardText[first + length])
                ++length;
            append(bit, length);
            for (uint8_t i = 0; i < length; ++i) {
                uint8_t glyph = 0;
                while (RewardAlphabet[glyph] != RewardText[first + i])
                    ++glyph;
                append(bit, glyph);
            }
            first += length + 1;
        }
    }

    constexpr void append(uint16_t &bit, uint8_t val) {
        const uint16_t shifted = uint16_t(val) << (bit & 7);
        data[bit / 8] |= uint8_t(shifted);
        data[bit / 8 + 1] |= uint8_t(shifted >> 8);
        bit += 5;
    }

    uint8_t read(uint16_t &bit) const {
        const uint16_t pair = data[bit / 8] | (uint16_t(data[bit / 8 + 1]) << 8);
        const uint8_t value = (pair >> (bit & 7)) & 31;
        bit += 5;
        return value;
    }

    void decode(uint16_t &bit, char *text) const {
        const uint8_t length = read(bit);
        for (uint8_t i = 0; i < length; ++i)
            text[i] = RewardAlphabet[read(bit)];
        text[length] = '\0';
    }
};

static constexpr RewardBlurbs Blurbs;

static void drawRewardCard(int x, CrystalId crystal, bool focused) {
    const bool passive = isPassiveCrystal(crystal);
    const uint8_t index = passive ? uint8_t(crystalPassive(crystal)) : crystal;
    const Colour colour = passive ? PassiveColours[index] : SpellColours[index];
    const char *name = passive ? PassiveNames[index] : Spells[index].name;
    gfx_fillRect(x, 29, 57, 44, focused ? colour : Stone);
    gfx_fillRect(x + 1, 30, 55, 42, FloorDark);
    if (passive)
        drawPassiveIcon(Passive(index), x + 28, 44);
    else
        drawPickerCrystal(x + 19, 34, index);
    text35(x + (57 - text35Width(name)) / 2, 54, name, focused ? White : Slate);
    const char *type = passive ? "PASSIVE" : "ACTIVE";
    text35(x + (57 - text35Width(type)) / 2, 64, type, colour);
}

static void drawCrystalReward() {
    gfx_clear(Void);
    const bool guardian = dungeon.rooms[mage.room].layout == Guardian;
    const bool cistern = dungeon.floor == Floor::Cistern;
    const bool keep = dungeon.floor == Floor::Keep;
    const char *title = guardian ? (keep ? "PRISM WARDEN REWARD" : cistern ? "GEODE BROOD REWARD" : "GUARDIAN REWARD")
        : keep ? "SENTINEL VAULT" : cistern ? "SLUICE AMBUSH" : "PROSPECTOR'S CACHE";
    centered(10, title, White);
    centered(19, "CHOOSE ONE CRYSTAL", Gold);
    for (uint8_t i = 0; i < rewardOffers.count; ++i) {
        const int x = rewardOffers.count == 1 ? 35 : 4 + i * 63;
        drawRewardCard(x, rewardOffers.choices[i], i == rewardChoice);
    }
    const CrystalId choice = rewardOffers.choices[rewardChoice];
    const bool passive = isPassiveCrystal(choice);
    const uint8_t index = passive ? uint8_t(crystalPassive(choice)) : choice;
    const Colour colour = passive ? PassiveColours[index] : SpellColours[index];
    uint16_t bit = Blurbs.offsets[choice];
    char line[32];
    Blurbs.decode(bit, line);
    centered(77, line, White);
    Blurbs.decode(bit, line);
    centered(86, line, Slate);
    const char *destination = passive ? "KEEPS BOTH ACTIVE SLOTS" : !secondaryEquipped ? "EQUIP B  +10% POWER"
        : nextActiveGoesOnA() ? "REPLACE A  +10% POWER" : "REPLACE B  +10% POWER";
    centered(96, destination, colour);
    centered(109, "HOLD A TO TAKE", Gold);
    centered(120, "B  LATER", Slate);
    gfx_fillRect(39, 105, 50, 2, Stone);
    if (rewardHold)
        gfx_fillRect(39, 105, 50 * rewardHold / RewardHoldFrames, 2, colour);
}

[[gnu::noinline]] static void drawWindupDots(int x, int y, int vx, int vy,
                                             int first, int count, uint8_t width, uint8_t height,
                                             Colour colour) {
    for (int i = 0; i < count; ++i) {
        const int step = first + i * 2;
        gfx_fillRect(x + vx * step / 16, y + vy * step / 16, width, height, colour);
    }
}

static void drawKeepGuard(const Enemy &enemy, const RoomTemplate &room, int x, int y) {
    static constexpr uint8_t sentinelSpriteRuns[] = {
        0x07, 0x15, 0x05,
        0x06, 0x11, 0x44, 0x10, 0x04,
        0x05, 0x10, 0x47, 0x10, 0x03,
        0x05, 0x10, 0x47, 0x10, 0x03,
        0x05, 0x10, 0x40, 0x26, 0x10, 0x03,
        0x05, 0x10, 0x40, 0x20, 0x84, 0x20, 0x10, 0x03,
        0x05, 0x10, 0x40, 0x22, 0x30, 0x22, 0x10, 0x03,
        0x04, 0x11, 0x40, 0x22, 0x30, 0x22, 0x13, 0x00,
        0x01, 0x12, 0xa0, 0x11, 0x41, 0x20, 0x30, 0x20, 0x44, 0x10, 0x00,
        0x12, 0xa1, 0x50, 0xa1, 0x12, 0x20, 0x40, 0x31, 0x43, 0x10,
        0x10, 0xa2, 0x50, 0x60, 0x50, 0xa2, 0x10, 0x40, 0x31, 0x44, 0x10,
        0x10, 0xa0, 0x51, 0x60, 0x70, 0x60, 0x51, 0xa0, 0x10, 0x33, 0x43, 0x10,
        0x10, 0xa0, 0x50, 0x61, 0x90, 0x62, 0xa0, 0x10, 0x33, 0x40, 0x32, 0x10,
        0x10, 0xa0, 0x50, 0x60, 0x90, 0x71, 0x60, 0x50, 0xa0, 0x10, 0x30, 0x23, 0x32, 0x10,
        0x00, 0x10, 0x50, 0x61, 0x70, 0x61, 0xa0, 0x10, 0x34, 0x20, 0x32, 0x10,
        0x00, 0x10, 0xa0, 0x50, 0x60, 0x70, 0x60, 0xa1, 0x10, 0x34, 0x20, 0x30, 0x12,
        0x01, 0x10, 0xa0, 0x62, 0xa0, 0x10, 0x36, 0x11, 0x01,
        0x02, 0x10, 0xa0, 0x60, 0xa0, 0x10, 0x30, 0x12, 0x30, 0x42, 0x11, 0x01,
        0x03, 0x10, 0xa0, 0x14, 0x00, 0x10, 0x33, 0x11, 0x00,
        0x03, 0x15, 0x02, 0x15, 0x00,
    };
    PACK_SPRITE(sentinelSprite);
    static constexpr uint8_t archerSpriteRuns[] = {
        0x05, 0x10, 0x0c,
        0x04, 0x10, 0x70, 0x10, 0x01, 0x10, 0x08,
        0x03, 0x10, 0x71, 0x60, 0x11, 0x60, 0x08,
        0x02, 0x11, 0x72, 0x10, 0x61, 0x10, 0x01, 0x10, 0x04,
        0x02, 0x10, 0x73, 0x63, 0x01, 0x10, 0x70, 0x10, 0x02,
        0x02, 0x10, 0x60, 0x71, 0x62, 0x20, 0x60, 0x10, 0x00, 0x10, 0x40, 0x70, 0x11, 0x00,
        0x02, 0x10, 0x60, 0x23, 0x81, 0x60, 0x10, 0x00, 0x10, 0x40, 0x72, 0x00,
        0x02, 0x10, 0x60, 0x21, 0x81, 0x21, 0x10, 0x02, 0x40, 0x10, 0x71, 0x10,
        0x02, 0x11, 0x61, 0x20, 0x30, 0x20, 0x60, 0x10, 0x02, 0x40, 0x10, 0x71, 0x10,
        0x02, 0x10, 0x33, 0x60, 0x30, 0x40, 0x30, 0x10, 0x01, 0x40, 0x71, 0x10, 0x00,
        0x01, 0x11, 0x30, 0x62, 0x43, 0x10, 0x01, 0x40, 0x70, 0x11, 0x00,
        0x01, 0x11, 0x30, 0x62, 0x45, 0x95,
        0x01, 0x11, 0x61, 0x81, 0x60, 0x46, 0x10, 0x80, 0x10, 0x00,
        0x02, 0x10, 0x60, 0x80, 0x62, 0x40, 0x31, 0x43, 0x10, 0x81, 0x10,
        0x02, 0x30, 0x64, 0x32, 0x12, 0x40, 0x82, 0x10,
        0x01, 0x10, 0x63, 0x33, 0x13, 0x40, 0x81, 0x10, 0x00,
        0x01, 0x30, 0x61, 0x31, 0x72, 0x12, 0x00, 0x10, 0x40, 0x81, 0x10, 0x00,
        0x00, 0x11, 0x60, 0x30, 0x12, 0x70, 0x30, 0x12, 0x00, 0x10, 0x80, 0x10, 0x02,
        0x02, 0x14, 0x70, 0x11, 0x02, 0x10, 0x04,
        0x03, 0x10, 0x03, 0x10, 0x09,
    };
    PACK_SPRITE(archerSprite);
    static constexpr uint8_t squireSpriteRuns[] = {
        0x0d, 0x10, 0x04,
        0x0c, 0x10, 0x70, 0x12, 0x01,
        0x0b, 0x10, 0x70, 0x90, 0x71, 0x60, 0x10, 0x00,
        0x05, 0x10, 0x02, 0x11, 0x70, 0x90, 0x71, 0x61, 0x10, 0x00,
        0x04, 0x10, 0x40, 0x12, 0x40, 0x10, 0x60, 0x72, 0x82, 0x10,
        0x03, 0x11, 0x44, 0x11, 0x70, 0x61, 0x82, 0x10,
        0x03, 0x10, 0x45, 0x20, 0x10, 0x61, 0x83, 0x10,
        0x03, 0x10, 0x21, 0x83, 0x13, 0x60, 0x80, 0x60, 0x11,
        0x03, 0x10, 0x40, 0x24, 0x30, 0x10, 0x00, 0x11, 0x60, 0x10, 0x01,
        0x00, 0x12, 0x70, 0x31, 0x20, 0x34, 0x10, 0xa0, 0x11, 0x02,
        0x00, 0x10, 0x73, 0x33, 0x42, 0xa0, 0x30, 0x10, 0x03,
        0x11, 0x72, 0x34, 0x41, 0xa0, 0x41, 0x11, 0x02,
        0x10, 0x73, 0x34, 0xa1, 0x43, 0x10, 0x02,
        0x10, 0x70, 0x33, 0x20, 0x31, 0x20, 0x44, 0x11, 0x02,
        0x10, 0x35, 0x21, 0x33, 0x40, 0x30, 0x10, 0x03,
        0x13, 0x39, 0x11, 0x03,
        0x01, 0x11, 0x37, 0x11, 0x05,
        0x01, 0x11, 0x32, 0x11, 0x33, 0x10, 0x05,
        0x02, 0x10, 0x31, 0x11, 0x01, 0x32, 0x11, 0x04,
        0x02, 0x13, 0x03, 0x10, 0x07,
    };
    PACK_SPRITE(squireSprite);
    static constexpr uint8_t squireSwingSpriteRuns[] = {
        0x0f, 0x03,
        0x0f, 0x03,
        0x0f, 0x03,
        0x05, 0x10, 0x02, 0x10, 0x08,
        0x04, 0x10, 0x40, 0x12, 0x40, 0x10, 0x07,
        0x03, 0x11, 0x44, 0x11, 0x06,
        0x03, 0x10, 0x45, 0x20, 0x10, 0x06,
        0x03, 0x10, 0x21, 0x83, 0x11, 0x06,
        0x03, 0x10, 0x40, 0x24, 0x30, 0x10, 0x06,
        0x00, 0x12, 0x70, 0x31, 0x20, 0x34, 0x12, 0x03,
        0x00, 0x10, 0x73, 0x32, 0xa0, 0x43, 0x30, 0x10, 0x03,
        0x11, 0x72, 0x34, 0xa1, 0x42, 0x11, 0x02,
        0x10, 0x73, 0x34, 0x41, 0xa0, 0x42, 0x10, 0x02,
        0x10, 0x70, 0x33, 0x20, 0x31, 0x20, 0x42, 0xa0, 0x40, 0x10, 0x70, 0x12,
        0x10, 0x35, 0x21, 0x33, 0x40, 0x10, 0x70, 0x90, 0x71, 0x10,
        0x13, 0x38, 0x10, 0x70, 0x90, 0x71, 0x60, 0x10,
        0x01, 0x11, 0x37, 0x11, 0x72, 0x81, 0x10,
        0x01, 0x11, 0x32, 0x11, 0x33, 0x10, 0x60, 0x82, 0x60, 0x10,
        0x02, 0x10, 0x31, 0x11, 0x01, 0x32, 0x12, 0x60, 0x80, 0x10, 0x00,
        0x02, 0x13, 0x03, 0x10, 0x04, 0x10, 0x01,
    };
    PACK_SPRITE(squireSwingSprite);
    static constexpr uint8_t wispSpriteRuns[] = {
        0x08, 0x10, 0x09,
        0x07, 0x10, 0x60, 0x10, 0x08,
        0x06, 0x10, 0x60, 0xa0, 0x60, 0x11, 0x06,
        0x04, 0x10, 0x61, 0xa0, 0x20, 0xa1, 0x60, 0x11, 0x04,
        0x03, 0x10, 0x60, 0xa0, 0x21, 0x82, 0x20, 0xa0, 0x60, 0x10, 0x03,
        0x02, 0x10, 0x60, 0xa0, 0x21, 0x90, 0x81, 0x22, 0xa0, 0x60, 0x03,
        0x01, 0x10, 0x61, 0xa0, 0x20, 0x90, 0x81, 0x32, 0x20, 0xa0, 0x60, 0x10, 0x02,
        0x01, 0x10, 0x60, 0xa0, 0x20, 0x90, 0x81, 0x91, 0x31, 0x21, 0xa0, 0x60, 0x10, 0x01,
        0x01, 0x10, 0x60, 0xa0, 0x20, 0x81, 0x35, 0x20, 0xa0, 0x60, 0x10, 0x01,
        0x01, 0x10, 0x60, 0xa0, 0x20, 0x80, 0x20, 0x33, 0x70, 0x30, 0x20, 0xa0, 0x60, 0x10, 0x01,
        0x01, 0x10, 0x60, 0xa0, 0x21, 0x33, 0x70, 0x30, 0x21, 0xa0, 0x60, 0x10, 0x01,
        0x02, 0x10, 0x60, 0xa0, 0x20, 0x32, 0x70, 0x31, 0x20, 0xa0, 0x61, 0x10, 0x01,
        0x02, 0x10, 0x60, 0xa0, 0x22, 0x30, 0x22, 0xa0, 0x61, 0x10, 0x02,
        0x03, 0x10, 0x60, 0xa2, 0x20, 0xa2, 0x61, 0x10, 0x03,
        0x05, 0x11, 0x60, 0xa0, 0x63, 0x11, 0x03,
        0x07, 0x62, 0x13, 0x04,
        0x07, 0x10, 0x61, 0x80, 0x07,
        0x06, 0x10, 0x83, 0x07,
        0x08, 0x80, 0x12, 0x06,
        0x09, 0x10, 0x08,
    };
    PACK_SPRITE(wispSprite);
    static constexpr uint8_t adeptSpriteRuns[] = {
        0x07, 0x10, 0x0a,
        0x06, 0x10, 0x70, 0x10, 0x09,
        0x05, 0x10, 0x71, 0x60, 0x11, 0x07,
        0x04, 0x11, 0x71, 0x62, 0x10, 0x06,
        0x04, 0x10, 0x71, 0x63, 0x10, 0x06,
        0x03, 0x10, 0x72, 0x61, 0x10, 0x61, 0x10, 0x05,
        0x03, 0x10, 0x71, 0x12, 0x81, 0x11, 0x02, 0x80, 0x01,
        0x03, 0x72, 0x10, 0x81, 0x13, 0x01, 0x80, 0x90, 0x80, 0x00,
        0x02, 0x10, 0x71, 0x15, 0x60, 0x11, 0x80, 0x90, 0x80, 0x90, 0x80,
        0x01, 0x11, 0x63, 0x10, 0x64, 0x10, 0x83, 0x10,
        0x01, 0x11, 0x61, 0xa0, 0x62, 0x20, 0x63, 0x80, 0x60, 0x80, 0x60, 0x10,
        0x00, 0x12, 0x62, 0xa0, 0x23, 0x65, 0x11,
        0x00, 0x12, 0x62, 0x20, 0xa0, 0x23, 0x65, 0x10,
        0x00, 0x12, 0x62, 0x20, 0xa0, 0x22, 0x13, 0x60, 0x12,
        0x00, 0x12, 0x61, 0x20, 0xa0, 0x22, 0x60, 0x15, 0x01,
        0x00, 0x11, 0x62, 0x20, 0xa0, 0x22, 0x61, 0x10, 0x01, 0x10, 0x02,
        0x00, 0x11, 0x60, 0xa0, 0x60, 0x21, 0xa0, 0x22, 0x60, 0x10, 0x05,
        0x00, 0x10, 0x60, 0xa2, 0x62, 0x22, 0x61, 0x10, 0x04,
        0x01, 0x10, 0x60, 0x16, 0x60, 0x12, 0x04,
        0x01, 0x10, 0x07, 0x10, 0x07,
    };
    PACK_SPRITE(adeptSprite);
    const bool wisp = enemy.kind == EnemyKind::Wisp;
    const bool adept = enemy.kind == EnemyKind::Adept;
    const bool bursting = adept && enemy.recovery > AdeptRecoveryFrames - RuneBurstFrames;
    if (adept && (enemy.windup || bursting)) {
        const int runeX = x + enemy.stoneX - enemy.x;
        const int runeY = y + enemy.stoneY - enemy.y;
        const Colour colour = bursting ? Lilac : enemy.windup <= 10 ? White : Gold;
        for (int8_t row = -RuneRadius; row <= RuneRadius; ++row) {
            const int span = RuneRadius - abs(row);
            if (bursting)
                gfx_fillRect(runeX - span, runeY + row, 2 * span + 1, 1, colour);
            else {
                gfx_fillRect(runeX - span, runeY + row, 1, 1, colour);
                gfx_fillRect(runeX + span, runeY + row, 1, 1, colour);
            }
        }
        gfx_fillRect(runeX - 3, runeY, 7, 1, colour);
        gfx_fillRect(runeX, runeY - 3, 1, 7, colour);
    }
    if (wisp && enemy.swoop) {
        const int dx = enemy.stoneX - enemy.x;
        const int dy = enemy.stoneY - enemy.y;
        const int targetX = x + dx;
        const int targetY = y + dy;
        static constexpr PaintRect cross[] = {{-5, 0, 11, 1, Gold}, {0, -5, 1, 11, Gold}};
        drawPaint(targetX, targetY, cross, 2);
        const int span = enemy.swoop < WispBlinkFrames / 2
            ? enemy.swoop : WispBlinkFrames - enemy.swoop;
        const int atX = targetX - dx * enemy.swoop / WispBlinkFrames;
        const int atY = targetY - dy * enemy.swoop / WispBlinkFrames;
        gfx_fillRect(atX - span, atY, 2, 2, Lilac);
        gfx_fillRect(atX + span, atY, 2, 2, Turquoise);
        gfx_fillRect(atX, atY - span, 2, 2, White);
        gfx_fillRect(atX, atY + span, 2, 2, Gold);
        return;
    }
    const bool archer = enemy.kind == EnemyKind::Archer;
    const bool squire = enemy.kind == EnemyKind::Squire;
    const bool sentinel = enemy.kind == EnemyKind::Sentinel;
    const bool open = sentinel && (enemy.recovery || enemy.frozen);
    const bool swinging = squire && enemy.recovery > SquireRecoveryFrames - 5;
    const uint8_t *run = adept ? adeptSprite : wisp ? wispSprite : archer ? archerSprite : swinging ? squireSwingSprite
        : squire ? squireSprite : sentinelSprite;
    if ((archer || wisp) && enemy.windup) {
        const Colour aimColour = enemy.windup <= 5 ? White : Lilac;
        for (uint8_t step = 1; step <= 96; ++step) {
            const int dx = enemy.velocityX * step / 64;
            const int dy = enemy.velocityY * step / 64;
            if (!spellPointOpen(room, enemy.x + dx, enemy.y + dy))
                break;
            if (step >= 6)
                gfx_fillRect(x + dx, y + dy, 1, 1, aimColour);
        }
    }
    const Colour gold = open ? Slate : sentinel && (enemy.guardFlash || enemy.windup) ? White : Gold;
    const Colour colours[] = {Void, Ink, StoneDark, Stone, StoneEdge, Oak, Amethyst,
                              squire && enemy.windup ? White : Lilac, Turquoise, White, gold};
    const int lift = swinging || open ? 2 : !archer && enemy.windup ? -1 : 0;
    drawSpriteRuns(run, colours, x - 10, y - 10 + lift, 20, 20, enemy.flash,
                   (enemy.facing > 0) == sentinel);
    if (sentinel && enemy.windup) {
        drawWindupDots(x, y, enemy.velocityX, enemy.velocityY, 5, 5, 2, 2, Gold);
    }
    if (swinging) {
        const int edge = x + enemy.facing * 15;
        gfx_fillRect(edge, y - 7, 2, 14, Lilac);
        gfx_fillRect(edge - enemy.facing * 2, y - 10, 2, 3, Lilac);
        gfx_fillRect(edge - enemy.facing * 2, y + 7, 2, 3, Lilac);
    }
}

static void drawGoblin(const Enemy &enemy, int x, int y) {
    static constexpr uint8_t clubIdleRuns[] = {
        0x0f, 0x01,
        0x0f, 0x01,
        0x0f, 0x01,
        0x00, 0x10, 0x02, 0x13, 0x02, 0x11, 0x03,
        0x00, 0x10, 0x20, 0x11, 0x32, 0x70, 0x12, 0x20, 0x60, 0x10, 0x02,
        0x00, 0x10, 0x32, 0x70, 0x31, 0x70, 0x31, 0x10, 0x61, 0x10, 0x02,
        0x01, 0x10, 0x20, 0x30, 0x10, 0x30, 0x70, 0x10, 0x40, 0x30, 0x10, 0x21, 0x10, 0x02,
        0x02, 0x10, 0x33, 0x70, 0x30, 0x13, 0x03,
        0x03, 0x10, 0x20, 0x41, 0x30, 0x12, 0x20, 0x10, 0x03,
        0x03, 0x10, 0x27, 0x10, 0x03,
        0x02, 0x10, 0x30, 0x23, 0x11, 0x20, 0x10, 0x04,
        0x02, 0x10, 0x30, 0x23, 0x10, 0x00, 0x10, 0x05,
        0x03, 0x10, 0x22, 0x10, 0x08,
        0x03, 0x11, 0x00, 0x11, 0x08,
        0x0f, 0x01,
        0x0f, 0x01,
    };
    PACK_SPRITE(clubIdle);
    static constexpr uint8_t clubRaisedRuns[] = {
        0x0f, 0x01,
        0x0c, 0x11, 0x02,
        0x0b, 0x10, 0x20, 0x60, 0x10, 0x01,
        0x0b, 0x10, 0x61, 0x10, 0x01,
        0x00, 0x10, 0x02, 0x13, 0x02, 0x10, 0x21, 0x10, 0x01,
        0x00, 0x10, 0x20, 0x11, 0x32, 0x70, 0x11, 0x00, 0x12, 0x02,
        0x00, 0x10, 0x32, 0x70, 0x31, 0x70, 0x31, 0x11, 0x20, 0x10, 0x02,
        0x01, 0x10, 0x20, 0x30, 0x10, 0x30, 0x70, 0x10, 0x40, 0x30, 0x10, 0x21, 0x10, 0x02,
        0x02, 0x10, 0x33, 0x70, 0x30, 0x11, 0x20, 0x10, 0x03,
        0x03, 0x10, 0x20, 0x41, 0x30, 0x11, 0x20, 0x10, 0x04,
        0x03, 0x10, 0x25, 0x10, 0x05,
        0x02, 0x10, 0x30, 0x23, 0x10, 0x07,
        0x02, 0x10, 0x30, 0x23, 0x10, 0x07,
        0x03, 0x10, 0x22, 0x10, 0x08,
        0x03, 0x11, 0x00, 0x11, 0x08,
        0x0f, 0x01,
    };
    PACK_SPRITE(clubRaised);
    static constexpr uint8_t clubSwingRuns[] = {
        0x0f, 0x01,
        0x0f, 0x01,
        0x0f, 0x01,
        0x0f, 0x01,
        0x00, 0x10, 0x02, 0x13, 0x08,
        0x00, 0x10, 0x20, 0x11, 0x32, 0x70, 0x11, 0x06,
        0x00, 0x10, 0x32, 0x70, 0x31, 0x70, 0x31, 0x06,
        0x01, 0x10, 0x20, 0x30, 0x10, 0x30, 0x70, 0x10, 0x40, 0x10, 0x06,
        0x02, 0x10, 0x33, 0x70, 0x30, 0x21, 0x10, 0x04,
        0x03, 0x10, 0x20, 0x41, 0x30, 0x10, 0x21, 0x10, 0x04,
        0x03, 0x10, 0x27, 0x10, 0x03,
        0x02, 0x10, 0x30, 0x23, 0x11, 0x22, 0x10, 0x02,
        0x02, 0x10, 0x30, 0x23, 0x11, 0x21, 0x60, 0x10, 0x02,
        0x03, 0x10, 0x22, 0x10, 0x01, 0x10, 0x21, 0x10, 0x02,
        0x03, 0x11, 0x00, 0x11, 0x01, 0x13, 0x02,
        0x0f, 0x01,
    };
    PACK_SPRITE(clubSwing);
    static constexpr uint8_t slingSpriteRuns[] = {
        0x0f,
        0x0b, 0x10, 0x01, 0x10,
        0x0b, 0x60, 0x01, 0x60,
        0x0b, 0x60, 0x21, 0x60,
        0x00, 0x10, 0x02, 0x13, 0x02, 0x10, 0x20, 0x60, 0x10,
        0x00, 0x10, 0x20, 0x11, 0x32, 0x70, 0x11, 0x01, 0x20, 0x10, 0x00,
        0x00, 0x10, 0x32, 0x70, 0x31, 0x70, 0x31, 0x11, 0x20, 0x10, 0x00,
        0x01, 0x10, 0x20, 0x30, 0x10, 0x30, 0x70, 0x10, 0x40, 0x30, 0x10, 0x30, 0x20, 0x10, 0x00,
        0x02, 0x10, 0x33, 0x70, 0x30, 0x10, 0x30, 0x20, 0x10, 0x01,
        0x03, 0x10, 0x20, 0x41, 0x30, 0x11, 0x20, 0x10, 0x02,
        0x03, 0x10, 0x21, 0x50, 0x20, 0x30, 0x20, 0x10, 0x03,
        0x02, 0x10, 0x30, 0x21, 0x60, 0x20, 0x11, 0x04,
        0x02, 0x11, 0x22, 0x60, 0x20, 0x10, 0x04,
        0x03, 0x10, 0x21, 0x10, 0x21, 0x10, 0x04,
        0x02, 0x12, 0x01, 0x12, 0x04,
        0x0f,
    };
    PACK_SPRITE(slingSprite);
    const bool sling = enemy.kind == EnemyKind::Sling;
    constexpr uint8_t FollowThroughFrames = 5;
    const bool followThrough = enemy.recovery > ClubRecoveryFrames - FollowThroughFrames;
    const uint8_t pose = enemy.windup ? 1 : followThrough ? 2 : 0;
    const int top = y - 7 + (!sling && pose == 0 ? 1 : 0);
    if (sling && enemy.windup) {
        drawWindupDots(x, y, enemy.velocityX, enemy.velocityY, 4, 3, 2, 1, Gold);
    }
    if (sling && enemy.windup && (enemy.windup / 4) % 2 == 0)
        gfx_fillRect(x - 8, y - 8, 16, 1, Gold);
    const Colour colours[] = {Void, Ink, Oak, GoblinGreen, White, StoneEdge, Gold,
                              enemy.chill ? Turquoise : GoblinGreen};
    const uint8_t *run = sling ? slingSprite : pose == 1 ? clubRaised : pose == 2 ? clubSwing : clubIdle;
    const uint8_t width = sling ? 16 : 18;
    const bool mirror = enemy.facing != 1;
    drawSpriteRuns(run, colours, x - 8 + (mirror ? 16 - width : 0), top, width, 16, enemy.flash, mirror);
}

static void drawBat(const Enemy &enemy, int x, int y) {
    static constexpr uint8_t spriteRuns[] = {
        0x10, 0x03, 0x05, 0x03, 0x10,
        0x11, 0x02, 0x05, 0x02, 0x11,
        0x10, 0x30, 0x10, 0x01, 0x00, 0x10, 0x01, 0x10, 0x00, 0x01, 0x10, 0x30, 0x10,
        0x10, 0x31, 0x11, 0x00, 0x10, 0x51, 0x10, 0x00, 0x11, 0x31, 0x10,
        0x10, 0x20, 0x32, 0x11, 0x51, 0x11, 0x32, 0x20, 0x10,
        0x00, 0x10, 0x20, 0x30, 0x20, 0x20, 0x50, 0x41, 0x50, 0x20, 0x20, 0x30, 0x20, 0x10, 0x00,
        0x01, 0x10, 0x20, 0x10, 0x20, 0x53, 0x10, 0x20, 0x10, 0x02,
        0x02, 0x10, 0x00, 0x10, 0x52, 0x10, 0x00, 0x10, 0x03,
        0x04, 0x00, 0x10, 0x50, 0x60, 0x10, 0x00, 0x04,
        0x04, 0x01, 0x11, 0x01, 0x04,
        0x04, 0x05, 0x04,
        0x04, 0x05, 0x04,
    };
    PACK_SPRITE(sprite);
    static const Colour colours[] = {Void, Ink, StoneEdge, Amethyst, Gold, Lilac, White};
    const uint8_t flap = (combatFrame / (enemy.swoop ? 3 : 7)) % 4;
    const int8_t wingShift = flap <= 2 ? flap - 1 : 0;
    if (enemy.windup && (enemy.windup / 4) % 2 == 0)
        gfx_fillRect(x - 5, y - 8, 11, 1, Gold);
    SpriteReader reader{sprite};
    for (uint8_t row = 0; row < 12; ++row) {
        for (uint8_t col = 0; col < 16;) {
            const uint8_t packed = reader.next();
            const uint8_t index = packed >> 4;
            const uint8_t length = (packed & 15) + 1;
            const int8_t lift = col < 5 || col > 10 ? wingShift : 0;
            if (index)
                gfx_fillRect(x - 8 + col, y - 5 + row + lift, length, 1,
                             enemy.flash && index != 1 ? White : colours[index]);
            col += length;
        }
    }
}

static void drawSlime(const Enemy &enemy, int x, int y) {
    static constexpr uint8_t slimeRuns[] = {
        0x0f,
        0x08, 0x60, 0x05,
        0x07, 0x60, 0x40, 0x10, 0x04,
        0x07, 0x60, 0x41, 0x10, 0x03,
        0x03, 0x10, 0x01, 0x10, 0x60, 0x41, 0x10, 0x03,
        0x02, 0x10, 0x60, 0x11, 0x60, 0x30, 0x41, 0x10, 0x03,
        0x02, 0x10, 0x41, 0x30, 0x60, 0x32, 0x11, 0x02,
        0x01, 0x10, 0x61, 0x37, 0x10, 0x01,
        0x01, 0x10, 0x60, 0x30, 0x10, 0x32, 0x10, 0x31, 0x20, 0x10, 0x01,
        0x00, 0x10, 0x60, 0x31, 0x50, 0x31, 0x50, 0x30, 0x22, 0x10, 0x01,
        0x00, 0x10, 0x37, 0x23, 0x10, 0x00,
        0x00, 0x10, 0x21, 0x31, 0x60, 0x31, 0x24, 0x10, 0x00,
        0x01, 0x10, 0x29, 0x10, 0x01,
        0x02, 0x19, 0x02,
        0x0f,
        0x0f,
    };
    PACK_SPRITE(slime);
    static constexpr uint8_t blobRuns[] = {
        0x0b,
        0x05, 0x60, 0x04,
        0x04, 0x60, 0x40, 0x10, 0x03,
        0x04, 0x60, 0x40, 0x10, 0x03,
        0x02, 0x11, 0x30, 0x40, 0x11, 0x02,
        0x01, 0x10, 0x60, 0x34, 0x10, 0x01,
        0x00, 0x10, 0x60, 0x30, 0x50, 0x31, 0x50, 0x20, 0x10, 0x01,
        0x00, 0x10, 0x33, 0x22, 0x10, 0x01,
        0x01, 0x10, 0x24, 0x10, 0x02,
        0x02, 0x14, 0x03,
        0x0b,
        0x0b,
    };
    PACK_SPRITE(blob);
    const bool small = enemy.kind == EnemyKind::Blob;
    const uint8_t size = small ? 12 : 16;
    const int hop = enemy.emerging ? (16 - abs(2 * enemy.emerging - 16)) / 2 : 0;
    static const Colour colours[] = {Void, Ink, Slate, Turquoise, Lilac, Gold, White};
    drawSpriteRuns(small ? blob : slime, colours, x - size / 2, y - size / 2 - hop, size, size, enemy.flash);
}

static void drawWarden(const Enemy &enemy, const RoomTemplate &room, int x, int y) {
    const bool hierophant = enemy.kind == EnemyKind::Hierophant;
    const bool sweeping = hierophant && enemy.guardianShots != 1;
    if (enemy.windup) {
        if (sweeping || (!enemy.velocityX && !enemy.velocityY)) {
            const int radius = sweeping ? 15 + (30 - enemy.windup) / 3 : 19;
            for (int offset = -radius; offset <= radius; offset += 4) {
                gfx_fillRect(x + offset, y - radius, 2, 1, Gold);
                gfx_fillRect(x + offset, y + radius, 2, 1, Gold);
                gfx_fillRect(x - radius, y + offset, 1, 2, Gold);
                gfx_fillRect(x + radius, y + offset, 1, 2, Gold);
            }
        } else {
            for (int step = 7; step <= 25; step += 2) {
                const int dx = step * enemy.velocityX / 12;
                const int dy = step * enemy.velocityY / 12;
                const int aimX = enemy.x + dx;
                const int aimY = enemy.y + dy;
                if (hierophant ? (aimX < room.bounds.left || aimX > room.bounds.right
                                  || aimY < room.bounds.top || aimY > room.bounds.bottom)
                               : !spellPointOpen(room, aimX, aimY))
                    break;
                gfx_fillRect(x + dx, y + dy, 2, 2, Gold);
            }
        }
    }
    if (enemy.emerging && (enemy.emerging / 4) % 2 == 0)
        return;
    static const Colour colours[] = {
        Void, Ink, StoneDark, Stone, StoneEdge, Oak, Amethyst, Lilac, Turquoise, White, Gold, Ember
    };
    const uint8_t *run = hierophant ? HierophantSprite : BulwarkSprite;
    drawSpriteRuns(run, colours, x - 16, y - 18, 32, 34, enemy.flash);
}

static void drawGuardian(const Enemy &enemy, int x, int y) {
    static constexpr uint8_t spriteRuns[] = {
        0x0c, 0x10, 0x0d,
        0x0b, 0x10, 0x50, 0x10, 0x0c,
        0x0a, 0x10, 0x50, 0x90, 0x50, 0x10, 0x0b,
        0x0a, 0x10, 0x90, 0x60, 0x51, 0x11, 0x09,
        0x09, 0x10, 0x50, 0x90, 0x61, 0x51, 0x11, 0x08,
        0x08, 0x11, 0x90, 0x62, 0x52, 0x11, 0x07,
        0x08, 0x10, 0x65, 0x52, 0x10, 0x07,
        0x07, 0x11, 0x65, 0x52, 0x10, 0x07,
        0x07, 0x11, 0x64, 0x53, 0x10, 0x07,
        0x05, 0x13, 0x64, 0x52, 0x13, 0x05,
        0x02, 0x13, 0x32, 0x53, 0x60, 0x52, 0x30, 0x10, 0x80, 0x12, 0x03,
        0x02, 0x10, 0x35, 0x50, 0x16, 0x30, 0x10, 0x30, 0x80, 0x12, 0x02,
        0x01, 0x11, 0x33, 0x1a, 0x80, 0x31, 0x81, 0x10, 0x02,
        0x01, 0x10, 0x35, 0x10, 0x72, 0x12, 0x71, 0x11, 0x33, 0x80, 0x10, 0x01,
        0x00, 0x11, 0x35, 0x13, 0x70, 0x10, 0x70, 0x12, 0x34, 0x80, 0x11, 0x00,
        0x00, 0x10, 0x34, 0x80, 0x31, 0x18, 0x34, 0x81, 0x10, 0x00,
        0x11, 0x33, 0x81, 0x31, 0x17, 0x80, 0x35, 0x80, 0x11,
        0x11, 0x32, 0x83, 0x33, 0x10, 0x60, 0x10, 0x82, 0x35, 0x81, 0x10,
        0x10, 0x89, 0x30, 0x10, 0x60, 0x90, 0x60, 0x10, 0x82, 0x32, 0x83, 0x10,
        0x00, 0x89, 0x10, 0x60, 0x90, 0x62, 0x10, 0x82, 0x30, 0x84, 0x10,
        0x00, 0x10, 0x89, 0x10, 0x62, 0x10, 0x88, 0x10, 0x00,
        0x00, 0x10, 0x86, 0x10, 0x82, 0x10, 0x60, 0x10, 0x89, 0x10, 0x00,
        0x02, 0x85, 0x10, 0x83, 0x10, 0x83, 0x10, 0x85, 0x10, 0x00,
        0x03, 0x11, 0x8f, 0x14, 0x00,
        0x03, 0x11, 0x85, 0x13, 0x85, 0x10, 0x04,
        0x03, 0x10, 0x85, 0x13, 0x85, 0x11, 0x04,
        0x03, 0x10, 0x85, 0x11, 0x00, 0x10, 0x85, 0x10, 0x05,
        0x03, 0x17, 0x01, 0x17, 0x05,
    };
    PACK_SPRITE(sprite);
    const bool aiming = enemy.windup != 0;
    const bool ranged = enemy.guardianShots != 0;
    if (aiming) {
        drawWindupDots(x - 1, y - 1, enemy.velocityX, enemy.velocityY,
                       6, ranged ? 3 : 6, 3, 2, ranged ? Lilac : Gold);
    }
    const Colour colours[] = {Void, Ink, StoneDark, StoneEdge, Slate, Amethyst,
                              enemy.recovery ? Turquoise : Lilac, aiming ? Gold : Turquoise, Stone, White};
    drawSpriteRuns(sprite, colours, x - 14, y - 14, 28, 28, enemy.flash);
}

static void drawCisternEnemy(const Enemy &enemy, int x, int y) {
    static constexpr uint8_t crawlerRuns[] = {
        0x0b,
        0x0b,
        0x05, 0x71, 0x03,
        0x02, 0x10, 0x00, 0x13, 0x02,
        0x01, 0x12, 0x30, 0x61, 0x11, 0x01,
        0x00, 0x10, 0x31, 0x60, 0x30, 0x60, 0x31, 0x11, 0x00,
        0x00, 0x10, 0x31, 0x70, 0x32, 0x70, 0x30, 0x10, 0x00,
        0x01, 0x10, 0x30, 0x60, 0x31, 0x60, 0x30, 0x10, 0x01,
        0x00, 0x11, 0x60, 0x13, 0x30, 0x11, 0x00,
        0x03, 0x10, 0x01, 0x10, 0x03,
        0x0b,
        0x0b,
    };
    PACK_SPRITE(crawler);
    static constexpr uint8_t spitterRuns[] = {
        0x0b,
        0x04, 0x11, 0x04,
        0x03, 0x10, 0x51, 0x10, 0x03,
        0x02, 0x10, 0x50, 0x41, 0x50, 0x10, 0x02,
        0x01, 0x10, 0x25, 0x10, 0x01,
        0x00, 0x10, 0x32, 0x60, 0x31, 0x60, 0x30, 0x10, 0x00,
        0x00, 0x10, 0x32, 0x10, 0x81, 0x10, 0x30, 0x10, 0x00,
        0x01, 0x10, 0x31, 0x10, 0x91, 0x30, 0x10, 0x01,
        0x02, 0x10, 0x33, 0x10, 0x02,
        0x01, 0x12, 0x01, 0x12, 0x01,
        0x0b,
        0x0b,
    };
    PACK_SPRITE(spitter);
    static constexpr uint8_t larvaRuns[] = {
        0x0b,
        0x0b,
        0x04, 0x80, 0x10, 0x04,
        0x03, 0x80, 0x51, 0x10, 0x03,
        0x03, 0x10, 0x50, 0x40, 0x10, 0x03,
        0x02, 0x10, 0x62, 0x30, 0x10, 0x02,
        0x01, 0x10, 0x60, 0x80, 0x30, 0x60, 0x80, 0x30, 0x10, 0x01,
        0x01, 0x10, 0x35, 0x10, 0x01,
        0x02, 0x10, 0x32, 0x10, 0x03,
        0x03, 0x12, 0x04,
        0x0b,
        0x0b,
    };
    PACK_SPRITE(larva);
    static constexpr uint8_t geodeRuns[] = {
        0x07, 0x10, 0x0e,
        0x07, 0x50, 0x10, 0x02, 0x10, 0x09,
        0x06, 0x10, 0x50, 0x40, 0x10, 0x00, 0x10, 0x50, 0x10, 0x08,
        0x06, 0x52, 0x40, 0x11, 0x50, 0x40, 0x10, 0x07,
        0x05, 0x10, 0x52, 0x41, 0x52, 0x40, 0x10, 0x02, 0x10, 0x02,
        0x03, 0x11, 0x40, 0x52, 0x41, 0x52, 0x41, 0x14, 0x01,
        0x02, 0x12, 0x52, 0x16, 0x41, 0x22, 0x10, 0x01,
        0x01, 0x12, 0x20, 0x40, 0x10, 0x50, 0x46, 0x50, 0x10, 0x23, 0x10, 0x00,
        0x00, 0x11, 0x21, 0x11, 0x52, 0x40, 0x80, 0x43, 0x51, 0x11, 0x21, 0x11,
        0x01, 0x10, 0x20, 0x11, 0x53, 0x40, 0x80, 0x60, 0x41, 0x54, 0x10, 0x21, 0x10,
        0x01, 0x10, 0x20, 0x10, 0x54, 0x81, 0x70, 0x61, 0x54, 0x10, 0x20, 0x10, 0x00,
        0x01, 0x12, 0x54, 0x81, 0x70, 0x61, 0x54, 0x12, 0x00,
        0x00, 0x13, 0x53, 0x72, 0x62, 0x53, 0x40, 0x12, 0x00,
        0x00, 0x11, 0x20, 0x10, 0x53, 0x72, 0x63, 0x52, 0x40, 0x12, 0x00,
        0x00, 0x11, 0x20, 0x10, 0x42, 0x50, 0x61, 0x70, 0x63, 0x52, 0x10, 0x30, 0x20, 0x10, 0x00,
        0x00, 0x10, 0x21, 0x11, 0x42, 0x65, 0x40, 0x50, 0x40, 0x10, 0x32, 0x20, 0x10,
        0x11, 0x21, 0x60, 0x11, 0x43, 0x62, 0x42, 0x10, 0x34, 0x20,
        0x10, 0x22, 0x63, 0x40, 0x12, 0x60, 0x13, 0x34, 0x20, 0x00,
        0x00, 0x10, 0x21, 0x63, 0x17, 0x21, 0x33, 0x01,
        0x01, 0x10, 0x20, 0x62, 0x2a, 0x32, 0x10, 0x01,
        0x02, 0x11, 0x2d, 0x11, 0x02,
        0x04, 0x10, 0x2b, 0x10, 0x04,
        0x06, 0x19, 0x06,
    };
    PACK_SPRITE(geode);
    static constexpr uint8_t rayRuns[] = {
        0x0f, 0x05,
        0x05, 0x14, 0x0a,
        0x05, 0x10, 0x63, 0x10, 0x09,
        0x05, 0x10, 0x20, 0x63, 0x10, 0x02, 0x10, 0x04,
        0x06, 0x10, 0x24, 0x10, 0x40, 0x10, 0x80, 0x10, 0x03,
        0x06, 0x10, 0x24, 0x40, 0x52, 0x40, 0x10, 0x02,
        0x06, 0x11, 0x22, 0x45, 0x20, 0x11, 0x00,
        0x05, 0x12, 0x20, 0x81, 0x20, 0x42, 0x20, 0x71, 0x80, 0x10, 0x00,
        0x01, 0x10, 0x02, 0x11, 0x81, 0x29, 0x80, 0x10,
        0x00, 0x11, 0x80, 0x11, 0x83, 0x24, 0x82, 0x11, 0x01,
        0x00, 0x10, 0x61, 0x84, 0x22, 0x80, 0x60, 0x14, 0x02,
        0x10, 0x60, 0x82, 0x13, 0x21, 0x80, 0x60, 0x12, 0x05,
        0x00, 0x10, 0x80, 0x11, 0x01, 0x10, 0x80, 0x20, 0x61, 0x80, 0x11, 0x06,
        0x00, 0x10, 0x04, 0x10, 0x80, 0x60, 0x81, 0x11, 0x07,
        0x06, 0x11, 0x80, 0x11, 0x09,
        0x09, 0x10, 0x0a,
    };
    PACK_SPRITE(ray);
    static constexpr uint8_t barnacleRuns[] = {
        0x0b, 0x10, 0x08,
        0x07, 0x13, 0x50, 0x10, 0x07,
        0x07, 0x53, 0x10, 0x50, 0x11, 0x05,
        0x04, 0x10, 0x00, 0x10, 0x51, 0x10, 0x71, 0x60, 0x10, 0x50, 0x05,
        0x03, 0x10, 0x20, 0x11, 0x51, 0x60, 0x12, 0x41, 0x10, 0x01, 0x10, 0x01,
        0x02, 0x10, 0x20, 0x60, 0x21, 0x50, 0x14, 0x41, 0x11, 0x20, 0x11, 0x00,
        0x02, 0x10, 0x60, 0x20, 0x60, 0x20, 0x50, 0x41, 0x10, 0x42, 0x50, 0x80, 0x20, 0x10, 0x21, 0x10,
        0x02, 0x24, 0x50, 0x45, 0x50, 0x10, 0x62, 0x11,
        0x01, 0x10, 0x24, 0x80, 0x44, 0x50, 0x80, 0x20, 0x12, 0x20, 0x10,
        0x01, 0x10, 0x23, 0x81, 0x52, 0x40, 0x50, 0x81, 0x24, 0x10,
        0x01, 0x10, 0x23, 0x84, 0x50, 0x82, 0x23, 0x80, 0x10,
        0x00, 0x10, 0x82, 0x90, 0x84, 0x90, 0x85, 0x20, 0x81, 0x10,
        0x00, 0x10, 0x80, 0x94, 0x41, 0x92, 0x83, 0x90, 0x82, 0x10,
        0x10, 0x81, 0x93, 0x40, 0x91, 0x40, 0x99, 0x10,
        0x00, 0x10, 0x9f, 0x91, 0x10, 0x00,
        0x01, 0x1f, 0x12, 0x00,
    };
    PACK_SPRITE(barnacle);
    const bool boss = enemy.kind == EnemyKind::Brood;
    const bool husk = enemy.kind == EnemyKind::Husk;
    const bool skater = enemy.kind == EnemyKind::Skater;
    const uint8_t *run = husk ? barnacle : skater ? ray : boss ? geode : enemy.kind == EnemyKind::Crawler ? crawler
        : enemy.kind == EnemyKind::BrineSpitter ? spitter : larva;
    if (enemy.windup) {
        const int aimX = enemy.velocityX / 2;
        const int aimY = enemy.velocityY / 2;
        for (uint8_t step = 1; step <= (skater ? 7 : 4); ++step)
            gfx_fillRect(x + aimX * step / 3, y + aimY * step / 3, 2, 2, Gold);
    }
    const uint8_t width = skater || husk ? 22 : boss ? 24 : 12;
    const uint8_t height = skater || husk ? 16 : boss ? 23 : 12;
    if (skater && (enemy.swoop || enemy.recovery > 8))
        gfx_fillRect(x - enemy.facing * 10 - 2, y + 3, 5, 1, Turquoise);
    const int lift = enemy.emerging / 4;
    const Colour colours[] = {Void, Ink, StoneEdge, Slate, Amethyst, Lilac,
                              enemy.windup ? Gold : Turquoise, Turquoise, White,
                              skater || husk ? Stone : Gold, StoneDark};
    drawSpriteRuns(run, colours, x - width / 2, y - height / 2 - lift, width, height, enemy.flash,
                   skater && enemy.facing < 0);
}

static void drawRimeHalo(int x, int y) {
    if (!passives.rimePulse)
        return;
    const int radius = 8 + (RimeHaloRadius - 8) * (RimeHaloPulseFrames - passives.rimePulse)
                                 / (RimeHaloPulseFrames - 1);
    static const int8_t ring[][2] = {
        {5, 0}, {4, 3}, {3, 4}, {0, 5}, {-3, 4}, {-4, 3}, {-5, 0}, {-4, -3}, {-3, -4},
        {0, -5}, {3, -4}, {4, -3},
    };
    for (const auto &point : ring)
        gfx_fillRect(x + radius * point[0] / 5, y + radius * point[1] / 5, 2, 2, Turquoise);
}

static void drawSporePulse(int viewX, int viewY) {
    const ReactionBurst &pulse = passives.sporePulse;
    if (!pulse.remaining)
        return;
    const int radius = 7 + (pulse.radius - 7) * (ReactionBurstFrames - pulse.remaining)
                                / (ReactionBurstFrames - 1);
    static const int8_t clusters[][2] = {
        {5, 0}, {4, 3}, {2, 5}, {-1, 5}, {-4, 3}, {-5, 0},
        {-4, -3}, {-1, -5}, {2, -5}, {4, -3},
    };
    for (const auto &point : clusters) {
        const int x = pulse.x - viewX + radius * point[0] / 5;
        const int y = pulse.y - viewY + radius * point[1] / 5;
        gfx_fillRect(x, y, 3, 2, Amethyst);
        gfx_fillRect(x + 1, y - 1, 1, 2, Lilac);
    }
}

static void drawReactionJump(const ReactionJump &jump, int viewX, int viewY) {
    if (!jump.remaining)
        return;
    const int dx = jump.targetX - jump.x;
    const int dy = jump.targetY - jump.y;
    for (uint8_t i = 0; i <= 12; ++i) {
        const int wobble = i && i < 12 ? (i % 3) - 1 : 0;
        const Colour colour = jump.kind == JumpKind::Ice ? Turquoise
            : jump.kind == JumpKind::Grit ? Slate
            : jump.kind == JumpKind::Vine ? GoblinGreen
            : jump.kind == JumpKind::Venom ? Lilac
            : jump.kind == JumpKind::Flame ? (i % 2 ? Ember : Gold) : (i % 2 ? Gold : White);
        gfx_fillRect(jump.x - viewX + dx * i / 12 + wobble,
                     jump.y - viewY + dy * i / 12 - wobble, 2, 2, colour);
    }
}

static void drawBriarPatch(const BriarPatch &patch, const RoomTemplate &room,
                           int viewX, int viewY) {
    if (!patch.remaining)
        return;
    const int x = patch.x - viewX;
    const int y = patch.y - viewY;
    const int radius = patch.radius;
    static const int8_t tufts[][2] = {
        {-4, 0}, {-3, -2}, {-2, 2}, {0, -3}, {0, 0}, {0, 3}, {2, -2}, {3, 2}, {4, 0},
    };
    for (const auto &tuft : tufts) {
        const int a = x + tuft[0] * radius / 4;
        const int b = y + tuft[1] * radius / 4;
        if (!spellPointOpen(room, a + viewX, b + viewY))
            continue;
        static constexpr PaintRect sprout[] = {
            {-2, 1, 5, 2, StoneDark}, {-1, -1, 3, 3, GoblinGreen}, {0, -2, 1, 1, Turquoise},
        };
        drawPaint(a, b, sprout, 3);
    }
}


[[gnu::noinline]] static void drawPaint(int x, int y, const PaintRect *rects, uint8_t count) {
    for (uint8_t i = 0; i < count; ++i) {
        const PaintRect &r = rects[i];
        gfx_fillRect(x + r.dx, y + r.dy, r.width, r.height, r.colour);
    }
}

static void drawSpells(const SpellCast &cast, const RoomTemplate &room, int viewX, int viewY) {
    const Reactions &reactions = cast.reactions;
    for (const SporeTrail &trail : reactions.sporeTrails) {
        if (!trail.remaining)
            continue;
        const int dx = trail.endX - trail.x;
        const int dy = trail.endY - trail.y;
        for (uint8_t i = 0; i <= 8; ++i) {
            const int x = trail.x - viewX + dx * i / 8;
            const int y = trail.y - viewY + dy * i / 8;
            gfx_fillRect(x - 1, y, 3, 2, Amethyst);
            if ((i + trail.remaining / 4) % 3 == 0)
                gfx_fillRect(x, y - 1, 1, 1, Lilac);
        }
    }
    for (uint8_t ray = 0; ray < 2; ++ray) {
        if (!(reactions.scatter.rays & (1u << ray)))
            continue;
        int x, y;
        scatterPosition(reactions.scatter, ray, reactions.scatter.depth, x, y);
        static constexpr PaintRect shard[] = {{-1, -1, 3, 3, Slate}, {0, -1, 1, 2, White}};
        drawPaint(x - viewX, y - viewY, shard, 2);
    }
    drawBriarPatch(reactions.briar, room, viewX, viewY);
    for (const HotTile &tile : reactions.hotTiles) {
        if (!tile.remaining)
            continue;
        const int x = tile.x - viewX;
        const int y = tile.y - viewY;
        gfx_fillRect(x - tile.radius / 2, y - 4, tile.radius + 1, 9, Oak);
        gfx_fillRect(x - 4, y - 3, 9, 7, Ember);
        const int spark = tile.remaining % 7 - 3;
        gfx_fillRect(x + spark, y - 1, 3, 2, Gold);
    }
    for (const SparkMine &mine : reactions.mines) {
        if (!mine.fuse)
            continue;
        const int x = mine.x - viewX;
        const int y = mine.y - viewY;
        const Colour colour = (mine.fuse / (mine.fuse < 10 ? 2 : 5)) % 2 ? White : Gold;
        static constexpr PaintRect shell[] = {
            {-3, -1, 7, 3, Ink}, {-1, -3, 3, 7, Ink}, {0, -3, 1, 1, Ember},
        };
        drawPaint(x, y, shell, 3);
        gfx_fillRect(x - 1, y - 1, 3, 3, colour);
    }
    const ReactionBurst &burst = reactions.burst;
    if (burst.remaining) {
        const int x = burst.x - viewX;
        const int y = burst.y - viewY;
        const int radius = 2 + burst.radius * (ReactionBurstFrames - burst.remaining)
                                     / (ReactionBurstFrames - 1);
        static const int8_t rays[][2] = {{4, 0}, {-4, 0}, {0, 4}, {0, -4},
                                         {3, 3}, {-3, 3}, {3, -3}, {-3, -3}};
        const Colour colour = burst.kind == BurstKind::Impact ? Turquoise
            : burst.kind == BurstKind::Steam ? White
            : burst.kind == BurstKind::Mine ? Gold
            : burst.kind == BurstKind::Stone ? Slate
            : burst.kind == BurstKind::Briar ? GoblinGreen
            : burst.kind == BurstKind::Venom ? Lilac : Ember;
        for (const auto &ray : rays)
            gfx_fillRect(x + radius * ray[0] / 4, y + radius * ray[1] / 4, 3, 2, colour);
        if (burst.remaining > 9)
            gfx_fillRect(x - 2, y - 2, 5, 5, colour);
    }
    drawReactionJump(reactions.jump, viewX, viewY);
    drawReactionJump(reactions.secondShard, viewX, viewY);
    const SpellSpec &spell = Spells[uint8_t(cast.starter)];
    for (const CastEffect &effect : cast.effects) {
        if (!effect.remaining)
            continue;
        if (isBolt(cast.starter)) {
            const int x = effect.x - viewX;
            const int y = effect.y - viewY;
            if (effect.needle) {
                const int tailX = x - 10 * effect.dx;
                const int tailY = y - 10 * effect.dy;
                gfx_fillRect(tailX < x ? tailX : x, tailY < y ? tailY : y,
                             effect.dx ? 11 : 1, effect.dy ? 11 : 1, Gold);
                static constexpr PaintRect needle[] = {{-2, -2, 5, 5, White}, {-1, -1, 3, 3, Gold}};
                drawPaint(x, y, needle, 2);
            } else if (cast.starter == Starter::Earth) {
                for (uint8_t segment = 1; segment <= 3; ++segment) {
                    const int tipX = x - segment * effect.dx * 2;
                    const int tipY = y - segment * effect.dy * 2;
                    gfx_fillRect(tipX - 1, tipY - 1, 3, 3, segment == 1 ? Slate : StoneEdge);
                }
                gfx_fillRect(x - 1, y - 1, 3, 3, White);
            } else if (cast.starter == Starter::Nature) {
                static constexpr PaintRect seed[] = {{-2, -1, 5, 3, GoblinGreen}, {-1, -2, 2, 2, Turquoise}};
                drawPaint(x, y, seed, 2);
            } else if (cast.starter == Starter::Poison) {
                static constexpr PaintRect orb[] = {
                    {-3, -2, 7, 5, Amethyst}, {-2, -3, 5, 7, Amethyst},
                    {-1, -2, 3, 3, Lilac}, {-1, -2, 1, 1, White}
                };
                drawPaint(x, y, orb, 4);
            } else {
                gfx_fillRect(x - effect.dx * 2 - 1, y - effect.dy * 2 - 1, 3, 3, SpellColours[uint8_t(cast.starter)]);
                gfx_fillRect(x - 1, y - 1, 3, 3, White);
            }
            if (effect.jet) {
                const int trailX = x - effect.dx * 7;
                const int trailY = y - effect.dy * 7;
                gfx_fillRect(trailX, trailY, effect.dx ? 4 : 1, effect.dy ? 4 : 1, Turquoise);
            }
            if (effect.ember) {
                const int tailX = x - effect.dx * 4;
                const int tailY = y - effect.dy * 4;
                gfx_fillRect(tailX - 1, tailY - 1, 3, 3, Ember);
                gfx_fillRect(x - 1, y - 1, 3, 3, Gold);
            }
            continue;
        }

        for (uint8_t ray = 0; ray < 3; ++ray) {
            if (!(effect.thornRays & (1u << ray)))
                continue;
            int x, y;
            thornPosition(effect, ray, effect.thornDepth, x, y);
            x -= viewX;
            y -= viewY;
            gfx_fillRect(x - effect.dx * 2 - 1, y - effect.dy * 2 - 1, 3, 3, GoblinGreen);
            gfx_fillRect(x, y, 1, 1, Gold);
        }
        const bool fire = cast.starter == Starter::Fire;
        const int age = spell.duration - effect.remaining;
        const int reach = fanReach(spell, effect);
        const uint8_t spread = fanSpread(cast.starter, effect);
        // Fan rays stay in world space and stop at walls and rock.
        for (int8_t ray = -3; ray <= 3; ++ray) {
            for (int dist = 1; dist <= reach; ++dist) {
                const int side = dist * ray / spread;
                const int x = effect.x + effect.dx * dist - effect.dy * side;
                const int y = effect.y + effect.dy * dist + effect.dx * side;
                if (!spellPointOpen(room, x, y))
                    break;
                if (dist < 5 || (dist + age + ray + 3) % (fire ? 5 : 7))
                    continue;
                const Colour colour = fire || effect.ember ? (ray == 0 ? Gold : Ember)
                    : (ray == 0 ? White : effect.twinDraft ? Turquoise : Lilac);
                gfx_fillRect(x - viewX, y - viewY, fire ? 3 : 2, fire ? 2 : 1, colour);
            }
        }
    }
}

static void drawMap() {
    for (uint8_t i = 0; i < dungeon.count; ++i) {
        if (!mage.discovered(i))
            continue;
        const Room &room = dungeon.rooms[i];
        const int x = 92 + 4 * (room.x + GridHalfWidth);
        const int y = 3 * (room.y + GridHalfHeight);
        const Colour colour = i == mage.room ? White
            : room.layout == Guardian ? Gold : Turquoise;
        gfx_fillRect(x, y, 4 * room.span() - 1, 3 * room.span() - 1, colour);
        for (uint8_t slot = 0; slot < room.doorCount(); ++slot) {
            if (!mage.discovered(room.doors[slot]))
                continue;
            const int cellX = x + 4 * (room.doorCellX(slot) - room.x);
            const int cellY = y + 3 * (room.doorCellY(slot) - room.y);
            switch (slot % DirectionCount) {
            case East:  gfx_fillRect(cellX + 3, cellY + 1, 1, 1, Slate); break;
            case South: gfx_fillRect(cellX + 1, cellY + 2, 1, 1, Slate); break;
            }
        }
    }
}

static void drawSpellSlot(int x, const char *button, const SpellCast &slot, bool equipped) {
    text35(x, 11, button, Slate);
    if (!equipped) {
        text35(x + 6, 11, "-", Slate);
        return;
    }
    const uint8_t index = uint8_t(slot.starter);
    const bool needle = slot.starter == Starter::Arc && passives.has(Passive::StaticPearl);
    const bool thornFan = slot.starter == Starter::Gale && passives.has(Passive::SeedHusk);
    const bool scatter = slot.starter == Starter::Earth && passives.has(Passive::Faultstone);
    const bool steamLance = slot.starter == Starter::Ice && passives.has(Passive::EmberGlass);
    const bool twin = slot.starter == Starter::Gale && passives.has(Passive::JetShard);
    const char *label = needle ? "ARC+" : twin ? (thornFan ? "TWIN+" : "TWIN")
        : thornFan ? "GALE+" : scatter ? "FLNT+"
        : steamLance ? "ICE+" : Spells[index].name;
    text35(x + 6, 11, label, SpellColours[index]);
    gfx_fillRect(x, 17, 21, 1, Stone);
    const uint8_t ready = 21 * (slot.cooldownLength - slot.cooldown) / slot.cooldownLength;
    if (ready)
        gfx_fillRect(x, 17, ready, 1, SpellColours[index]);
}

static bool rewardClaimedHere() {
    return claimedRewards & (uint32_t(1) << mage.room);
}

static bool chestRewardPending() {
    const Layout layout = dungeon.rooms[mage.room].layout;
    return !rewardClaimedHere() && (clearedEncounters & (uint32_t(1) << mage.room))
        && (layout == Cache || layout == Guardian);
}

static bool nearRewardChest() {
    return abs(mage.x - 60) <= 13 && abs(mage.y - 56) <= 13;
}

static int cameraOffset(int follow, int maxOffset) {
    if (follow <= 0 || maxOffset <= 0)
        return 0;
    return follow < maxOffset ? follow : maxOffset;
}

static void drawScenery(int viewX, int viewY) {
    static constexpr uint8_t potRuns[] = {
        0x01, 0x24, 0x01,
        0x01, 0x24, 0x01,
        0x10, 0x20, 0x30, 0x24, 0x10,
        0x10, 0x20, 0x30, 0x24, 0x10,
        0x10, 0x26, 0x10,
        0x18,
        0x01, 0x24, 0x01,
        0x11, 0x24, 0x11,
    };
    PACK_SPRITE(pot);
    static constexpr uint8_t crateRuns[] = {
        0x18,
        0x10, 0x46, 0x10,
        0x10, 0x20, 0x41, 0x23, 0x10,
        0x10, 0x21, 0x41, 0x22, 0x10,
        0x10, 0x22, 0x41, 0x21, 0x10,
        0x10, 0x23, 0x41, 0x20, 0x10,
        0x10, 0x24, 0x41, 0x10,
        0x18,
    };
    PACK_SPRITE(crate);
    static constexpr uint8_t brokenRuns[] = {
        0x08,
        0x08,
        0x08,
        0x08,
        0x08,
        0x05, 0x21, 0x00,
        0x00, 0x21, 0x05,
        0x18,
    };
    PACK_SPRITE(broken);
    static constexpr uint8_t chickenRuns[] = {
        0x08,
        0x00, 0x20, 0x32, 0x20, 0x02,
        0x00, 0x20, 0x32, 0x20, 0x02,
        0x00, 0x20, 0x32, 0x20, 0x02,
        0x00, 0x24, 0x00, 0x51,
        0x00, 0x23, 0x53,
        0x00, 0x21, 0x01, 0x53,
        0x16, 0x51,
    };
    PACK_SPRITE(chicken);
    static constexpr uint8_t tempoRuns[] = {
        0x08,
        0x02, 0x62, 0x02,
        0x02, 0x60, 0x50, 0x60, 0x02,
        0x00, 0x62, 0x50, 0x62, 0x00,
        0x00, 0x62, 0x50, 0x62, 0x00,
        0x00, 0x66, 0x00,
        0x00, 0x21, 0x62, 0x02,
        0x12, 0x62, 0x12,
    };
    PACK_SPRITE(tempo);
    static const Colour colours[] = {Void, Ink, Oak, Ember, Gold, White, Turquoise};
    static const uint8_t *const drops[] = {broken, chicken, tempo};
    for (uint8_t i = 0; i < scenery.count; ++i) {
        const Prop &prop = scenery.props[i];
        const uint8_t *sprite = scenery.intact(i) ? (prop.kind == PropKind::Crate ? crate : pot)
            : drops[uint8_t(scenery.dropAt(i))];
        drawSpriteRuns(sprite, colours, prop.x - viewX - 4, prop.y - viewY - 4, 9, 8, false);
    }
}

static void collectSceneryDrop() {
    if (pickupFrames)
        --pickupFrames;
    for (uint8_t i = 0; i < scenery.count; ++i) {
        const Prop &prop = scenery.props[i];
        if (abs(prop.x - mage.x) > 7 || abs(prop.y - mage.y) > 7)
            continue;
        const DropKind drop = scenery.dropAt(i);
        if (drop == DropKind::ChickenLeg && hearts && hearts < 3) {
            ++hearts;
        } else {
            if (drop != DropKind::TempoChip || !hearts || !cast.addTempo())
                continue;
            if (secondaryEquipped)
                secondary.addTempo();
        }
        scenery.collect(i);
        queueSfx(Sfx::Crystal);
        pickupNotice = drop;
        pickupFrames = 65;
    }
}

static void drawObstacle(const Rect &rock, int viewX, int viewY, bool carved, bool mirror) {
    // Indexed faces shade from the upper left. Keep the bulk inside the collision rectangle.
    static constexpr uint8_t boulderRuns[] = {
        0x01, 0x10, 0x30, 0x40, 0x30, 0x10, 0x02,
        0x00, 0x10, 0x30, 0x42, 0x30, 0x10, 0x01,
        0x10, 0x30, 0x41, 0x32, 0x20, 0x10, 0x00,
        0x10, 0x41, 0x32, 0x22, 0x10,
        0x10, 0x30, 0x40, 0x31, 0x23, 0x10,
        0x10, 0x32, 0x23, 0x11,
        0x10, 0x20, 0x31, 0x22, 0x12,
        0x10, 0x24, 0x13,
        0x00, 0x10, 0x22, 0x13, 0x00,
        0x01, 0x15, 0x01,
    };
    PACK_SPRITE(boulder);
    static constexpr uint8_t pillarRuns[] = {
        0x00, 0x10, 0x35, 0x10, 0x00,
        0x10, 0x44, 0x31, 0x20, 0x10,
        0x10, 0x40, 0x33, 0x21, 0x11,
        0x00, 0x10, 0x24, 0x11, 0x00,
        0x01, 0x10, 0x40, 0x30, 0x20, 0x11, 0x01,
        0x01, 0x10, 0x40, 0x30, 0x20, 0x11, 0x01,
        0x01, 0x10, 0x40, 0x30, 0x20, 0x11, 0x01,
        0x00, 0x10, 0x32, 0x21, 0x11, 0x00,
        0x10, 0x41, 0x32, 0x21, 0x11,
        0x00, 0x17, 0x00,
    };
    PACK_SPRITE(pillar);
    static const Colour shades[] = {Void, Ink, Stone, StoneEdge, Slate};
    SpriteReader reader{carved ? pillar : boulder};
    const int width = rock.right - rock.left + 1;
    const int height = rock.bottom - rock.top + 1;
    const int x = rock.left - viewX;
    const int y = rock.top - viewY;
    if (x >= 128 || y >= 128 || x + width <= 0 || y + height <= 20)
        return;
    for (uint8_t row = 0; row < 10; ++row) {
        const int top = y + row * height / 10;
        const int rowHeight = y + (row + 1) * height / 10 - top;
        for (uint8_t col = 0; col < 10;) {
            const uint8_t packed = reader.next();
            const uint8_t length = (packed & 15) + 1;
            const uint8_t shade = packed >> 4;
            if (shade) {
                const uint8_t start = mirror ? 10 - col - length : col;
                const int left = x + start * width / 10;
                const int runWidth = x + (start + length) * width / 10 - left;
                if (runWidth && rowHeight)
                    gfx_fillRect(left, top, runWidth, rowHeight, shades[shade]);
            }
            col += length;
        }
    }
}

static void drawRewardChest() {
    const bool ready = chestRewardPending();
    // A stepped lid and tall front panel read clearly at room scale.
    constexpr uint8_t Lid = 16;
    constexpr uint8_t Latch = 17;
    struct ChestRect { uint8_t x, y, width, height, shade; };
    static const ChestRect parts[] = {
        {48, 47, 25, 19, StoneDark}, {49, 48, 23, 17, Amethyst},
        {50, 49, 21, 15, FloorDark},
        {53, 47, 15, 2, Ink},       {51, 49, 19, 14, Ink},
        {53, 49, 15, 5, Lid},       {52, 51, 17, 3, Lid},
        {54, 48, 13, 1, Gold},      {53, 55, 15, 7, Oak},
        {53, 54, 15, 1, Gold},      {54, 52, 1, 10, Gold},
        {66, 52, 1, 10, Gold},      {59, 54, 3, 4, Latch},
        {60, 56, 1, 1, Ink},
    };
    const Colour lidColour = rewardClaimedHere() ? Ink : Oak;
    for (const ChestRect &part : parts) {
        const uint8_t colour = part.shade == Lid ? lidColour
            : part.shade == Latch ? (ready ? White : Gold) : part.shade;
        gfx_fillRect(part.x, part.y, part.width, part.height, colour);
    }
    if (ready) {
        const int lift = (combatFrame / 16) % 2;
        gfx_fillRect(58, 43 - lift, 5, 2, Lilac);
        gfx_fillRect(60, 41 - lift, 1, 6, White);
    }
}

static void drawCacheMarker(uint8_t side, int center, const Rect &r) {
    int x = center;
    int y = center;
    switch (side) {
    case North: y = r.top + 5; break;
    case East: x = r.right - 5; break;
    case South: y = r.bottom - 5; break;
    case West: x = r.left + 5; break;
    }
    static constexpr PaintRect marker[] = {
        {-3, -2, 7, 5, Ink}, {-2, -2, 5, 3, Oak}, {-2, 0, 5, 1, Gold}, {0, -1, 1, 2, White},
    };
    drawPaint(x, y, marker, 4);
}

static void drawCisternFloor(const Rect &bounds, const Rect &r, int viewX, int viewY,
                             Layout layout) {
    const int width = r.right - r.left + 1;
    for (int y = bounds.top + 8; y < bounds.bottom; y += 10) {
        if (y - viewY < 20 || y - viewY >= 128)
            continue;
        gfx_fillRect(r.left, y - viewY, width, 1, StoneDark);
        const int offset = ((y - bounds.top) / 10) % 2 ? 7 : 0;
        for (int x = bounds.left + 5 + offset; x < bounds.right - 1; x += 15)
            gfx_fillRect(x - viewX, y - viewY - 4, 1, 4, StoneDark);
    }
    for (int y = bounds.top + 2; y < bounds.bottom; y += 13) {
        const int ripple = (combatFrame / 20 + y / 13) % 4;
        gfx_fillRect(r.left - 6, y - viewY + ripple, 3, 1, FloorLight);
        gfx_fillRect(r.right + 4, y - viewY + 3 - ripple, 3, 1, FloorLight);
    }
    for (int x = bounds.left + 4; x < bounds.right - 3; x += 15) {
        gfx_fillRect(x - viewX, r.top - 2, 7, 1, StoneEdge);
        gfx_fillRect(x - viewX, r.bottom + 2, 7, 1, StoneEdge);
    }
    if (layout == Cache || layout == GrandCavern || layout == Guardian) {
        const int edges[] = {int16_t(r.left + 4), int16_t(r.right - 10)};
        static constexpr PaintRect cap[] = {{0, 0, 7, 4, Stone}, {1, 1, 5, 2, StoneDark}};
        for (int edge : edges) {
            drawPaint(edge, r.top + 5, cap, 2);
            drawPaint(edge, r.bottom - 8, cap, 2);
        }
    }
}

static void drawKeepFloor(const Rect &bounds, const Rect &r, int viewX, int viewY) {
    const int width = r.right - r.left + 1;
    const int height = r.bottom - r.top + 1;
    const int aisle = (r.left + r.right) / 2;
    gfx_fillRect(aisle - 9, r.top + 1, 19, height - 2, StoneDark);
    gfx_fillRect(aisle - 8, r.top + 1, 1, height - 2, Amethyst);
    gfx_fillRect(aisle + 8, r.top + 1, 1, height - 2, Amethyst);

    for (int y = bounds.top + 6; y < bounds.bottom; y += 9) {
        const int row = y - viewY;
        if (row < 0 || row > 127)
            continue;
        gfx_fillRect(r.left, row, width, 1, StoneDark);
        for (int x = bounds.left + 9; x < bounds.right; x += 13) {
            const int column = x - viewX;
            if (column < aisle - 9 || column > aisle + 9)
                gfx_fillRect(column, row - 5, 1, 5, StoneDark);
        }
    }

    // Paired wall sconces flank the central aisle.
    const int sconces[] = {int16_t(r.left + 13), int16_t(r.right - 13)};
    static constexpr PaintRect sconce[] = {
        {-2, -3, 5, 9, Ink}, {-1, -1, 3, 4, Ember}, {0, 0, 1, 3, Gold}, {-2, 3, 5, 1, Oak}
    };
    for (int x : sconces)
        drawPaint(x, r.top, sconce, sizeof sconce / sizeof *sconce);

    for (int y = bounds.top + 20; y < bounds.bottom - 8; y += 26) {
        const int row = y - viewY;
        gfx_fillRect(r.left - 3, row, 2, 8, Amethyst);
        gfx_fillRect(r.right + 1, row, 2, 8, Amethyst);
        gfx_fillRect(r.left - 2, row + 2, 1, 4, Lilac);
        gfx_fillRect(r.right + 1, row + 2, 1, 4, Lilac);
    }
}

static void drawCave() {
    static constexpr PaintRect frozen[] = {{-7, -7, 2, 12, Turquoise}, {6, -7, 2, 12, Turquoise}, {-7, 5, 15, 2, White}};
    static constexpr PaintRect rimeChill[] = {{-6, -7, 4, 1, Turquoise}, {-5, -8, 1, 3, White}};
    static constexpr PaintRect fractured[] = {{-3, -5, 1, 3, White}, {-2, -3, 2, 1, White}, {-1, -2, 1, 3, White}};
    static constexpr PaintRect snare[] = {{-5, 5, 11, 1, GoblinGreen}, {-4, 3, 2, 2, GoblinGreen}, {3, 3, 2, 2, GoblinGreen}};
    static constexpr PaintRect displaced[] = {{-5, 6, 3, 1, Slate}, {2, 6, 3, 1, Slate}};
    static constexpr PaintRect burn[] = {{-6, 3, 2, 3, Ember}, {4, 3, 2, 2, Gold}};

    const bool cistern = dungeon.floor == Floor::Cistern;
    const bool keep = dungeon.floor == Floor::Keep;
    const Room &room = dungeon.rooms[mage.room];
    const RoomTemplate &shape = Templates[room.layout];
    const Rect &bounds = shape.bounds;
    const int viewX = cameraOffset(mage.x - CenterX, bounds.right + 5 - 127);
    const int viewY = cameraOffset(mage.y - CenterY, bounds.bottom + 5 - 127);
    const Rect r{int16_t(bounds.left - viewX), int16_t(bounds.top - viewY),
                 int16_t(bounds.right - viewX), int16_t(bounds.bottom - viewY)};
    const int width = r.right - r.left + 1;
    const int height = r.bottom - r.top + 1;
    gfx_clear(Void);
    // Draw the shared room shell before adding the floor's surface details.
    const int outerX = cistern ? 7 : keep ? 5 : 4;
    const int outerY = cistern ? 6 : outerX;
    const int inner = cistern ? 3 : keep ? 4 : 2;
    gfx_fillRect(r.left - outerX, r.top - outerY, width + 2 * outerX, height + 2 * outerY, StoneDark);
    gfx_fillRect(r.left - inner, r.top - inner, width + 2 * inner, height + 2 * inner, Stone);
    gfx_fillRect(r.left, r.top, width, height, FloorDark);
    if (keep) {
        drawKeepFloor(bounds, r, viewX, viewY);
    } else if (cistern) {
        drawCisternFloor(bounds, r, viewX, viewY, room.layout);
    } else {
        for (int y = bounds.top + 5; y < bounds.bottom - 2 && y - viewY < 128; y += 9) {
            if (y - viewY < 20)
                continue;
            for (int x = bounds.left + 3 + (y & 7); x < bounds.right - 3 && x - viewX < 128; x += 13) {
                if (x - viewX >= -2)
                    gfx_fillRect(x - viewX, y - viewY, 2 + ((x + y) & 1), 1, FloorLight);
            }
        }
    }
    for (uint8_t i = 0; i < shape.rockCount; ++i)
        drawObstacle(shape.rocks[i], viewX, viewY, keep || cistern || room.layout == Pillars, i % 2 != 0);

    for (uint8_t slot = 0; slot < room.doorCount(); ++slot) {
        const int8_t target = room.doors[slot];
        if (target == NoRoom)
            continue;
        const bool leadsToCache = target >= 0 && dungeon.rooms[target].layout == Cache;
        const Colour colour = doorsLocked() ? Ember : target == FloorExit ? Turquoise
            : leadsToCache ? Lilac : dungeon.rooms[target].layout == Guardian ? Gold : StoneEdge;
        const int center = room.doorCenter(slot);
        const int doorX = center - viewX;
        const int doorY = center - viewY;
        if (keep && slot % DirectionCount == North) {
            gfx_fillRect(doorX - 10, r.top - 5, 2, 11, StoneEdge);
            gfx_fillRect(doorX + 9, r.top - 5, 2, 11, StoneEdge);
            gfx_fillRect(doorX - 6, r.top - 7, 13, 2, StoneEdge);
            gfx_fillRect(doorX - 8, r.top - 6, 2, 2, StoneEdge);
            gfx_fillRect(doorX + 7, r.top - 6, 2, 2, StoneEdge);
        }
        const uint8_t side = slot % DirectionCount;
        const bool horizontal = side == North || side == South;
        const int x = horizontal ? doorX - DoorHalfWidth : side == West ? r.left - 5 : r.right;
        const int y = horizontal ? (side == North ? r.top - 5 : r.bottom) : doorY - DoorHalfWidth;
        gfx_fillRect(x, y, horizontal ? 17 : 6, horizontal ? 6 : 17, colour);
        if (leadsToCache)
            drawCacheMarker(side, horizontal ? doorX : doorY, r);
    }
    if (room.layout == Cache || (room.layout == Guardian && !doorsLocked()))
        drawRewardChest();
    drawScenery(viewX, viewY);
    drawBriarPatch(passives.huskPatch, shape, viewX, viewY);
    drawRimeHalo(mage.x - viewX, mage.y - viewY);
    drawSporePulse(viewX, viewY);
    drawReactionJump(passives.pearlFlash, viewX, viewY);
    drawSpells(cast, shape, viewX, viewY);
    if (secondaryEquipped)
        drawSpells(secondary, shape, viewX, viewY);
    for (const Enemy &enemy : roomEnemies) {
        if (enemy.stoneLife && (enemy.hp || enemy.wardenShot)) {
            const int xStone = enemy.stoneX - viewX;
            const int yStone = enemy.stoneY - viewY;
            const Colour stoneColour = enemy.stoneReflected ? Turquoise
                : enemy.boss() || !enemy.hp ? Lilac : enemy.kind == EnemyKind::Husk ? GoblinGreen
                : enemy.kind == EnemyKind::BrineSpitter ? Turquoise : Slate;
            if (enemy.wardenShot)
                gfx_fillRect(xStone - 2, yStone, 5, 1, stoneColour);
            gfx_fillRect(xStone - 1, yStone - 1, 3, 3, stoneColour);
            gfx_fillRect(xStone, yStone - 1, 1, enemy.wardenShot ? 3 : 1, White);
        }
        if (!enemy.hp)
            continue;
        if (enemy.huskPuddle) {
            const int puddleX = enemy.stoneX - viewX - HuskPuddleX;
            const int puddleY = enemy.stoneY - viewY - HuskPuddleY;
            gfx_fillRect(puddleX, puddleY, 2 * HuskPuddleX + 1, 2 * HuskPuddleY + 1, Amethyst);
            gfx_fillRect(puddleX + 1, puddleY + 1, 2 * HuskPuddleX - 1, 2 * HuskPuddleY - 1, GoblinGreen);
            gfx_fillRect(puddleX + 4 + (enemy.huskPuddle % 5), puddleY + 2, 2, 2, White);
        }
        const int x = enemy.x - viewX;
        const int y = enemy.y - viewY;
        switch (enemy.kind) {
        case EnemyKind::Guardian: drawGuardian(enemy, x, y); break;
        case EnemyKind::Bulwark:
        case EnemyKind::Hierophant: drawWarden(enemy, shape, x, y); break;
        case EnemyKind::Husk:
        case EnemyKind::Skater:
        case EnemyKind::Crawler:
        case EnemyKind::BrineSpitter:
        case EnemyKind::Larva:
        case EnemyKind::Brood: drawCisternEnemy(enemy, x, y); break;
        case EnemyKind::Bat: drawBat(enemy, x, y); break;
        case EnemyKind::Sentinel:
        case EnemyKind::Squire:
        case EnemyKind::Wisp:
        case EnemyKind::Adept:
        case EnemyKind::Archer: drawKeepGuard(enemy, shape, x, y); break;
        case EnemyKind::Slime:
        case EnemyKind::Blob: drawSlime(enemy, x, y); break;
        default: drawGoblin(enemy, x, y); break;
        }
        if (enemy.frozen) {
            drawPaint(x, y, frozen, sizeof frozen / sizeof *frozen);
        }
        if (enemy.rimeChill) {
            drawPaint(x, y, rimeChill, sizeof rimeChill / sizeof *rimeChill);
        }
        if (enemy.charged)
            gfx_fillRect(x + 5, y - 6, 2, 3, Gold);
        if (enemy.fractured) {
            drawPaint(x, y, fractured, sizeof fractured / sizeof *fractured);
        }
        if (enemy.venom) {
            const int lift = (combatFrame / 6) % 4;
            gfx_fillRect(x - 4, y - 6 - lift, 2, 2, Lilac);
            gfx_fillRect(x + 4, y - 4 - (3 - lift), 1, 2, Amethyst);
        }
        if (enemy.snare) {
            drawPaint(x, y, snare, sizeof snare / sizeof *snare);
        }
        if (enemy.displaced && enemy.displaced > 25) {
            drawPaint(x, y, displaced, sizeof displaced / sizeof *displaced);
        }
        if (enemy.burn && (combatFrame / 4) % 2 == 0) {
            drawPaint(x, y, burn, sizeof burn / sizeof *burn);
        }

    }
    if (!invulnerable || (invulnerable / 4) % 2 == 0)
        drawMage(mage.x - viewX, mage.y - viewY, cast.aimX < 0);
    if (viewY)
        gfx_fillRect(0, 0, 128, 20, Void);
    const char *roomName = keep ? KeepNames : cistern ? CisternNames : RoomNames;
    for (uint8_t i = 0; i < room.layout; ++i)
        while (*roomName++) {}
    text35(4, 3, roomName, White);
    drawSpellSlot(3, "A", cast, true);
    drawSpellSlot(31, "B", secondary, secondaryEquipped);
    for (uint8_t i = 0; i < uint8_t(Passive::Count); ++i)
        if (passives.has(Passive(i)))
            gfx_fillRect(54 + i * 5, 18, 3, 2, PassiveColours[i]);
    if (passives.has(Passive::EmberGlass)) {
        for (uint8_t i = 0; i < 3; ++i) {
            const Colour colour = passives.emberCasts == 2 ? Gold
                : i < passives.emberCasts ? Ember : Stone;
            gfx_fillRect(55 + i * 4, 17, 3, 1, colour);
        }
    }
    for (uint8_t i = 0; i < 3; ++i) {
        const Colour heart = i < hearts ? Ember : Stone;
        const int x = 58 + i * 7;
        gfx_fillRect(x, 10, 2, 1, heart);
        gfx_fillRect(x + 3, 10, 2, 1, heart);
        gfx_fillRect(x, 11, 5, 2, heart);
        gfx_fillRect(x + 1, 13, 3, 1, heart);
        gfx_fillRect(x + 2, 14, 1, 1, heart);
    }
    for (uint8_t i = 0; i < cast.tempo; ++i)
        gfx_fillRect(80 + i * 4, 16, 2, 2, Turquoise);
    if (room.layout == Guardian) {
        gfx_fillRect(25, 117, 78, 11, Void);
        if (roomEnemies[0].hp) {
            const Enemy &boss = roomEnemies[0];
            const bool phaseTwo = boss.kind == EnemyKind::Hierophant;
            const char *name = keep ? (phaseTwo ? "PRISM HIEROPHANT" : "CROWNED BULWARK")
                : cistern ? "GEODE BROOD" : "CRYSTAL GUARDIAN";
            const uint8_t maxHP = keep ? (phaseTwo ? HierophantHP : BulwarkHP)
                : cistern ? BroodHP : GuardianHP;
            centered(118, name, Lilac);
            gfx_fillRect(28, 125, 72, 2, Stone);
            gfx_fillRect(28, 125, 72 * boss.hp / maxHP, 2, Amethyst);
        } else {
            if (chestRewardPending())
                centered(119, nearRewardChest() ? "B  OPEN CHEST" : "BOSS CHEST UNLOCKED", Gold);
            else
                centered(119, pickupFrames ? "+1 HEART" : "NORTH EXIT OPEN", Turquoise);
        }
    } else if (room.layout == Cache && (doorsLocked() || chestRewardPending())) {
        gfx_fillRect(22, 117, 84, 10, Void);
        const char *status = chestRewardPending() ? (nearRewardChest() ? "B  OPEN CHEST" : "CHEST UNLOCKED")
            : cacheWaveDelay ? "REINFORCEMENTS" : cacheWave == 1 ? "WAVE 1 / 2" : "WAVE 2 / 2";
        centered(119, status, Gold);
    } else if (pickupFrames) {
        gfx_fillRect(35, 117, 58, 10, Void);
        centered(119, pickupNotice == DropKind::TempoChip ? "CAST SPEED UP" : "+1 HEART", Gold);
    }
    drawMap();
}

static void drawVictory() {
    drawArtwork(VictoryPixels, 128, 119, 0, 0, 1);
    gfx_fillRect(0, 119, 128, 9, 2);
    centered(121, "A NEW CAVE  B REPLAY", Colour(11));
}

static void drawDescent() {
    gfx_clear(Void);
    if (screen != Screen::Descent) {
        const char *result = dungeon.floor == Floor::Keep ? "THE KEEP CLAIMED YOU"
            : dungeon.floor == Floor::Cistern ? "THE CISTERN CLAIMED YOU" : "THE CAVE CLAIMED YOU";
        static constexpr uint8_t defeatedPixels[] = {
            0xc3, 0x66, 0x43, 0x43, 0x1b, 0xa9, 0x5b, 0x8c, 0x50, 0x86, 0xdb, 0x60, 0x1b, 0x9d, 0x33, 0x46,
            0x19, 0x66, 0xd4, 0x36, 0xe1, 0x19, 0x63, 0x9d, 0xb0, 0x01, 0x91, 0x12, 0x5b, 0x8c, 0x71, 0xca,
            0x78, 0x4c, 0x97, 0x1a, 0xd9, 0x38, 0xd0, 0x06, 0xc6, 0x2a, 0x91, 0x31, 0xe6, 0x26, 0x21, 0xb0,
            0x47, 0x06, 0x64, 0x03, 0x4c, 0xb2, 0xf1, 0x1e, 0x1b, 0x4c, 0x30, 0xcc, 0xc4, 0xc0, 0x0e, 0x1b,
            0x4c, 0x35, 0x88, 0x36, 0xd5, 0x30, 0x00,
        };
        centered(46, result, Ember);
        drawArtwork(defeatedPixels, 29, 11, 49, 63, 1);
        centered(86, "A NEW CAVE  B REPLAY", Gold);
        return;
    }
    const int elapsed = millis() - descentStarted;
    for (uint8_t i = 0; i < 8; ++i)
        gfx_fillRect(35 + i * 4, 40 + i * 5, 28, 3, Stone);
    const int depth = elapsed / 30;
    drawMage(49 + depth * 4 / 5, 35 + depth);
    centered(96, "DESCENDING", Lilac);
    centered(108, dungeon.floor == Floor::Cave ? "CRYSTAL CISTERN" : "PRISM KEEP", Turquoise);
}

void setup() {
    chgame.boot();
    dbg::begin("RCRY 0.1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(TitlePalette);
    pal::setCycling(false);
#if CHGAME_DEBUG
    dbg::hook = debugHook;
#endif
    chgame.setFrameRate(SpellFrameRate);
    beginSound();
}

void loop() {
    dbg::poll();
    if (!chgame.nextFrame())
        return;

    chgame.pollButtons();
    const Screen previousScreen = screen;
    const bool wasTitleMenu = screen == Screen::Title || screen == Screen::Picker;
    if (screen == Screen::Title || screen == Screen::FloorEnd || screen == Screen::Defeat) {
        ++titleFrames;
        if (chgame.justPressed(A_BUTTON)) {
            pickerReturn = screen;
            screen = Screen::Picker;
        } else if (hasSeed && chgame.justPressed(B_BUTTON)) {
            startCave(savedRunSeed, savedStarter);
        }
    } else if (screen == Screen::Picker) {
        ++titleFrames;
        const int8_t step = bool(chgame.justPressed(RIGHT_BUTTON)) - bool(chgame.justPressed(LEFT_BUTTON));
        selected = Starter((uint8_t(selected) + StarterCount + step) % StarterCount);
        if (chgame.justPressed(B_BUTTON))
            screen = pickerReturn;
        else if (chgame.justPressed(A_BUTTON))
            startCave(micros() ^ (titleFrames * 0x9e3779b9u), selected);
    } else if (screen == Screen::CrystalReward) {
        if (rewardOffers.count == 2 && (chgame.justPressed(LEFT_BUTTON) || chgame.justPressed(RIGHT_BUTTON))) {
            rewardChoice ^= 1;
            queueSfx(Sfx::Menu);
            rewardHold = 0;
            rewardReady = false;
        }
        if (!chgame.pressed(A_BUTTON)) {
            rewardReady = true;
            rewardHold = 0;
        }
        if (chgame.justPressed(B_BUTTON)) {
            queueSfx(Sfx::Menu);
            waitForCastRelease = true;
            waitForSecondaryRelease = true;
            screen = Screen::Cave;
        } else if (rewardReady && chgame.pressed(A_BUTTON) && ++rewardHold >= RewardHoldFrames) {
            const CrystalId choice = rewardOffers.choices[rewardChoice];
            if (isPassiveCrystal(choice))
                passives.take(crystalPassive(choice));
            else
                equipActive(Starter(choice));
            queueSfx(Sfx::Crystal);
            claimedRewards |= uint32_t(1) << mage.room;
            waitForCastRelease = true;
            waitForSecondaryRelease = true;
            screen = Screen::Cave;
        }
    } else if (screen == Screen::Cave) {
        const int8_t dx = bool(chgame.pressed(RIGHT_BUTTON)) - bool(chgame.pressed(LEFT_BUTTON));
        const int8_t dy = bool(chgame.pressed(DOWN_BUTTON)) - bool(chgame.pressed(UP_BUTTON));
        if (chestRewardPending() && nearRewardChest() && chgame.justPressed(B_BUTTON)) {
            rewardOffers = rollCrystalOffers(dungeon.floorSeed(), mage.room, cast.starter,
                secondaryEquipped ? secondary.starter : Starter::Count, passives);
            if (rewardOffers.count) {
                rewardChoice = rewardHold = 0;
                rewardReady = false;
                screen = Screen::CrystalReward;
                queueSfx(Sfx::Menu);
            } else {
                claimedRewards |= uint32_t(1) << mage.room;
            }
        } else if (chgame.justPressed(SELECT_BUTTON)) {
            screen = Screen::Title;
        } else {
            const uint8_t previousRoom = mage.room;
            cast.face(dx, dy);
            secondary.face(dx, dy);
            mage.move(dungeon, dx, dy, doorsLocked());
            if (mage.room != previousRoom || mage.atExit) {
                cast.clearRoom();
                secondary.clearRoom();
                passives.clearRoom();
            }
            const bool heldA = chgame.pressed(A_BUTTON);
            const bool heldB = chgame.pressed(B_BUTTON);
            if (!heldB)
                waitForSecondaryRelease = false;
            if (!heldA)
                waitForCastRelease = false;
            if (!mage.atExit) {
                const RoomTemplate &shape = Templates[dungeon.rooms[mage.room].layout];
                if (previousRoom != mage.room) {
                    enterEncounter();
                    scenery.enter(dungeon, mage.room);
                }
                const bool wasActive = encounterActive();
                passives.tick(mage, shape, roomEnemies, RoomEnemyCount);
                cast.tick(mage, shape, heldA && !waitForCastRelease,
                          roomEnemies, RoomEnemyCount, &scenery, &passives);
                if (secondaryEquipped)
                    secondary.tick(mage, shape, heldB && !waitForSecondaryRelease,
                                   roomEnemies, RoomEnemyCount, &scenery, &passives);
                passives.plantFromKills(roomEnemies, RoomEnemyCount);
                if (invulnerable)
                    --invulnerable;
                ++combatFrame;
                bool hitMage = false;
                const bool enemiesReady = !roomGrace;
                if (enemiesReady) {
                    for (Enemy &enemy : roomEnemies) {
                        hitMage |= enemy.tick(shape, mage, combatFrame);
                        hitMage |= enemy.touchesMage(mage);
                    }
                } else {
                    --roomGrace;
                }
                if (dungeon.floor == Floor::Keep && dungeon.rooms[mage.room].layout == Guardian
                    && (enemiesReady || !roomEnemies[0].hp))
                    hitMage |= updateWarden(roomEnemies, shape, mage);
                if (hitMage && !invulnerable) {
                    queueSfx(Sfx::Hurt);
                    invulnerable = 60;
                    if (!--hearts)
                        screen = Screen::Defeat;
                }
                if (wasActive) {
                    splitDefeatedSlime(roomEnemies, shape);
                    if (enemiesReady)
                        updateBroodSummons(roomEnemies, shape, mage);
                }
                if (wasActive && !encounterActive()) {
                    if (cacheWave == 1) {
                        cacheWave = 2;
                        cacheWaveDelay = CacheWaveGap;
                    } else {
                        clearedEncounters |= uint32_t(1) << mage.room;
                        queueSfx(Sfx::Clear);
                        if (dungeon.rooms[mage.room].layout == Guardian && hearts && hearts < 3) {
                            ++hearts;
                            pickupNotice = DropKind::ChickenLeg;
                            pickupFrames = 65;
                        }
                    }
                }
                if (cacheWaveDelay && --cacheWaveDelay == 0) {
                    populateEncounter(roomEnemies, dungeon, mage, true);
                    if (!encounterActive())
                        clearedEncounters |= uint32_t(1) << mage.room;
                }
                collectSceneryDrop();
            }
            if (mage.atExit) {
                descentStarted = millis();
                screen = dungeon.floor == Floor::Keep ? Screen::FloorEnd : Screen::Descent;
                queueSfx(screen == Screen::FloorEnd ? Sfx::Victory : Sfx::Clear);
            }
        }
    } else if (millis() - descentStarted >= 1100) {
        if (dungeon.floor == Floor::Cave)
            enterFloor(Floor::Cistern, dungeon.seed);
        else
            enterFloor(Floor::Keep, dungeon.seed);
    }

    const bool titleMenu = screen == Screen::Title || screen == Screen::Picker;
    updateSound(wasTitleMenu, titleMenu);

    if (screen != previousScreen) {
        if (screen == Screen::Title)
            pal::init(TitlePalette);
        else if (screen == Screen::Picker)
            pal::init(Palette);
        else if (screen == Screen::FloorEnd)
            pal::init(VictoryPalette);
    }
    gfx_wait();
    pal::commit();
    switch (screen) {
    case Screen::Title:
        // The title is static. Keep submitting frames, but decode the art only on entry.
        if (previousScreen != Screen::Title || titleFrames == 1)
            drawTitle();
        break;
    case Screen::Picker: drawPicker(); break;
    case Screen::CrystalReward: drawCrystalReward(); break;
    case Screen::Cave: drawCave(); break;
    case Screen::FloorEnd: drawVictory(); break;
    case Screen::Descent:
    case Screen::Defeat: drawDescent(); break;
    }
    gfx_flushAsync();
}

