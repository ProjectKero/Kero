#ifndef GAME_UPDATETEXBINDINGCACHEFADE_H
#define GAME_UPDATETEXBINDINGCACHEFADE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"

/* Points `entry` at the image data `image`, loads and binds it (`bind`,
 * `bindFlags`, see LoadTextureCacheEntry) and starts its fade at `alpha`;
 * `r` and `g` go into the bound texture's color bytes. `unused` (the image
 * size every caller passes) is never read. Always returns 1. */
s32 UpdateTexBindingCacheFade(TextureCacheEntry *entry, void *image, s32 unused, s32 bind, s32 bindFlags, s8 r, s8 g, f32 alpha);

#endif
