/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): a constant
 * getter (0x4000 = 16384) with 2 real bl callers (0x8011E548 inside
 * still-undecompiled fn_8011E530, and 0x8011E828 inside
 * game/sweep/sweep_8011E81C.c's own Thunk_8011E81C - i.e. that thunk's
 * forwarding target IS this function, confirmed via address
 * containment). Sibling fn_800E0178 below returns the global
 * lbl_8029C444 instead of a constant - same call shape (void->s32),
 * different data source, suggesting a "default vs. current value"
 * getter pair, but not confirmed. Neither callee's own real name is
 * known. */
s32 fn_800E0170(void) {

    return 0x4000;

}

s32 fn_800E0178(void) {
    extern s32 lbl_8029C444;

    return lbl_8029C444;

}

