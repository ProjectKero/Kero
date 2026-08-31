/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8004C27C(void *arg0, f32 farg0, f32 farg1) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, f32 *, 0x3C) = farg0;

    M2C_FIELD(temp_r3, f32 *, 0x40) = farg1;

}

void fn_8004C28C(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r4, u8 *, 0x1D) = (u8) (M2C_FIELD(temp_r4, u8 *, 0x1D) - 1);

}

void fn_8004C2A0(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r4, u8 *, 0x1D) = (u8) (M2C_FIELD(temp_r4, u8 *, 0x1D) + 1);

}

