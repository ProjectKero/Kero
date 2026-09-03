#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8001149C
 * @note Size: 0x58
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 4 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). Clamps a scroll/index position
 * (arg1) against a bounded window derived from arg0+0x74's own +0x110
 * nested struct: a 13-bit count field (+0x7E, bits 3..15) minus 1 is
 * the max valid index (returns -1 if arg1 is out of range, or if the
 * +0x80/+0x7E gap is under 0x78); otherwise clamps arg1 so it never
 * sits within 0xF of the max. Real struct/field names unconfirmed, no
 * caller found yet.
 */
s32 fn_8001149C(void *arg0, s32 arg1) {
    s32 temp_r3;
    s32 var_r4;
    u16 temp_r5;
    void *temp_r6;

    var_r4 = arg1;
    temp_r6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), void **, 0x110);
    temp_r5 = M2C_FIELD(temp_r6, u16 *, 0x7E);
    temp_r3 = ((temp_r5 >> 3U) & 0x1FFF) - 1;
    if ((temp_r3 < 0) || (temp_r3 <= var_r4)) {
        return -1;
    }
    if ((s32) (M2C_FIELD(temp_r6, u16 *, 0x80) - temp_r5) < 0x78) {
        return -1;
    }
    if ((s32) (temp_r3 - var_r4) < 0xF) {
        var_r4 = temp_r3 - 0xF;
    }
    return var_r4;
}
