#ifndef GAME_ACTORTICK_H
#define GAME_ACTORTICK_H

#include <dolphin/types.h>

/* The first argument of an actor's tick callback. */
typedef struct ActorTick {
    s32 unk0;
    f32 dt; /* 0x04: frame time */
} ActorTick;

#endif
