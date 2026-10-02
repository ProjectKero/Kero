#ifndef GAME_WAVEPOOL_H
#define GAME_WAVEPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/NoisePool.h"

/* The pool StepWavePool steps: like NoisePool, but the particles' base height
 * rises over `duration` seconds. Only the fields that function touches are
 * named. */
typedef struct WavePool {
    Actor *owner;          /* 0x00: its extents grow to hold every particle */
    u8 pad04[0xA];
    s16 count;             /* 0x0E */
    u8 pad10[0x24];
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
    u32 color;             /* 0xA4: packed RGBA */
    u8 padA8[8];
    f32 hsv[4];            /* 0xB0 */
    u8 padC0[0x110 - 0xC0];
    NoiseParticle particles[1]; /* 0x110 */
} WavePool;

/* Steps the pool by `dt` seconds; returns 0. */
s32 StepWavePool(WavePool *pool, f32 dt);

#endif
