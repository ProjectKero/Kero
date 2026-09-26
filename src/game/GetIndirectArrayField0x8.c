#include <dolphin/types.h>
#include "game/GetIndirectArrayField0x8.h"

/**
 * @note Address: 0x800B9A98
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns `index`'th element (stride 0xC) of the array pointed to by
 * lbl_8029C17C, own +8 s32 field.
 */
s32 GetIndirectArrayField0x8(s32 index) {
    return *(s32 *) (lbl_8029C17C + index * 0xC + 8);
}
