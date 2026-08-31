/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_80053624(void *arg0) {
    M2C_UNK fn_80086658();                              /* static */

    fn_80086658();

    M2C_FIELD(arg0, s8 *, 0x17) = 0x13;

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), s16 *, 0x56) = 4;

}

