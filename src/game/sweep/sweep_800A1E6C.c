/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800A1E6C(void *arg0) {

    if ((arg0 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x1C) != 0) && ((u16) M2C_FIELD(arg0, u16 *, 0x1A) != 0)) {
        return 1;
    }
    return 0;

}
