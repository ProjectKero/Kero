#ifndef GAME_INITDRAWITEMRECORD_H
#define GAME_INITDRAWITEMRECORD_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/TexBindingCacheAlloc.h"

void InitDrawItemRecord(DrawItemRecord *record);
DrawItemList *GetTextureCacheSlot(TexBindingCache *cache, s32 index);

#endif
