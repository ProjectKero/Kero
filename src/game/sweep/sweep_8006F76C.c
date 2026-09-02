/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 Thunk_8006F76C(void) {
    s32 fn_8008ADFC(s32);                               /* static */

    extern void *lbl_8029C0D8;

    return fn_8008ADFC(M2C_FIELD(lbl_8029C0D8, s32 *, 0x13CC));

}

