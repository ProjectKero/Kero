#include <dolphin/types.h>
#include "game/StateByte8029C142Cluster.h"

extern s8 lbl_8029C142;

/**
 * @note Address: 0x80094BD0
 * @note Size: 0xC
 *
 * Getter for lbl_8029C142. Confirmed caller is
 * MaybeForwardValueToDestField0x10_21
 * (game/ForwardValueToDestField0x10_21.c), reached only through
 * g_actorInitValueHandlers. Real global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile.
 */
u8 fn_80094BD0(void) {
    return lbl_8029C142;
}

/**
 * @note Address: 0x80094BD8
 * @note Size: 0x38
 *
 * Sibling of fn_80094BD0 above (retail-contiguous, immediately
 * following it): sets lbl_8029C142 to `arg0`, then zeroes
 * lbl_8029C154/lbl_8029C155 and resets lbl_8029C150 to kStateFieldC150Zero's
 * current value - a small state-reset bundle around lbl_8029C142. No
 * confirmed caller found yet. True 100%.
 */
void fn_80094BD8(s32 arg0) {
    extern f32 lbl_8029C150;
    extern s8 lbl_8029C154;
    extern s8 lbl_8029C155;
    extern const f32 kStateFieldC150Zero;

    lbl_8029C142 = arg0;
    lbl_8029C155 = 0;
    lbl_8029C154 = 0;
    lbl_8029C150 = kStateFieldC150Zero;
}

/**
 * @note Address: 0x80094BF4
 * @note Size: 0xC
 *
 * Retail-contiguous sibling of fn_80094BD8 above, but sets a
 * DIFFERENT global (lbl_8029C148) - unrelated to lbl_8029C142 beyond
 * address proximity. No confirmed caller found yet. True 100%.
 */
void fn_80094BF4(s32 arg0) {
    extern s8 lbl_8029C148;
    lbl_8029C148 = arg0;
}
