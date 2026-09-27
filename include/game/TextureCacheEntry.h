#ifndef _GAME_TEXTURECACHEENTRY
#define _GAME_TEXTURECACHEENTRY

#include <dolphin/types.h>
#include "game/TexObjCache.h"

/* A texture to load on demand: its image, and once loaded its texObjCache
 * index and text-texture binding (g_resourceSlotTable, the scenes' texture
 * slots, and the popups' and widgets' resource slots). */
typedef struct TextureCacheEntry {
    TexImageDesc *image; /* 0x0 */
    s32 handle;          /* 0x4 - its texObjCache index; -1 until LoadTextureCacheEntry loads it */
    s32 boundIndex;      /* 0x8 - its text-texture binding, read by BindTextTexture */
} TextureCacheEntry; /* 0xC bytes total */

/* Loads `tex` into the texture cache, and binds it with `bindFlags` if
 * `bind` is set. */
void LoadTextureCacheEntry(TextureCacheEntry *tex, s32 bind, s32 bindFlags);

#endif
