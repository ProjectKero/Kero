#include <dolphin/types.h>
#include "game/fn_800830CC.h"
#include "game/MTRandom.h"

extern u8 lbl_8016D8C8[0x18]; /* same shared blob as game/SetSharedFloatField0x8.c/game/SetSharedBlobFieldTriple.c's own externs - this function writes its own +0x0 byte */

/**
 * @note Address: 0x800830CC
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Sets `lbl_8016D8C8`'s own +0x0 byte: `a == -1` picks a random value
 * in [0,4); `a == -2` picks a random value in [4,8); `a == -3` picks a
 * random value in [0,8); anything else stores `a` directly (truncated
 * to a byte).
 */
void fn_800830CC(s32 a) {
    if (a == -1) {
        lbl_8016D8C8[0] = (u8) ((s32) MTRandomSmall() % 4);
    } else if (a == -2) {
        lbl_8016D8C8[0] = (u8) (((s32) MTRandomSmall() % 4) + 4);
    } else if (a == -3) {
        lbl_8016D8C8[0] = (u8) ((s32) MTRandomSmall() % 8);
    } else {
        lbl_8016D8C8[0] = (u8) a;
    }
}
