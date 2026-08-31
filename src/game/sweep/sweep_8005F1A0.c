/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8005F1A0(void) {
    M2C_UNK fn_80128134(s32);                           /* extern */
    
    M2C_UNK fn_8013FC14(s32, s32);                      /* extern */
    
    M2C_UNK fn_800AD6DC(s32);                           /* static */
    
    extern void *lbl_8029C038;
    
    extern s32 lbl_8029C068;
    
    extern s32 lbl_8029C074;
    
    extern s32 lbl_8029C0C0;

    M2C_FIELD(lbl_8029C038, s8 *, 4) = (s8) (M2C_FIELD(lbl_8029C038, u8 *, 6) - 1);

    ClearPadSlotFlags(1U);

    fn_800AD6DC(lbl_8029C074);

    fn_8013FC14(lbl_8029C068, ((u16) M2C_FIELD(lbl_8029C038, u16 *, 0x3E) >> 2U) & 1);

    fn_80128134(lbl_8029C0C0);

    lbl_8029C0C0 = 0;

}

