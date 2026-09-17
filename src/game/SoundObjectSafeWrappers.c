#include <dolphin/types.h>
#include "game/MaybeActivateSoundObject.h"
#include "game/MaybeReleaseSoundObject.h"
#include "game/SoundCriticalSection.h"
#include "game/MaybeSetSoundObjectPosition.h"
#include "game/MaybeSetSoundObjectTrackParam.h"
#include "game/MaybeSetSoundObjectVolume.h"
#include "game/SoundObjectSafeWrappers.h"


/**
 * @note Address: 0x80109EC0
 * @note Size: 0x1B0 total (5 functions, 0x38/0x48/0x38/0x58/0x68)
 * @note Match: 100%
 *
 * A cohesive, retail-contiguous cluster of 5 byte-identical-shape
 * critical-section-guarded forwarding wrappers around the sound engine's
 * per-object setters: each enters the sound critical section (confirmed
 * void(void) via game/StartDoubleVoiceFadeSafe.c's own typed externs),
 * forwards its arguments unchanged to the named sound-object function,
 * then exits the critical section. All 5 true 100%. Graduated out of the
 * sweep pile as one unit.
 */
void MaybeReleaseSoundObjectSafe(s32 arg0) {
    EnterSoundCriticalSection();
    MaybeReleaseSoundObject(arg0);
    ExitSoundCriticalSection();
}

void MaybeSetSoundObjectTrackParamSafe(s32 arg0, s32 arg1) {
    EnterSoundCriticalSection();
    MaybeSetSoundObjectTrackParam(arg0, arg1);
    ExitSoundCriticalSection();
}

void MaybeActivateSoundObjectSafe(s32 arg0) {
    EnterSoundCriticalSection();
    MaybeActivateSoundObject(arg0);
    ExitSoundCriticalSection();
}

void MaybeSetSoundObjectPositionSafe(s32 arg0, s32 arg1, s32 arg2) {
    EnterSoundCriticalSection();
    MaybeSetSoundObjectPosition(arg0, arg1, arg2);
    ExitSoundCriticalSection();
}

void MaybeSetSoundObjectVolumeSafe(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    EnterSoundCriticalSection();
    MaybeSetSoundObjectVolume(arg0, arg1, arg2, arg3);
    ExitSoundCriticalSection();
}
