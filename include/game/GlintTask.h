#ifndef GAME_GLINTTASK_H
#define GAME_GLINTTASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* One particle of a GlintTask (0x50 bytes): a quad drawn in its own color
 * with two textures (rows of the texture-coordinate table). A negative age
 * means the slot is free. */
typedef struct GlintParticle {
    f32 age;            /* 0x00 */
    u8 pad04[4];
    f32 size;           /* 0x08 */
    u8 pad0C[4];
    f32 angle;          /* 0x10: radians the quad is turned by */
    Vec pos;            /* 0x14 */
    f32 color[4];       /* 0x20 */
    u8 pad30[0x10];
    u16 rowA;           /* 0x40: the first texture's row of lbl_8024FAA0 */
    u16 rowB;           /* 0x42: the second texture's */
    u8 pad44[0xC];
} GlintParticle;

/* The task body of a particle kind whose particles are 0x50 bytes and take
 * the texture the task names: a 0x110-byte header, then `count` particles.
 * Only the fields the draw reads are modeled. */
typedef struct GlintTask {
    u8 pad00[4];
    u32 texture;        /* 0x04: -1 until ResolveTaskManagerTexture finds it */
    u16 textureName;    /* 0x08 */
    u8 pad0A[4];
    s16 count;          /* 0x0E */
    u8 pad10[0x34 - 0x10];
    s32 liveCount;      /* 0x34 */
    u8 pad38[0x110 - 0x38];
    GlintParticle particles[1]; /* 0x110: really `count` */
} GlintTask;

#endif
