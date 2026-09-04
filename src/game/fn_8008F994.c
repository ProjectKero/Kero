#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8008F994
 * @note Size: 0x38
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 2 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet - the branch targets are correct
 * relative offsets once linked). Guard chain: arg0+0x8 and (that)+0x68
 * are both treated as "maybe absent" pointers (returns 1 if either is
 * NULL), otherwise returns whether (that)+0x38 is zero. Real struct/
 * field names unconfirmed - no caller found yet.
 */
s32 fn_8008F994(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3_2 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3_2 == NULL) {
        return 1;
    }
    temp_r3 = M2C_FIELD(temp_r3_2, void **, 0x68);
    if (temp_r3 == NULL) {
        return 1;
    }
    return M2C_FIELD(temp_r3, s32 *, 0x38) == 0;
}

/**
 * @note Address: 0x8008F9CC
 * @note Size: 0x34
 *
 * TRUE 100%. Same arg0+0x8 -> (that)+0x68 nested-pointer chain as the
 * address-contiguous fn_8008F994 above - here, instead of testing a
 * field, it sets bit 0x4 of (that)+0x68's own +0x18 u16 field when the
 * chain is non-NULL, then always returns 0. Real struct/field names
 * unconfirmed, no caller found yet.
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
