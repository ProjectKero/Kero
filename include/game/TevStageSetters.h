#ifndef GAME_TEVSTAGESETTERS_H
#define GAME_TEVSTAGESETTERS_H

#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"

/* GX-mirroring TevStageRecord/TexCoordGenRecord setters, all TRUE 100% -
 * see src/game/TevStageSetters.c/SetTevSwapModeTable.c for the real
 * field layout and dirty-bit mechanism each one drives. */

void SetTexCoordGenCount(s32 count);
void SetTexCoordGenValue(s32 slot, s32 value);
void DisableTexCoordGen(s32 slot, s32 compCode, s32 shapeCode, s32 value);
void SetTevSwapMode(s32 stage, s32 rasSwap, s32 texSwap);
void SetTevOrderChannel(s32 stage, s32 channel);
void SetTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel);
void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
void MaybeApplyTevColorPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex);
void MaybeApplyTevAlphaPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex);

#endif
