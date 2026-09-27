#ifndef _GAME_TEXTURECACHEENTRY
#define _GAME_TEXTURECACHEENTRY

#include <dolphin/types.h>
#include "game/TexObjCache.h"

/* Real shape of the small "entry" struct FlushTextureCacheEntry
 * (game/FlushMessageTextureCacheEntry.c) fills in - CONFIRMED via that
 * function's own disasm: +0x0 gets `value` stored verbatim, +0x8 is a
 * texture-cache slot index fed to GetTextureCacheSlot/BindTextTexture.
 * Fields +0x4-0x7 are unconfirmed padding between the two, and the overall
 * 0xC size is confirmed independently by game/FrontEndEntry.c's own 5
 * consecutive call sites (item+0x60/0x6c/0x78/0x84/0x90, each exactly 0xC
 * apart) - see game/FrontEndState.h for the full shared hub-item layout these
 * entries live in. Kept in its own header (rather than
 * game/FlushMessageTextureCacheEntry.h, which also declares that function's
 * own canonical-but-disputed 3-arg signature) so game/FrontEndState.h can use the
 * struct without pulling in a declaration that conflicts with
 * game/FrontEndEntry.c's own locally-shadowed 4-arg one (see that
 * file's own top comment for the still-unresolved argument-count
 * puzzle). */
typedef struct TextureCacheEntry {
    TexImageDesc *image; /* 0x0 */
    s32 handle;          /* 0x4 - its texObjCache index; -1 until LoadTextureCacheEntry loads it */
    s32 boundIndex;      /* 0x8 - its text-texture binding, read by BindTextTexture */
} TextureCacheEntry; /* 0xC bytes total */

/* Loads `entry` (a TextureCacheEntry) into the texture cache, and binds it
 * with `bindFlags` if `bind` is set. */
void LoadTextureCacheEntry(void *entry, s32 bind, s32 bindFlags);

#endif
