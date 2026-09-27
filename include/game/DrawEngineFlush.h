#ifndef GAME_DRAWENGINEFLUSH_H
#define GAME_DRAWENGINEFLUSH_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* See src/game/RenderPipeline.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */


void ClearVtxDesc(s32 fmt);
void SetVtxAttr(s32 fmt, GXAttr attr, GXAttrType type, GXCompCnt compCnt, GXCompType compType, u8 frac);
void FlushChannelState(void);

u32 fn_801305D8(s32 slot, u32 handle);
u16 fn_80130614(s32 slot, s32 texCacheIndex);
void fn_8013069C(void *list);

#endif
