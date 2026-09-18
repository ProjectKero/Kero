#include <dolphin/types.h>
#include "game/fn_800B9AEC.h"

extern u8 *lbl_8029C17C; /* base of the 0xC-byte-stride array, see game/GetIndirectArrayField0x8.c's own extern */

/**
 * @note Address: 0x800B9AEC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. The
 * "is loaded" query half of the fn_800B9AEC(slot)/fn_800B9AAC(slot)
 * pair already referenced by game/DrawIndexedLevelBox.c's own comment: returns
 * whether the `slot`'th array element's own +0x4 field is anything
 * other than the -1 "not yet loaded" sentinel.
 */
s32 fn_800B9AEC(s32 slot) {
    return *(s32 *) (lbl_8029C17C + slot * 0xC + 4) != -1;
}
