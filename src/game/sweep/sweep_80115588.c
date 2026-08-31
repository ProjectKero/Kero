/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"

void fn_80115588(void) {
    extern void *lbl_8029C6A8;

    memset(lbl_8029C6A8, 0, 0x100);

    DCFlushRangeNoSync(lbl_8029C6A8, 0x100U);

}

