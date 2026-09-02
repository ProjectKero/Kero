#ifndef GAME_DRAWENGINEFLUSH_H
#define GAME_DRAWENGINEFLUSH_H

#include <dolphin/types.h>

/* See src/game/DrawEngineFlush.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */

void MaybeResetTevStage(s32 slot);
void MaybeSetTevStageParam(s32 slot, s32 attr, u8 type, u8 compCnt, u8 compType, u8 frac);
void MaybeFlushChannelState(void);

#endif
