#ifndef GAME_DRAWENGINEFLUSH_H
#define GAME_DRAWENGINEFLUSH_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* See src/game/RenderPipeline.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */


void ClearVtxDesc(s32 fmt);
void SetVtxAttr(s32 fmt, GXAttr attr, GXAttrType type, GXCompCnt compCnt, GXCompType compType, u8 frac);
void FlushChannelState(void);
void SetReflectionCenter(Vec *center);

TexObjCacheEntry *SetTexObj(s32 slot, TexObjCacheEntry *texObj);
TexObjCacheEntry *SetTexObjByIndex(s32 slot, s32 texCacheIndex);
void SetDrawItemList(void *list);

#endif
