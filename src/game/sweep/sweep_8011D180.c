/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

u16 fn_8011D180(void) {
    extern u32 lbl_8029BF68;

    u32 temp_r0;



    temp_r0 = lbl_8029BF68 * 0xA8351D63;

    lbl_8029BF68 = temp_r0;

    return (u16) (temp_r0 >> 6U);

}

