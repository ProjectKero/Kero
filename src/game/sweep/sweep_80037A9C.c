/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_80037A9C(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r4, u8 *, 0x32) = (u8) (M2C_FIELD(temp_r4, u8 *, 0x32) - 1);

}

void fn_80037AB0(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r4, u8 *, 0x32) = (u8) (M2C_FIELD(temp_r4, u8 *, 0x32) + 1);

}

