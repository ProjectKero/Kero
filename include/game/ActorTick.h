#ifndef GAME_ACTORTICK_H
#define GAME_ACTORTICK_H

#include <dolphin/types.h>

/* The first argument of an actor's tick callback. */
typedef struct ActorTick {
    f32 time; /* 0x00: running time */
    f32 dt; /* 0x04: frame time */
} ActorTick;

#endif
