/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

f32 fn_80041998(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK fn_801408F4(f32 *, f32 *, f32);             /* extern */
    
    extern f32 lbl_8029D2C0;
    
    extern f32 lbl_8029D2C4;

    f32 spC;

    f32 sp8;



    fn_801408F4(&spC, &sp8, -farg1);

    return (sp8 * (spC * (lbl_8029D2C0 * (farg0 * farg0)))) / (lbl_8029D2C4 * farg2);

}

