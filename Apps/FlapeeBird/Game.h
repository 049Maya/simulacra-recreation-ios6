// Modified Game 31 translation. See Resources/Credits.txt and LICENSE.
#pragma once
#include <stdint.h>
#include <stdbool.h>
#define GROUND (-.6f)
#define BIRD_X .26f
#define BIRD_W .15f
#define BIRD_H (BIRD_W*141.f/257.f)
#define PIPE_W .3f
#define CAPACITY 8

typedef enum { Ready, Flying, Dying, Over } Phase;
typedef struct { float x, center, gap; bool scored; } Pipe;
typedef struct {
    Phase phase;
    uint32_t seed;
    int score, best, generated, direction, run, count;
    float ceiling, y, velocity, distance, cursor, center, contact;
    double time, nextTap, death;
    Pipe pipes[CAPACITY];
} Game;

void resetGame(Game *g, uint32_t seed, float ceiling, int best);
bool flap(Game *g);
void advance(Game *g, float dt);
float tilt(const Game *g);
bool advanceTitle(Game *g, float dt);
