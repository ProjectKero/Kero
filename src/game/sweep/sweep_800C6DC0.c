/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800C6DC0(void) {
    M2C_UNK fn_800AD6DC(s32);                           /* extern */
    
    M2C_UNK fn_80128134(s32);                           /* extern */
    
    M2C_UNK fn_800CBB78(M2C_UNK, M2C_UNK);              /* static */
    
    M2C_UNK Thunk_800CC500();                              /* static */
    
    extern s32 lbl_8029C074;
    
    extern s32 lbl_8029C1A8;

    fn_800CBB78(0, 0);

    Thunk_800CC500();

    ClearPadSlotFlags(1U);

    fn_800AD6DC(lbl_8029C074);

    fn_80128134(lbl_8029C1A8);

    lbl_8029C1A8 = 0;

}

