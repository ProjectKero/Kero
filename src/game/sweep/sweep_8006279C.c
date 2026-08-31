/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

BOOL fn_8006279C(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), u8 *, 0x1E) == 0;
}

void fn_800627B0(void *arg0, s16 arg1) {

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), s16 *, 0x1C) = arg1;

}

void fn_800627BC(void *arg0) {
    extern f32 lbl_8029DC3C;

    void *temp_r5;



    temp_r5 = M2C_FIELD(arg0, void **, 0x74);

    if ((s32) (((u8) M2C_FIELD(temp_r5, u8 *, 0x1F) >> 1U) & 0x30) != 0x30) {

        M2C_FIELD(temp_r5, s8 *, 0x1E) = 0;

        M2C_FIELD(temp_r5, f32 *, 0x2C) = (f32) lbl_8029DC3C;

        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) & 0xDFFFFFBF);

        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) | 4);

    }

}

