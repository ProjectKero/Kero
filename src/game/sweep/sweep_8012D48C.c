/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8012D48C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1) {

    M2C_FIELD(arg0, f32 *, 0x168) = farg0;

    M2C_FIELD(arg0, f32 *, 0x16C) = farg1;

    M2C_FIELD(arg0, s32 *, 0x170) = arg1;

    M2C_FIELD(arg0, s32 *, 0x174) = arg2;

}

