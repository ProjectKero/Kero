/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeStartVoiceFadeSafe(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK MaybeStartVoiceFade(s32, s32, s32, M2C_UNK, M2C_UNK); /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeStartVoiceFade(arg0, arg1, arg2, 0, -1);

    MaybeExitSoundCriticalSection();

}

