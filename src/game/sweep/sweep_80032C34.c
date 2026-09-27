/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep/fn_80032C34.h"

void fn_80032C34(void *arg0) {
    extern const f32 kZeroDuration;

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, f32 *, 0x10) = (f32) kZeroDuration;

    M2C_FIELD(temp_r3, s8 *, 0x2C) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x32) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x36) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x38) = 0;

}

