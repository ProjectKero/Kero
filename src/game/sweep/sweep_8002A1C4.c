/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8002A1C4(void *arg0, s32 *arg1) {

    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) | 0x40);

    M2C_FIELD(arg0, s32 *, 0x18) = (s32) arg1[-1];

}

void fn_8002A1DC(s32 *arg0) {
    s32 fn_800A0280();                                  /* static */

    arg0[4] = fn_800A0280();

}

