/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8002D5C8(s32 *arg0, s32 *arg1) {
    s32 MaybeGetActorSubStateFlagByte(s32);             /* static */

    arg0[4] = MaybeGetActorSubStateFlagByte(arg1[-1]);

}

