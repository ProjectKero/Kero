#ifndef GAME_BUILDRIBBONPOOL_H
#define GAME_BUILDRIBBONPOOL_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The parameters of BuildRibbonPool (build a ribbon pool). */
typedef struct RibbonPoolParams {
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
    u32 colors[6];   /* 0x28: packed RGBA */
    s32 unk40;       /* 0x40: narrowed to a s16 */
} RibbonPoolParams;

/* Builds the ribbon pool table[index] of `owner` from `params` (a
 * RibbonPoolParams), the mode 2 of StepTrailPool. */
void BuildRibbonPool(Actor *owner, s32 index, void *params);

#endif
