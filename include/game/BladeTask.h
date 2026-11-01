#ifndef GAME_BLADETASK_H
#define GAME_BLADETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* One particle of a BladeTask (0x70 bytes): a flat blade standing on a ring
 * around the emitter. A negative age means the slot is free. */
typedef struct BladeParticle {
    f32 age;            /* 0x00 */
    u8 pad04[4];
    f32 width;          /* 0x08: the blade reaches half of this either side of its axis */
    u8 pad0C[4];
    f32 length;         /* 0x10: how far the blade reaches from the ring */
    u8 pad14[4];
    f32 radius;         /* 0x18: its distance from the emitter, along the ring's start direction */
    u8 pad1C[4];
    f32 roll;           /* 0x20: radians the blade is turned about its own axis */
    u8 pad24[0xC];
    f32 colorA[4];      /* 0x30: color at the ring end of the blade */
    u8 pad40[0x10];
    f32 colorB[4];      /* 0x50: color at the far end */
    u8 pad60[0x10];
} BladeParticle;

/* The task body of a particle kind drawn as blades: a 0x110-byte header,
 * then `count` particles of 0x70 bytes. Only the fields the draw reads are
 * modeled. */
typedef struct BladeTask {
    u8 pad00[4];
    u32 texture;        /* 0x04: -1 until ResolveParticleTaskManagerTexture finds it */
    u16 textureName;    /* 0x08 */
    u16 vertexArray;    /* 0x0A */
    u8 pad0C[2];
    s16 count;          /* 0x0E */
    u8 pad10[8];
    u16 flags;          /* 0x18 */
    u8 pad1A[0x38 - 0x1A];
    s32 liveCount;      /* 0x38 */
    u8 pad3C[0x110 - 0x3C];
    BladeParticle particles[1]; /* 0x110: really `count` */
} BladeTask;

#endif
