#ifndef GAME_STEPTRAILPOOL_H
#define GAME_STEPTRAILPOOL_H

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"

/* The parameters of mode 3 (build a pool). */
typedef struct TrailPoolParams {
    s32 taskCount;   /* 0x00: the AllocTask count */
    s32 unk4;        /* 0x04 */
    f32 unk8;        /* 0x08 */
    f32 unkC;        /* 0x0C */
    f32 unk10;       /* 0x10 */
    f32 unk14;       /* 0x14 */
    f32 unk18;       /* 0x18 */
    f32 unk1C;       /* 0x1C */
    f32 unk20;       /* 0x20 */
    f32 unk24;       /* 0x24 */
    f32 unk28;       /* 0x28 */
    GXColor colorA;  /* 0x2C */
    GXColor colorB;  /* 0x30 */
    GXColor colorC;  /* 0x34 */
    s32 unk38;       /* 0x38: narrowed to a s16 */
} TrailPoolParams;

#endif
