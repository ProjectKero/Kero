#include <dolphin/types.h>
#include "game/GetTexCacheEntryPtr.h"

/**
 * @note Address: 0x8012DA30
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Tiny slot-pointer helper: returns `base + index*0x40 + 8` - the same
 * shape as GetMessageTexCacheSlot's own 0x24-byte-stride/+0x14-offset helper (see
 * game/MessageTextureCache.c), but a different array (0x40-byte
 * stride, +8 field offset). Called from game/DrawEngineFlush.c's
 * fn_80130614 and game/DrawItemListSetup.c's fn_8013148C, both passing
 * `*(void**)(lbl_8029A810+0x116C)` as `base` and a texture-cache index
 * as `index` - real purpose of the 0x40-byte array itself and its +8
 * field are not independently confirmed. Confirmed via ground-truth
 * disasm (build/GKREB2/asm/auto_01_8012D7E0_text.s). Not yet
 * independently byte-diffed against retail.
 */
void *GetTexCacheEntryPtr(void *base, s32 index) {
    return (u8 *) base + index * 0x40 + 8;
}
