#ifndef GAME_TRAILPOOL_H
#define GAME_TRAILPOOL_H

#include <dolphin/types.h>
#include "game/ParticleHeader.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* One particle of a TrailPool (0x50 bytes). A negative age means unused. */
#define TRAIL_POOL_BUILT 6

typedef struct TrailParticle {
    f32 age;         /* 0x00: seconds, counted up to `lifetime` */
    f32 lifetime;    /* 0x04 */
    f32 size;        /* 0x08: advances by sizeRate every step */
    f32 sizeRate;    /* 0x0C */
    Vec origin;      /* 0x10 */
    Vec velocity;    /* 0x1C: its position is origin + velocity * t */
    f32 t;           /* 0x28: advances by tRate; the particle ends when it reaches 0 */
    f32 tRate;       /* 0x2C */
    f32 color[4];    /* 0x30: advanced toward colorStep (AddScaledVec4) */
    f32 colorStep[4]; /* 0x40 */
} TrailParticle;

/* The pool StepParticlePool steps (built by StepTrailPool): `count` particles from
 * +0x110. Only the fields those functions touch are named. */
#define TRAIL_POOL_BUILT 6

typedef struct TrailPool {
    union {
        ParticleHeader header;
        struct {
            Actor *bounds; /* 0x00: its extents grow to hold every live particle; its position is the emitter's */
            u8 pad04[6];
            u16 vertexArray;       /* 0x0A: which g_ringUvRows row the draw takes its texture coordinates from */
            s16 state;             /* 0x0C: TRAIL_POOL_BUILT once built */
            s16 count;             /* 0x0E */
            void *pad10[2];        /* 0x10: the task's tick and hook */
            u16 flags;             /* 0x18: PARTICLE_TASK_* (0x4 paused, 0x20 drawn in the node's space, 0x60 fixed position) */
        };
    };
    u8 pad1C[0x34 - 0x1C];
    s32 emitRate;          /* 0x34: particles per second */
    s32 liveCount;         /* 0x38: how many the last step kept alive */
    f32 tRate;             /* 0x3C: the particles' tRate, and how far a draw may move it */
    f32 tRateSpread;       /* 0x40 */
    u8 pad44[4];
    f32 emitAccum;         /* 0x48: the fraction of a particle not yet emitted */
    u8 pad4C[4];
    f32 coneAngle;         /* 0x50: half-angle of the spawn cone in degrees */
    f32 life;              /* 0x54 */
    f32 lifeSpread;        /* 0x58 */
    f32 tStart;            /* 0x5C: the particles' starting t, and how far a draw may move it */
    f32 tSpread;           /* 0x60 */
    u8 pad64[4];
    f32 size;              /* 0x68 */
    f32 sizeSpread;        /* 0x6C */
    f32 sizeEnd;           /* 0x70 */
    Vec pos;               /* 0x74: the emitter's position, copied from `bounds` unless fixed */
    f32 colorStart[4];     /* 0x80: a color as floats, 0 to 1 */
    f32 colorSpread[4];    /* 0x90 */
    f32 colorEnd[4];       /* 0xA0 */
    u8 padB0[0x110 - 0xB0];
    TrailParticle particles[1]; /* 0x110 */
} TrailPool;

#endif
