/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8002B5E8(void) {
    M2C_UNK Thunk_800CBD38();                              /* extern */

    Thunk_800CBD38();

}

void MaybeForwardTwoValuesResult2(s32 *arg0, s32 *arg1) {
    s32 fn_8005517C(s32, s32);                          /* static */

    arg0[4] = fn_8005517C(arg1[-2], arg1[-1]);

}

