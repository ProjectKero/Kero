#ifndef GAME_RESOURCESLOTTABLE_H
#define GAME_RESOURCESLOTTABLE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

/* The common-texture resource slots: one TextureCacheEntry per image in
 * the commtex descriptor blob, built by InitResourceSlotTable and loaded
 * on demand. */
extern TextureCacheEntry *g_resourceSlotTable;
extern void *g_resourceSlotBlob;
extern s32 g_resourceSlotCount;

s32 GetResourceSlotBinding(s32 index);
void LoadResourceSlot(s32 slot);
BOOL IsResourceSlotLoaded(s32 slot);
TextureCacheEntry *GetResourceSlot(s32 index);
void ResetResourceSlots(void);
void InitResourceSlotTable(void);

#endif
