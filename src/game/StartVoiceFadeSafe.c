#include <dolphin/types.h>
#include "game/SoundCriticalSection.h"
#include "game/MaybeStartVoiceFade.h"
#include "game/MaybeStartVoiceFadeSafe.h"


/**
 * @note Address: 0x8010A218
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Same critical-section-guarded wrapper shape as
 * game/SoundObjectSafeWrappers.c: enters the sound critical section,
 * forwards its 3 arguments to MaybeStartVoiceFade (confirmed 5-arg
 * signature via game/StartDoubleVoiceFadeSafe.c's own typed extern,
 * with literal 0/-1 for the last 2), then exits.
 */
void MaybeStartVoiceFadeSafe(s32 arg0, s32 arg1, s32 arg2) {
    EnterSoundCriticalSection();
    MaybeStartVoiceFade(arg0, arg1, arg2, 0, -1);
    ExitSoundCriticalSection();
}
