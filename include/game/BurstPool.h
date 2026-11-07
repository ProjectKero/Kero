#ifndef GAME_BURSTPOOL_H
#define GAME_BURSTPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One particle of a BurstPool (0x70 bytes). Only what FillBurstPoolFromShape fills in
 * is named. */
typedef struct BurstParticle {
    f32 age;         /* 0x00 */
    u8 pad04[4];
    f32 size;        /* 0x08: starts at the pool's size */
    u8 padC[0x1C - 0xC];
    Vec pos;         /* 0x1C: from the shape's point list */
    u8 pad28[0x40 - 0x28];
    f32 values[4];   /* 0x40: integrated from the pool's ranges */
    u8 pad50[0x68 - 0x50];
    f32 random;      /* 0x68 */
    u8 rollRateHi;   /* 0x6C: cleared when filled; the high byte of a ParticleEmitter particle's rollRate, so probably stops the spin */
} BurstParticle;

/* A particle pool an actor's shape can fill with one particle per point
 * (see FillBurstPoolFromShape). Only the fields that function touches are named. */
typedef struct BurstPool {
/* BurstPool.flags */
#define BURST_POOL_FLAG_FILLED 0x20 /* the pool has been filled once */

    struct Actor *owner; /* 0x00 */
    u8 pad04[8];
    u16 state;           /* 0x0C: set to 9 once filled */
    s16 count;           /* 0x0E: slots in `particles` */
    s32 (*callback)(struct BurstPool *pool, f32 dt); /* 0x10: the particle task tick */
    u8 pad14[4];
    u16 flags;           /* 0x18: bit 0x20 set once filled */
    Vec boundsMin;       /* 0x1C: copied from the shape's first vector */
    Vec boundsMax;       /* 0x28: and its second (shape +0x10) */
    s32 emitRate;        /* 0x34: particles per second; cleared once filled */
    s32 filled;          /* 0x38: how many slots were filled */
    u8 pad3C[0x68 - 0x3C];
    f32 size;            /* 0x68: each particle's starting size */
    u8 pad6C[0xE0 - 0x6C];
    f32 rangeStart[4];   /* 0xE0 */
    f32 rangeEnd[4];     /* 0xF0 */
    u8 pad100[0x110 - 0x100];
    BurstParticle particles[1]; /* 0x110: really `count` */
} BurstPool;

#endif
