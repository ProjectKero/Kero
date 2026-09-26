#include <dolphin/types.h>
#include "game/fn_800B9AEC.h"
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9AEC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * The "is loaded" query half of the fn_800B9AEC(slot)/fn_800B9AAC(slot) pair
 * already referenced by game/DrawIndexedLevelBox.c's own comment: returns
 * whether the `slot`'th array element's own +0x4 field is anything other than
 * the -1 "not yet loaded" sentinel.
 */
s32 fn_800B9AEC(s32 slot) {
    return *(s32 *) (g_resourceSlotTable + slot * 0xC + 4) != -1;
}
