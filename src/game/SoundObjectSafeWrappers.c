#include <dolphin/types.h>

extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);
extern void MaybeReleaseSoundObject(s32 arg0);
extern void MaybeSetSoundObjectTrackParam(s32 arg0, s32 arg1);
extern void MaybeActivateSoundObject(s32 arg0);
extern void MaybeSetSoundObjectPosition(s32 arg0, s32 arg1, s32 arg2);
extern void MaybeSetSoundObjectVolume(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * @note Address: 0x80109EC0
 * @note Size: 0x1B0 total (5 functions, 0x38/0x48/0x38/0x58/0x68)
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
    MaybeEnterSoundCriticalSection();
    MaybeReleaseSoundObject(arg0);
    MaybeExitSoundCriticalSection();
}

void MaybeSetSoundObjectTrackParamSafe(s32 arg0, s32 arg1) {
    MaybeEnterSoundCriticalSection();
    MaybeSetSoundObjectTrackParam(arg0, arg1);
    MaybeExitSoundCriticalSection();
}

void MaybeActivateSoundObjectSafe(s32 arg0) {
    MaybeEnterSoundCriticalSection();
    MaybeActivateSoundObject(arg0);
    MaybeExitSoundCriticalSection();
}

void MaybeSetSoundObjectPositionSafe(s32 arg0, s32 arg1, s32 arg2) {
    MaybeEnterSoundCriticalSection();
    MaybeSetSoundObjectPosition(arg0, arg1, arg2);
    MaybeExitSoundCriticalSection();
}

void MaybeSetSoundObjectVolumeSafe(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MaybeEnterSoundCriticalSection();
    MaybeSetSoundObjectVolume(arg0, arg1, arg2, arg3);
    MaybeExitSoundCriticalSection();
}
