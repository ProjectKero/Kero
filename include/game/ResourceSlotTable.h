#ifndef GAME_RESOURCESLOTTABLE_H
#define GAME_RESOURCESLOTTABLE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"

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

struct TexImageDesc;
/* Called from game/Font.c's LoadLanguageMenuImage and LoadLicenseScreenImage and from
 * PlanetSelectState and its siblings. Every caller passes `size`, but it is
 * never read. */
void LoadTextureCacheImage(TextureCacheEntry *entry, struct TexImageDesc *srcPtr, s32 size, s32 flags);

/* Points `entry` at the image data `image`, loads and binds it (`bind`,
 * `bindFlags`, see LoadTextureCacheEntry) and starts its fade at `alpha`;
 * `r` and `g` go into the bound texture's color bytes. `unused` (the image
 * size every caller passes) is never read. Always returns 1. */
s32 LoadTextureCacheEntryWithAlpha(TextureCacheEntry *entry, void *image, s32 unused, s32 bind, s32 bindFlags, s8 wrapS, s8 wrapT, f32 alpha);

#endif
