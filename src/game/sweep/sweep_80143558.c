/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

f32 fn_80143558(f32 farg0) {
    extern f32 lbl_802A00B4;
    extern f32 lbl_802A00B8;

    return -((lbl_802A00B4 * farg0) - lbl_802A00B8) * (farg0 * farg0);
}

void fn_80143570(f32 *arg0, f32 farg0) {
    extern f32 lbl_802A00A8;
    extern f32 lbl_802A00B8;

    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;

    temp_f4 = farg0 * farg0;
    temp_f5 = farg0 * temp_f4;
    temp_f3 = temp_f5 - temp_f4;
    temp_f5_2 = ((lbl_802A00B8 * temp_f4) - temp_f5) - temp_f5;
    arg0[0] = (f32) (lbl_802A00A8 - temp_f5_2);
    arg0[1] = temp_f5_2;
    arg0[2] = (f32) (farg0 + (temp_f3 - temp_f4));
    arg0[3] = temp_f3;
}
