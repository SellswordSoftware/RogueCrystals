#line 1 "/home/mike/code/chgame/roguecrystals/art/title-music/TitleOptions.cpp"
#include <chgame/Audio.h>

enum class Song : uint8_t { LanternVault, CisternEcho, WardenMarch };
extern const audio::Effect SOUNDS[] = {{nullptr, 0, 0}};

// MIDI note and duration pairs. A zero pitch is a rest.
// Lantern Vault · D Dorian, eight bars with a lilting pulse.
static const uint8_t LanternVault[] = {
    86,2, 89,1, 93,1, 95,2,  93,2, 89,1, 88,1, 86,2,
    84,2, 88,1, 91,1, 93,2,  91,2, 88,1, 86,1, 84,1, 0,1,
    86,1, 89,1, 93,1, 98,2, 95,1,  93,1, 91,1, 89,1, 88,2, 0,1,
    91,2, 95,1, 93,1, 88,2,  89,1, 88,1, 86,3, 0,1,
};

// Cistern Echo · E minor, a spacious call and answer.
static const uint8_t CisternEcho[] = {
    88,3, 0,1, 95,2, 91,1, 0,1,  88,2, 86,1, 0,1, 91,2, 0,2,
    84,3, 0,1, 91,2, 96,1, 0,1,  95,2, 93,1, 91,1, 86,2, 0,2,
    88,2, 91,1, 95,1, 100,3, 0,1,  98,2, 95,1, 91,1, 93,2, 0,2,
    86,2, 90,1, 93,1, 95,2, 90,1, 0,1,  88,4, 0,4,
};

// Warden's March · G minor, four square beats per bar.
static const uint8_t WardenMarch[] = {
    91,2, 91,1, 0,1, 94,1, 93,1, 91,2,  87,2, 91,1, 94,1, 98,3, 0,1,
    89,2, 89,1, 0,1, 93,1, 91,1, 89,2,  86,1, 90,1, 93,2, 96,2, 90,1, 0,1,
    91,1, 94,1, 98,2, 103,2, 101,1, 98,1,  94,2, 91,1, 0,1, 96,2, 94,2,
    93,1, 96,1, 98,2, 90,2, 0,2,  91,2, 86,1, 94,1, 91,3, 0,1,
};

static const audio::Melody Songs[] = {
    {LanternVault, sizeof LanternVault / 2, 208, 21},
    {CisternEcho, sizeof CisternEcho / 2, 190, 35},
    {WardenMarch, sizeof WardenMarch / 2, 148, 22},
};

void playSong(Song song, bool loop) {
    audio::melody(Songs[uint8_t(song)], loop);
}
