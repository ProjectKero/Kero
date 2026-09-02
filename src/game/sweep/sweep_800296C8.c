/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSwapActorField0x17(s32 *arg0, void *arg1) {

    void *temp_r5;



    temp_r5 = M2C_FIELD(arg1, void **, -8);

    if (temp_r5 != NULL) {

        arg0[4] = (s32) M2C_FIELD(temp_r5, u8 *, 0x17);

        M2C_FIELD(temp_r5, u8 *, 0x17) = (u8) M2C_FIELD(arg1, s32 *, -4);

    }

}

