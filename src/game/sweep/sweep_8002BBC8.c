/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSoundParams6(s32 *arg0, void *arg1) {
    s32 fn_80041B44(s32, f32);                          /* static */

    arg0[4] = fn_80041B44(M2C_FIELD(arg1, s32 *, -8), M2C_FIELD(arg1, f32 *, -4));

}

