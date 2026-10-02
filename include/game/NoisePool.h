#ifndef GAME_NOISEPOOL_H
#define GAME_NOISEPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* One particle of a NoisePool (0x18 bytes): a point on the ground and the
 * noise height above it. */
typedef struct NoiseParticle {
    Vec pos;         /* 0x00 */
    f32 height;      /* 0x0C: set from the noise each step */
    u32 colorA;      /* 0x10: packed RGBA */
    u32 colorB;      /* 0x14 */
} NoiseParticle;

/* The pool StepNoisePool steps: `count` particles from +0x110. Only the fields
 * that function touches are named. */
typedef struct NoisePool {
    Actor *owner;          /* 0x00: its extents grow to hold every particle */
    u32 texture;           /* 0x04: -1 until ResolveTaskManagerTexture finds it */
    u16 textureName;       /* 0x08 */
    u16 vertexArray;       /* 0x0A: which texture-coordinate row the strip uses */
    s16 state;             /* 0x0C: 4 once built */
    s16 count;             /* 0x0E */
    u8 pad10[8];
    u16 flags;             /* 0x18: 0x180 once built */
    u8 pad1A[0x34 - 0x1A];
    s32 active;            /* 0x34: the particles only move while it is above 0 */
    s32 mode;              /* 0x38: 4 cycles the color */
    f32 time;              /* 0x3C: running noise time */
    f32 spin;              /* 0x40: wraps between two limits */
    f32 spinRate;          /* 0x44 */
    f32 base;              /* 0x48 */
    f32 scale;             /* 0x4C */
    u32 color;             /* 0x50: packed RGBA */
    u32 colorB;            /* 0x54 */
    u8 pad58[0x60 - 0x58];
    f32 hsv[4];            /* 0x60 */
    u8 pad70[0x110 - 0x70];
    NoiseParticle particles[1]; /* 0x110 */
} NoisePool;

/* Steps the pool by `dt` seconds; returns 0. */
s32 StepNoisePool(void *pool, f32 dt);

#endif
