/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 DVDLowBreak(void) {
    extern s32 Breaking;
    
    extern s32 StopAtNextInt;

    StopAtNextInt = 1;

    Breaking = 1;

    return 1;

}

