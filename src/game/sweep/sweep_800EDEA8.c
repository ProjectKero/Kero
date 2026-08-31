/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800EDEA8(s32 *arg0) {

    return arg0[5];

}

BOOL fn_800EDEB0(u8 *arg0) {
    return (u8) (((arg0[31] & 1) - 1) == 0);
}

