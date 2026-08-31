/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800B7C14(f32 *arg0, f32 *arg1, f32 farg0) {

    arg1[0] = (f32) ((arg0[14] + arg0[8]) - farg0);

    arg1[1] = (f32) ((arg0[15] + arg0[9]) - farg0);

    arg1[2] = (f32) ((arg0[16] + arg0[10]) - farg0);

    arg1[3] = (f32) (farg0 + (arg0[14] + arg0[11]));

    arg1[4] = (f32) (farg0 + (arg0[15] + arg0[12]));

    arg1[5] = (f32) (farg0 + (arg0[16] + arg0[13]));

}

