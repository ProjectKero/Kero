#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/InitCounterState.h"

/**
 * @note Address: 0x8012D4F8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * m2c losing memset's first arg since r3 is left unchanged from entry
 * - real call is memset(ctx, 0, 0x28)). Zeroes a 0x28-byte struct then
 * sets a handful of small flag/counter fields to their initial values.
 * Real struct/field names unconfirmed.
 */
void MaybeInitCounterState(void *ctx) {
    memset(ctx, 0, 0x28);
    *(s8 *) ((u8 *) ctx + 0xE) = 0;
    *(s8 *) ((u8 *) ctx + 0xD) = 0;
    *(s8 *) ((u8 *) ctx + 0xF) = 1;
    *(s8 *) ((u8 *) ctx + 0x10) = 1;
    *(s8 *) ((u8 *) ctx + 0x11) = 1;
    *(s8 *) ((u8 *) ctx + 0x12) = 1;
}

/**
 * @note Address: 0x8012D54C
 * @note Size: 0x14
 * @note Match: 100%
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
