/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800BEC50(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {

    arg0[7] = arg1;

    arg0[8] = arg2;

    arg0[9] = arg3;

    arg0[10] = arg4;

}

void ForwardToDrainMessageQueue(s32 *arg0) {
    M2C_UNK DrainMessageQueue(s32);                           /* extern */

    DrainMessageQueue(arg0[3]);

}

