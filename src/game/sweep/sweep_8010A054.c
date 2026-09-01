/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8010A054(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_80108FFC(s32, s32, s32);                     /* static */
    
    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */
    
    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    s32 temp_r31;



    MaybeEnterSoundCriticalSection();

    temp_r31 = fn_80108FFC(arg0, arg1, arg2);

    MaybeExitSoundCriticalSection();

    return temp_r31;

}

s32 fn_8010A0B4(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_801090E0(s32, s32, s32);                     /* static */
    
    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */
    
    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    s32 temp_r31;



    MaybeEnterSoundCriticalSection();

    temp_r31 = fn_801090E0(arg0, arg1, arg2);

    MaybeExitSoundCriticalSection();

    return temp_r31;

}

s32 fn_8010A114(s32 arg0) {
    s32 fn_80109248(s32);                               /* static */
    
    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */
    
    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    s32 temp_r31;



    MaybeEnterSoundCriticalSection();

    temp_r31 = fn_80109248(arg0);

    MaybeExitSoundCriticalSection();

    return temp_r31;

}

