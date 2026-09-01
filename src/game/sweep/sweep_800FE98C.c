/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <math.h>
#include "m2c_macros.h"

void Thunk_800FE98C(void) {
    M2C_UNK fn_800FC4AC();                              /* static */

    fn_800FC4AC();
}

void Thunk_800FE9AC(void) {
    M2C_UNK fn_800FC7E8();                              /* static */

    fn_800FC7E8();
}

/**
 * @note Address: 0x800FE9CC
 * @note Size: 0x24
 *
 * Was `fn_800FE9CC`. Thin f32-narrowing wrapper around cos().
 */
f32 cosf(f32 x) {
    return (f32)cos((f64)x);
}
