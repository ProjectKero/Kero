/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 InitializeUART(void) {
    extern s32 BarnacleEnabled;
    
    extern s32 Chan;
    
    extern s32 Dev;
    
    extern s32 Enabled;

    if ((u32) (BarnacleEnabled + 0x5A010000) == 0x5AU) {

        return 0;

    }

    if (!(OSGetConsoleType() & 0x10000000)) {

        Enabled = 0;

        return 2;

    }

    Enabled = 0xA5FF005A;

    Chan = 0;

    Dev = 1;

    return 0;

}

