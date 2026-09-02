#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"

/**
 * @note Address: 0x8012D54C
 * @note Size: 0x14
 *
 * Tiny slot-pointer helper: returns `base + index*0x24 + 0x14` - same
 * shape as game/GetTexCacheEntryPtr.c's own 0x40-byte-stride/+8-offset
 * helper, but a different array (0x24-byte stride, +0x14 field
 * offset) - the message texture cache indexed via
 * `&lbl_8029A810+0x1168` (see game/MessageTextureCache.c/
 * BindTextRenderState.c/FlushMessageTextureCacheEntry.c, all of which
 * previously called this as an opaque extern). Confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8012D4A0_text.s). Not
 * yet independently byte-diffed against retail.
 */
void *GetMessageTexCacheSlot(void *base, s32 index) {
    return (u8 *) base + index * 0x24 + 0x14;
}
