/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSpawnParams4(s32 *arg0, void *arg1) {
    s32 fn_80039F0C(s32, f32, f32, f32, f32);           /* static */

    arg0[4] = fn_80039F0C(M2C_FIELD(arg1, s32 *, -0x14), M2C_FIELD(arg1, f32 *, -0x10), M2C_FIELD(arg1, f32 *, -0xC), M2C_FIELD(arg1, f32 *, -8), M2C_FIELD(arg1, f32 *, -4));

}

