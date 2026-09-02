/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_800CD52C(void) {
    extern s32 MaybeGetMarkerStateBit();  /* old-style: real callee takes 1 arg, this call site passes 0 */

    MaybeGetMarkerStateBit();

}

