#ifndef GAME_GETINDIRECTARRAYFIELD0X8
#define GAME_GETINDIRECTARRAYFIELD0X8

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"

s32 GetIndirectArrayField0x8(s32 index);

/* The resource-slot table: a GameHeapAlloc'd array built by
 * InitResourceSlotTable, each entry's image pointing into the loaded
 * descriptor blob (lbl_8029C178). */
extern TextureCacheEntry *g_resourceSlotTable;

#endif
