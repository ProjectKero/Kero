/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8005AC10(void *arg0, s16 arg1, s16 arg2, f32 farg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, s16 *, 0x38) = arg1;

    M2C_FIELD(temp_r3, s16 *, 0x3A) = arg2;

    M2C_FIELD(temp_r3, f32 *, 0x50) = farg0;

}

