/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8002A324(s32 *arg0) {
    extern u8 lbl_8029C141;

    arg0[4] = (s32) lbl_8029C141;

}

void fn_8002A330(void) {
    extern u8 lbl_8029C141;

    lbl_8029C141 += 1;

}

void fn_8002A340(void) {
    extern s8 lbl_8029C141;

    lbl_8029C141 = 0;

}

