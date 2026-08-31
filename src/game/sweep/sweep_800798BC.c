/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800798BC(void *arg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, u8 *, 0x21) = (u8) (M2C_FIELD(temp_r3, u8 *, 0x21) | 2);

}

void fn_800798D0(void *arg0, s16 arg1, f32 farg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, s16 *, 0x22) = arg1;

    M2C_FIELD(temp_r3, f32 *, 0x60) = farg0;

}

