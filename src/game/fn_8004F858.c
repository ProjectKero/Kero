#include <dolphin/types.h>
#include "m2c_macros.h"

extern void *g_levelData;

/**
 * @note Address: 0x8004F858
 * @note Size: 0x2C
 *
 * Same shape as game/fn_8004F678.c but reads the sub-pointer from
 * +0x70 instead of +0x74 (same +0x70 field game/fn_8004F884.c checks):
 * if `g_levelData->0x2A0` is non-NULL, sets bit 0x4 of that pointer's
 * own +0x70's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed.
 */
void fn_8004F858(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x70);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}

/**
 * @note Address: 0x8004F884
 * @note Size: 0x30
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 2 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). g_levelData+0x2A0 is treated
 * as a "maybe absent" pointer: if non-NULL and bit 0x4 of its own
 * +0x70's +0x18 field is clear, returns 1; otherwise 0. Real struct/
 * field names unconfirmed, no caller found yet. Address-contiguous
 * with fn_8004F858 above, fused into this file.
 */
s32 fn_8004F884(void) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(g_levelData, void **, 0x2A0);
    if ((temp_r3 != NULL) && !(M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x70), u16 *, 0x18) & 4)) {
        return 1;
    }
    return 0;
}
