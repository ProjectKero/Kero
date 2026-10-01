#ifndef GAME_SPARKPOOL_H
#define GAME_SPARKPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/* Four floats, copied as a block. */
typedef struct Float4 {
    f32 v[4];
} Float4;

/* One particle of a SparkPool (0x50 bytes). Only what fn_80050470 fills in is
 * named; real names are unconfirmed. */
typedef struct SparkParticle {
    f32 age;         /* 0x00: below the pool's "free" value means the slot is free */
    f32 lifetime;    /* 0x04 */
    f32 size;        /* 0x08: grows by growth each second */
    f32 growth;      /* 0x0C */
    f32 unk10;       /* 0x10 */
    Vec pos;         /* 0x14: where it was spawned */
    Float4 start;    /* 0x20: copied from the pool's start values */
    Float4 velocity; /* 0x30: (pool end values - start) * unkC's factor */
    s16 unk40;       /* 0x40 */
    s16 unk42;       /* 0x42 */
    u8 pad44[0x50 - 0x44];
} SparkParticle;

/* The particle pool at (level data +0x2A0)->0x68: spawn ranges and the slots.
 * Only the fields fn_80050470 reads are named. */
typedef struct SparkPool {
    CollisionNode *bounds; /* 0x00: its extents grow to hold every live particle */
    u8 pad04[0x0E - 0x04];
    s16 count;           /* 0x0E: slots in `particles` */
    u8 pad10[0x34 - 0x10];
    s32 liveCount;       /* 0x34: how many particles the last step kept alive */
    f32 range0Start;     /* 0x38 */
    f32 range0End;       /* 0x3C */
    f32 range1Start;     /* 0x40 */
    f32 range1End;       /* 0x44 */
    f32 unk48;           /* 0x48 */
    u8 pad4C[4];
    Float4 start;        /* 0x50 */
    Float4 end;          /* 0x60 */
    u8 pad70[0x110 - 0x70];
    SparkParticle particles[1]; /* 0x110: really `count` */
} SparkPool;

/* The system at level data +0x2A0. */
typedef struct SparkSystem {
    u8 pad00[0x68];
    SparkPool *pool;     /* 0x68 */
} SparkSystem;

#endif
