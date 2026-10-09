#ifndef GAME_TEXBINDINGCACHEALLOC_H
#define GAME_TEXBINDINGCACHEALLOC_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

void ClearTexBindingCache(TexBindingCache *cache);
TexBindingCache *AllocTexBindingCache(s32 capacity);
void ResetResourceSlotToUnloaded(TextureCacheEntry *slot);

#endif
