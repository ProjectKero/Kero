#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8005A364.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420]; /* real backing storage: game/AttachMessageTextureCacheEntry.c's own `u8 lbl_8029A810[0x1420]`, cast to RenderState there. */

/**
 * @note Address: 0x8005A364
 * @note Size: 0x4C
 *
 * First-time decompile of a previously fully-unclaimed gap. Copies one
 * 0x24-byte message-texture-cache slot (via GetMessageTexCacheSlot,
 * same real base/index-lookup helper game/AttachMessageTextureCacheEntry.c
 * and 3 other files already use) out into caller-provided `dest`.
 */
void fn_8005A364(void *dest, s32 index) {
    void *slot = GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, index);
    memcpy(dest, slot, 0x24);
}
