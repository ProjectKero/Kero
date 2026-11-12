#ifndef GAME_RIBBONPOOL_H
#define GAME_RIBBONPOOL_H

#include <dolphin/types.h>
#include "game/ParticleHeader.h"
#include "game/Actor.h"
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>

/* One particle of a RibbonPool (0x80 bytes); only its age is written here. A
 * negative age means unused. */
#define RIBBON_POOL_BUILT 5

typedef struct RibbonParticle {
    f32 age;         /* 0x00: seconds, counted up to `lifetime`; negative when unused */
    f32 lifetime;    /* 0x04 */
    u8 pad08[8];
    Vec origin;      /* 0x10 */
    Vec velocity;    /* 0x1C: the ribbon runs along origin + velocity * t */
    f32 length;      /* 0x28: how far past `t` its far end is */
    f32 lengthRate;  /* 0x2C */
    f32 width;       /* 0x30 */
    f32 widthRate;   /* 0x34 */
    f32 t;           /* 0x38 */
    u8 pad3C[4];
    f32 tailColor[4]; /* 0x40 */
    f32 headColor[4]; /* 0x50 */
    f32 tailColorStep[4]; /* 0x60 */
    f32 headColorStep[4]; /* 0x70 */
} RibbonParticle;

/* The pool BuildRibbonPool builds (a task; UpdateRibbonPool is its callback): `count`
 * particles from +0x110. Only the fields that function writes are named. */
#define RIBBON_POOL_BUILT 5

typedef struct RibbonPool {
    union {
        ParticleHeader header;
        struct {
            Actor *bounds; /* 0x00: the actor that owns it; its extents grow to hold every live ribbon */
            u8 pad04[6];
            u16 vertexArray;       /* 0x0A: which g_ringUvRows row the draw takes its texture coordinates from */
            s16 state;             /* 0x0C: RIBBON_POOL_BUILT once built */
            s16 count;             /* 0x0E */
            void *pad10[2];        /* 0x10: the task's tick and hook */
            u16 flags;             /* 0x18: 0x4 paused, 0x20 draws in the node's space, 0x60 fixed position */
        };
    };
    u8 pad1C[0x34 - 0x1C];
    s32 emitRate;          /* 0x34: ribbons per second */
    s32 liveCount;         /* 0x38: how many the last step kept alive */
    f32 emitAccum;         /* 0x3C: the fraction of a ribbon not yet emitted */
    f32 life;              /* 0x40 */
    f32 lifeSpread;        /* 0x44 */
    f32 length;            /* 0x48 */
    f32 lengthSpread;      /* 0x4C */
    f32 lengthEnd;         /* 0x50 */
    f32 width;             /* 0x54 */
    f32 widthSpread;       /* 0x58 */
    f32 widthEnd;          /* 0x5C */
    f32 t;                 /* 0x60 */
    f32 tSpread;           /* 0x64 */
    Vec pos;               /* 0x68: the emitter's position, copied from `bounds` unless fixed */
    u8 pad74[0x80 - 0x74];
    f32 color[6][4];       /* 0x80: tail start, head start, tail spread, head spread, tail end, head end */
    u8 padE0[0x110 - 0xE0];
    RibbonParticle particles[1]; /* 0x110 */
} RibbonPool;

/* The parameters of BuildRibbonPool (build a ribbon pool). */
#define RIBBON_POOL_BUILT 5

typedef struct RibbonPoolParams {
    s32 taskCount;   /* 0x00: the AllocParticleTask count */
    s32 emitRate;    /* 0x04: the pool's fields of the same names */
    f32 life;        /* 0x08 */
    f32 lifeSpread;  /* 0x0C */
    f32 length;      /* 0x10 */
    f32 lengthEnd;   /* 0x14 */
    f32 width;       /* 0x18 */
    f32 widthEnd;    /* 0x1C */
    f32 t;           /* 0x20 */
    f32 tSpread;     /* 0x24 */
    GXColor colors[6]; /* 0x28 */
    s32 vertexArray; /* 0x40: the pool's vertexArray, narrowed to 16 bits */
} RibbonPoolParams;

#endif
