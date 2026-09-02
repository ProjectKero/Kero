/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSpawnParams3(s32 *arg0, s32 *arg1) {
    s32 fn_800529E4(s32, s32, M2C_UNK, s32, s32, s32);  /* static */

    arg0[4] = fn_800529E4(arg1[-5], arg1[-4], 0, arg1[-3], arg1[-2], arg1[-1]);

}

void MaybeForwardSpawnParams2(s32 *arg0, void *arg1) {
    s32 fn_8004A3CC(s32, s32, s32, void *, f32);        /* static */

    arg0[4] = fn_8004A3CC(M2C_FIELD(arg1, s32 *, -0x10), M2C_FIELD(arg1, s32 *, -0xC), M2C_FIELD(arg1, s32 *, -8), arg1, M2C_FIELD(arg1, f32 *, -4));

}

