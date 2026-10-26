#ifndef GAME_SPARKLENODEPOOLS_H
#define GAME_SPARKLENODEPOOLS_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The four particle pools of the sparkle node SpawnSparkleNode builds (its
 * `particleTasks`): a light pool of 0x20 particles, then three glow pools.
 * All are tasks that begin with the node that owns them, then the fields
 * below; only what that builder writes is named. */

/* Pool 0: 0x20 particles of 0x50 bytes from +0x110 (ticked by StepSparkPoolParticles);
 * the layout of a SparkPool. */
typedef struct SparkleLightPool {
    Actor *owner;    /* 0x00 */
    u8 pad04[6];
    s16 vertexArray; /* 0x0A: as ParticleTask.vertexArray */
    s16 kind;        /* 0x0C: index in the particle-item draw table */
    s16 count;       /* 0x0E */
    u8 pad10[8];
    u16 flags;       /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 liveCount;   /* 0x34: how many particles the last step kept alive */
    f32 life;        /* 0x38: a particle's lifetime in seconds */
    f32 lifeSpread;  /* 0x3C: how far a random draw may move it */
    f32 size;        /* 0x40 */
    f32 sizeSpread;  /* 0x44 */
    f32 sizeEnd;     /* 0x48: size at the end of the lifetime */
    u8 pad4C[4];
    f32 colorStartR; /* 0x50: the particle's starting color */
    f32 colorStartG; /* 0x54 */
    f32 colorStartB; /* 0x58 */
    f32 colorStartA; /* 0x5C */
    f32 colorEndR;   /* 0x60: its color at the end of the lifetime */
    f32 colorEndG;   /* 0x64 */
    f32 colorEndB;   /* 0x68 */
    f32 colorEndA;   /* 0x6C */
    u8 pad70[0x110 - 0x70];
    f32 particleAge[1][0x50 / 4]; /* 0x110: really `count` particles, the first word of each is its age */
} SparkleLightPool;

/* Pools 1-3: 0x80, 0x80 and 0x40 slots of 0x70 bytes; the layout of a
 * ParticleTask. */
typedef struct SparkleGlowPool {
    Actor *owner;    /* 0x00 */
    u8 pad04[6];
    s16 vertexArray; /* 0x0A: which texture-coordinate row the quad draws use */
    s16 kind;        /* 0x0C */
    u8 pad0E[0x18 - 0x0E];
    u16 flags;       /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 emitRate;    /* 0x34: particles per second */
    u8 pad38[4];
    f32 speed;       /* 0x3C */
    f32 speedSpread; /* 0x40 */
    u8 pad44[4];
    f32 pad48;       /* 0x48 */
    f32 radius;      /* 0x4C: spawn jitter radius */
    f32 cone;        /* 0x50: half-angle of the spawn cone in degrees */
    f32 life;        /* 0x54: lifetime in seconds */
    f32 lifeSpread;  /* 0x58 */
    f32 gravity;     /* 0x5C: starting gravity scale */
    u8 pad60[4];
    f32 gravityEnd;  /* 0x64: gravity scale at the end of the lifetime */
    f32 size;        /* 0x68 */
    f32 sizeSpread;  /* 0x6C */
    f32 sizeEnd;     /* 0x70: size at the end of the lifetime */
    u8 pad74[4];
    f32 rollSpread;  /* 0x78: radians of random starting roll; also the spin rate */
    u8 pad7C[0xE0 - 0x7C];
    f32 colorStartR; /* 0xE0 */
    f32 colorStartG; /* 0xE4 */
    f32 colorStartB; /* 0xE8 */
    f32 colorStartA; /* 0xEC */
    u8 padF0[0x100 - 0xF0];
    f32 colorEndR;   /* 0x100: the color at the end of the lifetime */
    f32 colorEndG;   /* 0x104 */
    f32 colorEndB;   /* 0x108 */
    f32 colorEndA;   /* 0x10C */
} SparkleGlowPool;

#endif
