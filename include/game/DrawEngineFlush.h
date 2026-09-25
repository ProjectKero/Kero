#ifndef GAME_DRAWENGINEFLUSH_H
#define GAME_DRAWENGINEFLUSH_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* See src/game/DrawEngineFlush.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */


void MaybeResetTevStage(s32 slot);
void MaybeSetTevStageParam(s32 slot, s32 attr, u8 type, u8 compCnt, u8 compType, u8 frac);
void MaybeFlushChannelState(void);

u32 fn_801305D8(s32 slot, u32 handle);
u16 fn_80130614(s32 slot, s32 texCacheIndex);
void fn_8013069C(void *list);

#endif
