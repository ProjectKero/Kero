#include <dolphin/types.h>

extern s32 lbl_8029C17C;

/**
 * @note Address: 0x800B9B10
 * @note Size: 0x10
 *
 * Computes the address of a 0xC-byte-stride array element:
 * `lbl_8029C17C + index*0xC` (lbl_8029C17C is presumably the array's
 * own base address/pointer). Confirmed caller is MaybeInitLevelState
 * (game/LevelState.c), which calls this with a constant index of 1.
 * Real array/struct meaning unconfirmed. True 100%. Graduated out of
 * the sweep pile.
 */
s32 fn_800B9B10(s32 index) {
    return lbl_8029C17C + (index * 0xC);
}
