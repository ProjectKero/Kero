#ifndef GAME_SPARKPOOL_H
#define GAME_SPARKPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Four floats, copied as a block. */
typedef struct Float4 {
    f32 v[4];
} Float4;

/* One particle of a SparkPool (0x50 bytes), drawn by DrawParticleGlintQuads
 * (as a GlintParticle). Only what SpawnSpark fills in is named. */
typedef struct SparkParticle {
    f32 age;         /* 0x00: below the pool's "free" value means the slot is free */
    f32 lifetime;    /* 0x04 */
    f32 size;        /* 0x08: grows by growth each second */
    f32 growth;      /* 0x0C */
    f32 angle;       /* 0x10: radians the quad is turned by about the vertical */
    Vec pos;         /* 0x14: where it was spawned */
    Float4 start;    /* 0x20: copied from the pool's start values */
    Float4 velocity; /* 0x30: (pool end values - start) / lifetime */
    s16 rowA;        /* 0x40: the first texture's row of g_ringUvRows (13 or 14) */
    s16 rowB;        /* 0x42: the second texture's (1 or 5) */
    u8 pad44[0x50 - 0x44];
} SparkParticle;

/* The particle pool that is LevelData.sparkNode's first item (SpawnSparkleNode's
 * light pool): spawn ranges and the slots. Each "x / xSpread" pair is a value and
 * how far a random draw may move it. Only the fields its users touch are named. */
typedef struct SparkPool {
    Actor *bounds;       /* 0x00: its extents grow to hold every live particle */
    u8 pad04[0x0A - 0x04];
    u16 vertexArray;     /* 0x0A: as ParticleTask.vertexArray */
    u16 kind;            /* 0x0C: index in the particle-item draw table */
    s16 count;           /* 0x0E: slots in `particles` */
    u8 pad10[0x18 - 0x10];
    u16 flags;           /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 liveCount;       /* 0x34: how many particles the last step kept alive */
    f32 life;            /* 0x38: a particle's lifetime in seconds */
    f32 lifeSpread;      /* 0x3C */
    f32 size;            /* 0x40 */
    f32 sizeSpread;      /* 0x44 */
    f32 sizeEnd;         /* 0x48: the size a particle grows to by the end of its life */
    u8 pad4C[4];
    Float4 start;        /* 0x50: a particle's starting color */
    Float4 end;          /* 0x60: its color at the end of the lifetime */
    u8 pad70[0x110 - 0x70];
    SparkParticle particles[1]; /* 0x110: really `count` */
} SparkPool;


#endif
