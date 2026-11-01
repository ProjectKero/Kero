#ifndef GAME_TEXTURECACHEFADE_H
#define GAME_TEXTURECACHEFADE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

/* Called from game/Font.c's FlushLanguageMenuImage and FlushSplashImage and from
 * PlanetSelectState and its siblings. Every caller passes `size`, but it is
 * never read. */
void FlushTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

/* Points `entry` at the image data `image`, loads and binds it (`bind`,
 * `bindFlags`, see LoadTextureCacheEntry) and starts its fade at `alpha`;
 * `r` and `g` go into the bound texture's color bytes. `unused` (the image
 * size every caller passes) is never read. Always returns 1. */
s32 UpdateTexBindingCacheFade(TextureCacheEntry *entry, void *image, s32 unused, s32 bind, s32 bindFlags, s8 wrapS, s8 wrapT, f32 alpha);

#endif
