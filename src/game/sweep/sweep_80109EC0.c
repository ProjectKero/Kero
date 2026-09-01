/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeReleaseSoundObjectSafe(s32 arg0) {
    M2C_UNK MaybeReleaseSoundObject(s32);                           /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeReleaseSoundObject(arg0);

    MaybeExitSoundCriticalSection();

}

void MaybeSetSoundObjectTrackParamSafe(s32 arg0, s32 arg1) {
    M2C_UNK MaybeSetSoundObjectTrackParam(s32, s32);                      /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeSetSoundObjectTrackParam(arg0, arg1);

    MaybeExitSoundCriticalSection();

}

void MaybeActivateSoundObjectSafe(s32 arg0) {
    M2C_UNK MaybeActivateSoundObject(s32);                           /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeActivateSoundObject(arg0);

    MaybeExitSoundCriticalSection();

}

void MaybeSetSoundObjectPositionSafe(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK MaybeSetSoundObjectPosition(s32, s32, s32);                 /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeSetSoundObjectPosition(arg0, arg1, arg2);

    MaybeExitSoundCriticalSection();

}

void MaybeSetSoundObjectVolumeSafe(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK MaybeSetSoundObjectVolume(s32, s32, s32, s32);            /* static */

    M2C_UNK MaybeExitSoundCriticalSection();                              /* static */

    M2C_UNK MaybeEnterSoundCriticalSection();                              /* static */

    MaybeEnterSoundCriticalSection();

    MaybeSetSoundObjectVolume(arg0, arg1, arg2, arg3);

    MaybeExitSoundCriticalSection();

}

