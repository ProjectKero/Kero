/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8008748C(void *arg0, f32 farg0, f32 farg1, f32 farg2) {

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), f32 *, 0x1C) = farg0;

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), f32 *, 0x20) = farg1;

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), f32 *, 0x24) = farg2;

}

