/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8007860C(void *arg0) {

    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), s32 *, 0x28);

}

void fn_80078618(void *arg0, s16 arg1, f32 farg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, s16 *, 0x34) = arg1;

    M2C_FIELD(temp_r3, f32 *, 0x38) = farg0;

}

