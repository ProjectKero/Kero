#ifndef GAME_NOISEPOOL_H
#define GAME_NOISEPOOL_H

#include <dolphin/types.h>
#include "game/ParticleHeader.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedVec4.h"
#include <dolphin/gx/GXStruct.h>

/* One particle of a NoisePool (0x18 bytes): a point on the ground and the
 * noise height above it. */
#define NOISE_POOL_BUILT 4
#define POOL_MODE_CYCLE_COLOR 4 /* the pools' color cycle mode (low three bits) */

typedef struct NoiseParticle {
    Vec pos;         /* 0x00 */
    f32 height;      /* 0x0C: set from the noise each step */
    GXColor colorA;  /* 0x10 */
    GXColor colorB;  /* 0x14 */
} NoiseParticle;

/* NoisePool.flags */
#define NOISE_POOL_FLAG_BUILT 0x180 /* the pool has been built */
#define NOISE_POOL_FLAG_FLIP 0x200 /* toggled each pass */

/* The pool StepNoisePool steps: `count` particles from +0x110. Only the fields
 * that function touches are named. */
#define NOISE_POOL_BUILT 4
#define POOL_MODE_CYCLE_COLOR 4 /* the pools' color cycle mode (low three bits) */

typedef struct NoisePool {
    union {
        ParticleHeader header;
        struct {
            Actor *owner;          /* 0x00: its extents grow to hold every particle */
            u32 texture;           /* 0x04: -1 until ResolveParticleTaskManagerTexture finds it */
            u16 textureName;       /* 0x08 */
            u16 vertexArray;       /* 0x0A: which texture-coordinate row the strip uses */
            s16 state;             /* 0x0C: NOISE_POOL_BUILT once built */
            s16 count;             /* 0x0E */
            void *pad10[2];        /* 0x10: the task's tick and hook */
            u16 flags;             /* 0x18: 0x180 once built */
        };
    };
    u8 pad1C[0x34 - 0x1C];
    s32 active;            /* 0x34: the particles only move while it is above 0 */
    s32 mode;              /* 0x38: 4 cycles the color */
    f32 time;              /* 0x3C: running noise time */
    f32 spin;              /* 0x40: wraps between two limits */
    f32 spinRate;          /* 0x44 */
    f32 base;              /* 0x48 */
    f32 scale;             /* 0x4C */
    GXColor color;         /* 0x50 */
    GXColor colorB;        /* 0x54 */
    AlignedVec4 hsv;            /* 0x60 */
    u8 pad70[0x110 - 0x70];
    NoiseParticle particles[1]; /* 0x110 */
} NoisePool;

/* The parameters of StepTrailPool's mode 0. */
#define NOISE_POOL_BUILT 4
#define POOL_MODE_CYCLE_COLOR 4 /* the pools' color cycle mode (low three bits) */

typedef struct NoisePoolParams {
    u32 count;        /* 0x00: particles, and the AllocParticleTask count */
    f32 radius;       /* 0x04: of the ring they stand on */
    f32 base;         /* 0x08 */
    f32 scale;        /* 0x0C */
    f32 spinSpeed;    /* 0x10 */
    GXColor colorA;   /* 0x14 */
    GXColor colorB;   /* 0x18 */
    s32 vertexArray;  /* 0x1C: narrowed to a u16 */
    s32 mode;         /* 0x20: how the particles' colors cycle */
} NoisePoolParams;

#endif
