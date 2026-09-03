#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80041C88
 * @note Size: 0x4C
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 3 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). Same arg0+0x8 nested-pointer
 * chain as fn_8008F994/fn_8008F9CC (game/fn_8008F994.c,
 * game/fn_8008F9CC.c) but reads TWO sibling fields off it (+0x68 and
 * +0x6C) and sets bit 0x4 of each one's own +0x18 u16 field when
 * non-NULL. Real struct/field names unconfirmed, no caller found yet.
 */
s32 fn_80041C88(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r4 = M2C_FIELD(temp_r3, void **, 0x68);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r4, u16 *, 0x18) | 4);
    }
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x6C);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0x18) | 4);
    }
    return 0;
}
