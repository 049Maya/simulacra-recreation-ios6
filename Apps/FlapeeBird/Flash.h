#pragma once
#include "Game.h"

// GBFlapeeBirdScreen dieSplash, inverted quadratic with zero linear term.
static inline float deathAlpha(const Game *g) {
    if (g->phase != Dying) return 0;
    double elapsed = g->time - g->death;
    if (elapsed >= .4) return 0;
    float remaining = 1 - elapsed * 2.5;
    return remaining * remaining;
}
