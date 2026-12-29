#line 1 "/home/mike/code/chgame/roguecrystals/Sounds.cpp"
#include "Sounds.h"
#include "TitleMusic.h"

namespace rogue {

AUDIO_STEPS(MenuCue) = {AUDIO_STEP(2380, 0, 14)};
AUDIO_STEPS(CastCue) = {AUDIO_STEP(1700, 2200, 28)};
AUDIO_STEPS(ImpactCue) = {AUDIO_STEP(1180, 620, 22)};
AUDIO_STEPS(CrystalCue) = {AUDIO_STEP(1560, 0, 32), AUDIO_STEP(2080, 0, 38),
                           AUDIO_STEP(3120, 0, 66)};
AUDIO_STEPS(ClackCue) = {AUDIO_STEP(3020, 0, 12), AUDIO_STEP(1600, 880, 18)};
AUDIO_STEPS(ReactionCue) = {AUDIO_STEP(1880, 2620, 28), AUDIO_STEP(3140, 0, 30)};
AUDIO_STEPS(ClearCue) = {AUDIO_STEP(1040, 0, 32), AUDIO_STEP(1560, 0, 52)};
AUDIO_STEPS(WarningCue) = {AUDIO_STEP(880, 1360, 44), AUDIO_REST(20), AUDIO_STEP(1760, 0, 38)};
AUDIO_STEPS(HurtCue) = {AUDIO_STEP(1280, 760, 54), AUDIO_STEP(760, 420, 36)};
AUDIO_STEPS(VictoryCue) = {AUDIO_STEP(1320, 0, 64), AUDIO_STEP(1760, 0, 64),
                           AUDIO_STEP(2220, 0, 80), AUDIO_STEP(2640, 0, 168)};
AUDIO_STEPS(TitleSilence) = {AUDIO_REST(2)};

static const audio::Effect Sounds[] = {
    AUDIO_EFFECT(MenuCue, audio::SOFT),
    AUDIO_EFFECT(CastCue, audio::SOFT | audio::GLIDE | 1),
    AUDIO_EFFECT(ImpactCue, audio::SOFT | 1),
    AUDIO_EFFECT(CrystalCue, 2),
    AUDIO_EFFECT(ClackCue, 2),
    AUDIO_EFFECT(ReactionCue, 2),
    AUDIO_EFFECT(ClearCue, 2),
    AUDIO_EFFECT(WarningCue, 3),
    AUDIO_EFFECT(HurtCue, 4),
    AUDIO_EFFECT(VictoryCue, 4),
    AUDIO_EFFECT(GrottoTaps, audio::GLIDE),
    AUDIO_EFFECT(TitleSilence, 0),
};
static_assert(sizeof Sounds / sizeof Sounds[0] == uint8_t(Sfx::None), "One effect per cue");

static Sfx pending = Sfx::None;
static uint8_t impactDelay;

void beginSound() {
    audio::begin(Sounds, uint8_t(Sfx::None));
}

void queueSfx(Sfx cue) {
    if (cue == Sfx::Impact && impactDelay)
        return;
    if (pending == Sfx::None || cue > pending)
        pending = cue;
}

void updateSound(bool wasTitleMenu, bool titleMenu) {
    if (impactDelay)
        --impactDelay;
    if (titleMenu) {
        // The title arrangement uses the effect lane for its percussion.
        if (!audio::playing())
            audio::sfx(Sfx::TitleMusic);
    } else if (pending != Sfx::None) {
        audio::sfx(pending);
        if (pending == Sfx::Impact)
            impactDelay = 5;
    } else if (wasTitleMenu) {
        audio::sfx(Sfx::TitleStop);
    }
    pending = Sfx::None;
}

}
