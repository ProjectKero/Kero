#include <dolphin/types.h>
#include "game/SoundCriticalSection.h"
#include "game/MaybeStartVoiceFade.h"


/**
 * @note Address: 0x8010A218
 * @note Size: 0x60
 *
 * Same critical-section-guarded wrapper shape as
 * game/SoundObjectSafeWrappers.c: enters the sound critical section,
 * forwards its 3 arguments to MaybeStartVoiceFade (confirmed 5-arg
 * signature via game/StartDoubleVoiceFadeSafe.c's own typed extern, with
 * literal 0/-1 for the last 2), then exits. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeStartVoiceFadeSafe(s32 arg0, s32 arg1, s32 arg2) {
    MaybeEnterSoundCriticalSection();
    MaybeStartVoiceFade(arg0, arg1, arg2, 0, -1);
    MaybeExitSoundCriticalSection();
}
