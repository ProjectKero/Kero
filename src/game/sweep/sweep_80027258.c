/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_80027258(s32 *arg0, s32 *arg1) {
    s32 fn_80070E44(s32);                               /* static */

    arg0[4] = fn_80070E44(arg1[-1]);

}

void fn_8002728C(s32 *arg0) {
    extern u8 *lbl_8029C0A8;

    arg0[4] = (s32) *lbl_8029C0A8;

}

void fn_8002729C(void) {
    extern void *lbl_8029C0A8;

    M2C_FIELD(lbl_8029C0A8, u8 *, 1) = (u8) M2C_FIELD(lbl_8029C0A8, u8 *, 0);

    M2C_FIELD(lbl_8029C0A8, u8 *, 0) = 1U;

    M2C_FIELD(lbl_8029C0A8, s8 *, 2) = 0;

}

