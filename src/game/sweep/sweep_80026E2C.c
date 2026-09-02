/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardConditionalExtraDataField0x78(s32 *arg0, void *arg1) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(arg1, void **, -4);

    arg0[4] = -1;

    if ((s32) M2C_FIELD(temp_r4, u8 *, 0x16) == 4) {

        arg0[4] = (s32) M2C_FIELD(M2C_FIELD(temp_r4, void **, 0x74), u16 *, 0x78);

    }

}

