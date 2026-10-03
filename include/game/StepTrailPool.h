#ifndef GAME_STEPTRAILPOOL_H
#define GAME_STEPTRAILPOOL_H

#include <dolphin/types.h>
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
    u32 colorA;      /* 0x2C: packed RGBA */
    u32 colorB;      /* 0x30 */
    u32 colorC;      /* 0x34 */
    s32 unk38;       /* 0x38: narrowed to a s16 */
} TrailPoolParams;

/* Modes: 0 BuildNoisePool, 2 BuildRibbonPool, 4 BuildWavePool, 3 builds the trail pool
 * table[index] of `owner` from `params` (a TrailPoolParams); others do nothing. */
void StepTrailPool(Actor *owner, s32 index, s32 mode, void *params);

#endif
