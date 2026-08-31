/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8002391C(s32) {
    extern M2C_UNK lbl_8029C060;

    return (s32) M2C_FIELD(&lbl_8029C060, u8 *, 5);
}

void fn_80023928(void) {
    M2C_UNK fn_800CE0F0(M2C_UNK);                       /* extern */
    
    extern M2C_UNK lbl_8029C060;

    M2C_FIELD(&lbl_8029C060, s8 *, 5) = 1;

    fn_800CE0F0(1);

}

