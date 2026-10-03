#ifndef GAME_BUILDWAVEPOOL_H
#define GAME_BUILDWAVEPOOL_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The parameters of StepTrailPool's mode 4. */
typedef struct WavePoolParams {
    u32 count;        /* 0x00: particles, and the AllocTask count */
    f32 radius;       /* 0x04: of the ring they stand on */
    f32 base;         /* 0x08 */
    f32 peak;         /* 0x0C */
    f32 duration;     /* 0x10 */
    f32 amplitude;    /* 0x14 */
    f32 spinSpeed;    /* 0x18 */
    u32 colorA;       /* 0x1C: packed RGBA */
    u32 colorB;       /* 0x20 */
    s32 vertexArray;  /* 0x24: narrowed to a u16 */
    s32 mode;         /* 0x28: how the particles' colors cycle (low three bits) */
} WavePoolParams;

void BuildWavePool(Actor *owner, s32 index, void *params);

#endif
