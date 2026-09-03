#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8008F9CC
 * @note Size: 0x34
 *
 * TRUE 100%. Same arg0+0x8 -> (that)+0x68 nested-pointer chain as the
 * address-contiguous fn_8008F994 (game/fn_8008F994.c) - here, instead of
 * testing a field, it sets bit 0x4 of (that)+0x68's own +0x18 u16 field
 * when the chain is non-NULL, then always returns 0. Real struct/field
 * names unconfirmed, no caller found yet.
 */
s32 fn_8008F9CC(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x68);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0x18) | 4);
    }
    return 0;
}
