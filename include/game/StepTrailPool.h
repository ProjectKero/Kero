#ifndef GAME_STEPTRAILPOOL_H
#define GAME_STEPTRAILPOOL_H

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"

/* The parameters of mode 3 (build a pool). */
typedef struct TrailPoolParams {
    s32 taskCount;   /* 0x00: the AllocParticleTask count */
    s32 emitRate;    /* 0x04: particles per second */
    f32 life;        /* 0x08: seconds */
    f32 lifeSpread;  /* 0x0C */
    f32 tRate;       /* 0x10 */
    f32 tRateSpread; /* 0x14 */
    f32 coneAngle;   /* 0x18: half-angle of the spawn cone in degrees */
    f32 tStart;      /* 0x1C */
    f32 tSpread;     /* 0x20 */
    f32 size;        /* 0x24 */
    f32 sizeEnd;     /* 0x28 */
    GXColor colorA;  /* 0x2C: the pool's colorStart */
    GXColor colorB;  /* 0x30: its colorEnd */
    GXColor colorC;  /* 0x34: its colorSpread */
    s32 vertexArray; /* 0x38: narrowed to the pool's u16 vertexArray */
} TrailPoolParams;

#endif
