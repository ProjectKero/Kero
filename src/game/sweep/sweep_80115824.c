/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_80115824(u16 *arg0, u16 *arg1, s16 arg2) {

    *arg0 = (arg2 - (s16) *arg1) / 160;

    *arg1 += (s16) *arg0 * 0xA0;

}

