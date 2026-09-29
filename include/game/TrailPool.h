#ifndef GAME_TRAILPOOL_H
#define GAME_TRAILPOOL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/* One particle of a TrailPool (0x50 bytes). A negative age means unused. */
typedef struct TrailParticle {
    f32 age;         /* 0x00: seconds, counted up to `lifetime` */
    f32 lifetime;    /* 0x04 */
    f32 unk8;        /* 0x08: advances by unkC every step */
    f32 unkC;        /* 0x0C */
    Vec origin;      /* 0x10 */
    Vec velocity;    /* 0x1C: its position is origin + velocity * t */
    f32 t;           /* 0x28: advances by tRate; the particle ends when it reaches 0 */
    f32 tRate;       /* 0x2C */
    f32 color[4];    /* 0x30: advanced toward colorStep (fn_80140FF4) */
    f32 colorStep[4]; /* 0x40 */
} TrailParticle;

/* The pool fn_8003CAE0 steps (built by fn_8003B620): `count` particles from
 * +0x110. Only the fields those functions touch are named. */
typedef struct TrailPool {
    CollisionNode *bounds; /* 0x00: its extents grow to hold every live particle */
    u8 pad04[6];
    s16 unkA;              /* 0x0A */
    s16 state;             /* 0x0C: 6 once built */
    s16 count;             /* 0x0E */
    u8 pad10[8];
    s16 unk18;             /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 unk34;             /* 0x34 */
    u8 pad38[4];
    f32 unk3C;             /* 0x3C */
    f32 unk40;             /* 0x40 */
    u8 pad44[0x50 - 0x44];
    f32 unk50;             /* 0x50 */
    f32 unk54;             /* 0x54 */
    f32 unk58;             /* 0x58 */
    f32 unk5C;             /* 0x5C */
    f32 unk60;             /* 0x60 */
    u8 pad64[4];
    f32 unk68;             /* 0x68 */
    f32 unk6C;             /* 0x6C */
    f32 unk70;             /* 0x70 */
    u8 pad74[0x80 - 0x74];
    f32 colorA[4];         /* 0x80: a color as floats, 0 to 1 */
    f32 colorB[4];         /* 0x90 */
    f32 colorC[4];         /* 0xA0 */
    u8 padB0[0x110 - 0xB0];
    TrailParticle particles[1]; /* 0x110 */
} TrailPool;

/* Steps every live particle by `dt` seconds, growing the pool's bounds to
 * hold them; returns how many were live. */
s32 fn_8003CAE0(TrailPool *pool, f32 dt);

#endif
