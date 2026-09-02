/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSpawnParams5(s32 *arg0, void *arg1) {
    s32 fn_80051DF4(s32, s32, s32, void *, f32, f32);   /* static */

    arg0[4] = fn_80051DF4(M2C_FIELD(arg1, s32 *, -0x14), M2C_FIELD(arg1, s32 *, -0x10), M2C_FIELD(arg1, s32 *, -0xC), arg1, M2C_FIELD(arg1, f32 *, -8), M2C_FIELD(arg1, f32 *, -4));

}

