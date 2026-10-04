#ifndef GAME_SPARKLENODEPOOLS_H
#define GAME_SPARKLENODEPOOLS_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The four particle pools of the sparkle node SpawnSparkleNode builds (its
 * `particleTasks`): a light pool of 0x20 particles, then three glow pools.
 * All are tasks that begin with the node that owns them, then the fields
 * below; only what that builder writes is named. */

/* Pool 0: 0x20 particles of 0x50 bytes from +0x110 (ticked by StepSparkPoolParticles). */
typedef struct SparkleLightPool {
    Actor *owner;    /* 0x00 */
    u8 pad04[6];
    s16 unkA;        /* 0x0A */
    s16 kind;        /* 0x0C: index in the particle-item draw table */
    s16 count;       /* 0x0E */
    u8 pad10[8];
    u16 flags;       /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 unk34;       /* 0x34 */
    f32 unk38;       /* 0x38 */
    f32 unk3C;       /* 0x3C */
    f32 unk40;       /* 0x40 */
    f32 unk44;       /* 0x44 */
    f32 unk48;       /* 0x48 */
    u8 pad4C[4];
    f32 unk50;       /* 0x50 */
    f32 unk54;       /* 0x54 */
    f32 unk58;       /* 0x58 */
    f32 unk5C;       /* 0x5C */
    f32 unk60;       /* 0x60 */
    f32 unk64;       /* 0x64 */
    f32 unk68;       /* 0x68 */
    f32 unk6C;       /* 0x6C */
    u8 pad70[0x110 - 0x70];
    f32 particleAge[1][0x50 / 4]; /* 0x110: really `count` particles, the first word of each is its age */
} SparkleLightPool;

/* Pools 1-3: 0x80, 0x80 and 0x40 slots of 0x70 bytes. */
typedef struct SparkleGlowPool {
    Actor *owner;    /* 0x00 */
    u8 pad04[6];
    s16 unkA;        /* 0x0A */
    s16 kind;        /* 0x0C */
    u8 pad0E[0x18 - 0x0E];
    u16 flags;       /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 unk34;       /* 0x34: slot count */
    u8 pad38[4];
    f32 unk3C;       /* 0x3C */
    f32 unk40;       /* 0x40 */
    u8 pad44[4];
    f32 unk48;       /* 0x48 */
    f32 unk4C;       /* 0x4C */
    f32 unk50;       /* 0x50 */
    f32 unk54;       /* 0x54 */
    f32 unk58;       /* 0x58 */
    f32 unk5C;       /* 0x5C */
    u8 pad60[4];
    f32 unk64;       /* 0x64 */
    f32 unk68;       /* 0x68 */
    f32 unk6C;       /* 0x6C */
    f32 unk70;       /* 0x70 */
    u8 pad74[4];
    f32 unk78;       /* 0x78 */
    u8 pad7C[0xE0 - 0x7C];
    f32 unkE0;       /* 0xE0 */
    f32 unkE4;       /* 0xE4 */
    f32 unkE8;       /* 0xE8 */
    f32 unkEC;       /* 0xEC */
    u8 padF0[0x100 - 0xF0];
    f32 unk100;      /* 0x100 */
    f32 unk104;      /* 0x104 */
    f32 unk108;      /* 0x108 */
    f32 unk10C;      /* 0x10C */
} SparkleGlowPool;

#endif
