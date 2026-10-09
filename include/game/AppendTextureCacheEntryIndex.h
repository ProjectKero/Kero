#ifndef GAME_APPENDTEXTURECACHEENTRYINDEX_H
#define GAME_APPENDTEXTURECACHEENTRYINDEX_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/DrawItemListSetup.h"

s32 AppendTextureCacheEntryIndex(TexBindingCache *cache, DrawItemListDesc *desc);
DrawItemList *AppendTextureCacheEntry(TexBindingCache *cache, DrawItemListDesc *desc);

#endif
