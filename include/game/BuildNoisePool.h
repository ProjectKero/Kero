#ifndef GAME_BUILDNOISEPOOL_H
#define GAME_BUILDNOISEPOOL_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The parameters of StepTrailPool's mode 0. */
typedef struct NoisePoolParams {
    s32 count;        /* 0x00: particles, and the AllocTask count */
    f32 radius;       /* 0x04: of the ring they stand on */
    f32 base;         /* 0x08 */
    f32 scale;        /* 0x0C */
    f32 spinSpeed;    /* 0x10 */
    u32 colorA;       /* 0x14: packed RGBA */
    u32 colorB;       /* 0x18 */
    s32 vertexArray;  /* 0x1C: narrowed to a u16 */
    s32 mode;         /* 0x20: how the particles' colors cycle */
} NoisePoolParams;

void BuildNoisePool(Actor *owner, s32 index, void *params);

#endif
