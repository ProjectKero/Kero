/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeExitLanguageMenuState(void) {
    extern s8 lbl_8029C090;

    lbl_8029C090 = 0;

}

void Nop_80022DAC(void) {



}

s32 fn_80022DB0(void) {

    return -1;

}

s32 fn_80022DB8(void) {
    extern void MaybeSetLanguageStringTables(s32);

    extern M2C_UNK lbl_8029C060;

    M2C_FIELD(&lbl_8029C060, s8 *, 5) = 1;

    MaybeSetLanguageStringTables(1);

    return 7;

}

