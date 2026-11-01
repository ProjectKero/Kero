#ifndef GAME_INITDRAWITEMRECORD_H
#define GAME_INITDRAWITEMRECORD_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"

void InitDrawItemRecord(DrawItemRecord *record);
DrawItemList *GetTextureCacheSlot(TexBindingCache *cache, s32 index);

#endif
