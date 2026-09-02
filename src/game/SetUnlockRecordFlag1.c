#include <dolphin/types.h>

extern u8 *lbl_8029C038;

/**
 * @note Address: 0x8002A99C
 * @note Size: 0x18
 *
 * NonMatching: same residual class as MaybeSetUnlockRecordFlag3, not
 * chased. Byte-identical shape to MaybeSetUnlockRecordFlag3
 * (game/SetUnlockRecordFlag3.c), writing the constant 1 instead of 3.
 */
void MaybeSetUnlockRecordFlag1(s32 unused, u8 *end) {
    *(u8 *) (lbl_8029C038 + *(s32 *) (end - 4) + 9) = 1;
}
