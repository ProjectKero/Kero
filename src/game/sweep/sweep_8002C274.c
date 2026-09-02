/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GetLanguage.h"

void fn_8002C274(s32 *arg0, s32 *arg1) {
    s32 fn_8002F628(s32);                               /* static */

    arg0[4] = fn_8002F628(arg1[-1]);

}

void fn_8002C2A8(s32 arg0) {

    M2C_FIELD(arg0, s32 *, 0x10) = MaybeGetLanguage(arg0);

}

