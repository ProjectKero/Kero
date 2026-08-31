/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800603A8(void *arg0) {

    void *temp_r4;

    void *temp_r4_2;



    temp_r4 = M2C_FIELD(arg0, void **, 0x10);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFFB);

    temp_r4_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40), void **, 0x74);

    M2C_FIELD(temp_r4_2, u16 *, 0x24) = (u16) (M2C_FIELD(temp_r4_2, u16 *, 0x24) | 4);

    return 0;

}

s32 fn_800603DC(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFBF);

    return 0;

}

