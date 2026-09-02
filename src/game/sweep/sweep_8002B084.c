/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSoundParams3(s32 *arg0, void *arg1) {
    M2C_UNK Nop_800CBA50(f32);                           /* extern */
    
    s32 fn_800CC190(s32, s32, f32);                     /* extern */

    s32 temp_r31;



    temp_r31 = fn_800CC190(M2C_FIELD(arg1, s32 *, -0x10), M2C_FIELD(arg1, s32 *, -0xC), M2C_FIELD(arg1, f32 *, -8));

    Nop_800CBA50(M2C_FIELD(arg1, f32 *, -4));

    arg0[4] = temp_r31;

}

