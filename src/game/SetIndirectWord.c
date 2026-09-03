#include <dolphin/types.h>

/**
 * @note Address: 0x8013FC14
 * @note Size: 0x8
 *
 * Stores `arg1` into `*arg0`. Confirmed caller is game/BasketballState.c's
 * MaybeExitBasketballState, which passes lbl_8029C068's own value as
 * `arg0` (that global is declared `s32` elsewhere in the project but
 * is evidently used as a pointer-valued handle here - same s32/pointer
 * looseness seen throughout this project) and a 1-bit sound-mode flag
 * as `arg1`. True 100%. Graduated out of the sweep pile.
 */
void fn_8013FC14(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}
