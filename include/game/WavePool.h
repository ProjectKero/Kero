#ifndef GAME_WAVEPOOL_H
#define GAME_WAVEPOOL_H

#include <dolphin/types.h>
#include "game/ParticleHeader.h"
#include "game/Actor.h"
#include "game/AlignedVec4.h"
#include "game/NoisePool.h"
#include <dolphin/gx/GXStruct.h>

/* WavePool.flags */
#define WAVE_POOL_FLAG_BUILT 0x180 /* the pool has been built */
#define WAVE_POOL_FLAG_FLIP 0x200 /* toggled each pass */

/* The pool StepWavePool steps: like NoisePool, but the particles' base height
 * rises over `duration` seconds. Only the fields that function touches are
 * named. */
#define WAVE_POOL_BUILT 0x12

typedef struct WavePool {
    union {
        ParticleHeader header;
        struct {
            Actor *owner;          /* 0x00: its extents grow to hold every particle */
            u32 texture;           /* 0x04: -1 until ResolveParticleTaskManagerTexture finds it */
            u16 textureName;       /* 0x08 */
            u16 vertexArray;       /* 0x0A: which texture-coordinate row the strip uses */
            s16 state;             /* 0x0C: WAVE_POOL_BUILT once built */
            s16 count;             /* 0x0E */
            void *pad10[2];        /* 0x10: the task's tick and hook */
            u16 flags;             /* 0x18: 0x180 once built */
        };
    };
    u8 pad1C[0x34 - 0x1C];
    s32 active;            /* 0x34: the particles only move while it is above 0 */
    s32 mode;              /* 0x38: low three bits 4 cycle the color */
    f32 time;              /* 0x3C: running noise time */
    f32 spin;              /* 0x40: wraps between two limits */
    f32 spinRate;          /* 0x44 */
    f32 base;              /* 0x48: base height at the start */
    f32 peak;              /* 0x4C: and once `duration` has passed */
    f32 duration;          /* 0x50 */
    f32 amplitude;         /* 0x54: how much the noise lifts a particle */
    u8 pad58[0xA4 - 0x58];
    GXColor color;         /* 0xA4 */
    GXColor colorB;        /* 0xA8 */
    AlignedVec4 hsv;            /* 0xB0 */
    u8 padC0[0x110 - 0xC0];
    NoiseParticle particles[1]; /* 0x110 */
} WavePool;

/* The parameters of StepTrailPool's mode 4. */
#define WAVE_POOL_BUILT 0x12

typedef struct WavePoolParams {
    u32 count;        /* 0x00: particles, and the AllocParticleTask count */
    f32 radius;       /* 0x04: of the ring they stand on */
    f32 base;         /* 0x08 */
    f32 peak;         /* 0x0C */
    f32 duration;     /* 0x10 */
    f32 amplitude;    /* 0x14 */
    f32 spinSpeed;    /* 0x18 */
    GXColor colorA;   /* 0x1C */
    GXColor colorB;   /* 0x20 */
    s32 vertexArray;  /* 0x24: narrowed to a u16 */
    s32 mode;         /* 0x28: how the particles' colors cycle (low three bits) */
} WavePoolParams;

#endif
