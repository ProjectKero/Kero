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
    u8 pad10[8];
} NoiseParticle;

/* The pool StepNoisePool steps: `count` particles from +0x110. Only the fields
 * that function touches are named. */
typedef struct NoisePool {
    Actor *owner;          /* 0x00: its extents grow to hold every particle */
    u8 pad04[0xA];
    s16 count;             /* 0x0E */
    u8 pad10[0x24];
    s32 active;            /* 0x34: the particles only move while it is above 0 */
    s32 mode;              /* 0x38: 4 cycles the color */
    f32 time;              /* 0x3C: running noise time */
    f32 spin;              /* 0x40: wraps between two limits */
    f32 spinRate;          /* 0x44 */
    f32 base;              /* 0x48 */
    f32 scale;             /* 0x4C */
    u32 color;             /* 0x50: packed RGBA */
    u8 pad54[0x60 - 0x54];
    f32 hsv[4];            /* 0x60 */
    u8 pad70[0x110 - 0x70];
    NoiseParticle particles[1]; /* 0x110 */
} NoisePool;

/* Steps the pool by `dt` seconds; returns 0. */
s32 StepNoisePool(NoisePool *pool, f32 dt);

#endif
