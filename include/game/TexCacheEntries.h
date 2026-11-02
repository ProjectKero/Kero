#ifndef GAME_TEXCACHEENTRIES_H
#define GAME_TEXCACHEENTRIES_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"

s32 AppendTextureCacheEntryIndex(TexBindingCache *cache, DrawItemListDesc *desc);
DrawItemList *AppendTextureCacheEntry(TexBindingCache *cache, DrawItemListDesc *desc);

void InitDrawItemRecord(DrawItemRecord *record);
DrawItemList *GetTextureCacheSlot(TexBindingCache *cache, s32 index);

#endif
