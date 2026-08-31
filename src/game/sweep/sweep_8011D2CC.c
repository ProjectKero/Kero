/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8011D2CC(s32 *arg0) {

    *arg0 <<= 8;

}

void fn_8011D2DC(u32 *arg0, s32 arg1) {
    u32 fn_80106BCC(s32);                               /* static */

    *arg0 = (u32) (((u32) (*arg0 << 0x10) / fn_80106BCC(arg1)) * 0x3E8) >> 5U;

}

u32 fn_8011D324(u32 arg0) {

    return arg0 >> 8U;

}

