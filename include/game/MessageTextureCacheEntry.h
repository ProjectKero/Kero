#ifndef _GAME_MESSAGETEXTURECACHEENTRY
#define _GAME_MESSAGETEXTURECACHEENTRY

#include <dolphin/types.h>

/* Real shape of the small "entry" struct MaybeFlushMessageTextureCacheEntry
 * (game/FlushMessageTextureCacheEntry.c) fills in - CONFIRMED via that
 * function's own disasm: +0x0 gets `value` stored verbatim, +0x8 is a
 * texture-cache slot index fed to GetMessageTexCacheSlot/BindTextTexture.
 * Fields +0x4-0x7 are unconfirmed padding between the two, and the overall
 * 0xC size is confirmed independently by game/HubTransitionEntry.c's own 5
 * consecutive call sites (item+0x60/0x6c/0x78/0x84/0x90, each exactly 0xC
 * apart) - see game/HubItem.h for the full shared hub-item layout these
 * entries live in. Kept in its own header (rather than
 * game/FlushMessageTextureCacheEntry.h, which also declares that function's
 * own canonical-but-disputed 3-arg signature) so game/HubItem.h can use the
 * struct without pulling in a declaration that conflicts with
 * game/HubTransitionEntry.c's own locally-shadowed 4-arg one (see that
 * file's own top comment for the still-unresolved argument-count
 * puzzle). */
typedef struct MessageTextureCacheEntry {
    s32 unk0;       /* 0x0 - stored value; exact role tangled up in
                      * MaybeFlushMessageTextureCacheEntry's own still-
                      * unresolved caller/callee argument-count puzzle. */
    s32 handle;     /* 0x4 - -1 until fn_8012D7E0 loads the texture */
    s32 boundIndex; /* 0x8 - texture-cache slot index, read directly into
                      * BindTextTexture by every confirmed consumer
                      * (game/HubTransitionUpdate.c, game/OptionsMenu.h's
                      * own bgTextureCacheIndex, game/LanguageSelectMenuDraw.c). */
} MessageTextureCacheEntry; /* 0xC bytes total */

#endif
