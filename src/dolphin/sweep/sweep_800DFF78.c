/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800DFF78(s32 arg0) {
    extern s32 lbl_8029C440;

    s32 temp_r31;

    s32 temp_r3;



    temp_r31 = lbl_8029C440;

    temp_r3 = OSDisableInterrupts();

    lbl_8029C440 = arg0;

    OSRestoreInterrupts(temp_r3);

    return temp_r31;

}

