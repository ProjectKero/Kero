#include <dolphin/types.h>

/**
 * @note Address: 0x800A20B4
 * @note Size: 0x18
 *
 * Adds `farg0` into `*arg0`, but only if `arg0` is non-NULL - a
 * null-safe float accumulator. Confirmed caller is
 * game/LevelStateUpdate.c, which passes a pointer read from
 * `ctx+0x85F4` and the per-frame delta time (lbl_8029C9A0). True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeAccumulateOptionalFloat(f32 *arg0, f32 farg0) {
    if (arg0 != NULL) {
        *arg0 += farg0;
    }
}

/**
 * @note Address: 0x800A20CC
 * @note Size: 0x10
 *
 * Retail-contiguous sibling of MaybeAccumulateOptionalFloat above:
 * stores 2 floats into `arg0[4]`/`arg0[5]`. No confirmed caller found
 * yet. True 100%.
 */
void fn_800A20CC(f32 *arg0, f32 farg0, f32 farg1) {
    arg0[4] = farg0;
    arg0[5] = farg1;
}
