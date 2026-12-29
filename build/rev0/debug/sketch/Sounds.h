#line 1 "/home/mike/code/chgame/roguecrystals/Sounds.h"
#pragma once

#include <stdint.h>

namespace rogue {

// Order breaks ties when several events request the single speaker on one tick.
enum class Sfx : uint8_t {
    Menu, Cast, Impact, Crystal, Clack, Reaction, Clear, Warning, Hurt, Victory,
    TitleMusic, TitleStop, None
};

void beginSound();
void queueSfx(Sfx cue);
void updateSound(bool wasTitleMenu, bool titleMenu);

}
