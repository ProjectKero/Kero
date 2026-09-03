#include <dolphin/types.h>

extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);
extern void MaybeStartVoiceFade(s32 a, s32 b, s32 c, s32 d, s32 e);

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
