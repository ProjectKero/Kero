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

/* The pool fn_8003CAE0 steps: `count` particles from +0x110. */
typedef struct TrailPool {
    CollisionNode *bounds; /* 0x00: its extents grow to hold every live particle */
    u8 pad04[0xA];
    s16 count;             /* 0x0E */
    u8 pad10[0x100];
    TrailParticle particles[1]; /* 0x110 */
} TrailPool;

/* Steps every live particle by `dt` seconds, growing the pool's bounds to
 * hold them; returns how many were live. */
s32 fn_8003CAE0(TrailPool *pool, f32 dt);

#endif
