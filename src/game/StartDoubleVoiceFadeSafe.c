#include <dolphin/types.h>

extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);
extern void MaybeStartVoiceFade(s32 a, s32 b, s32 c, s32 d, s32 e);

/**
 * @note Address: 0x8010A278
 * @note Size: 0x94
 *
 * Same critical-section-guarded wrapper shape as
 * game/StartVoiceFadeSafe.c: enters the sound critical section, then
 * conditionally starts up to 2 voice fades with fixed effect codes
 * 0x15/0x16 (literal 0/-1 for the last 2 args of each), gated by
 * `arg2`/`arg3` respectively, then exits. 6 confirmed real callers,
 * all still-undecompiled raw-asm blobs (auto_01_800CDA74_text.s x2,
 * auto_01_800CDE34_text.s x4). Also referenced as the source of
 * MaybeEnterSoundCriticalSection/MaybeExitSoundCriticalSection/
 * MaybeStartVoiceFade's own confirmed signatures by
 * game/SoundObjectSafeWrappers.c and game/StartVoiceFadeSafe.c. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeStartDoubleVoiceFadeSafe(s32 arg0, s32 arg1, u8 arg2, u8 arg3) {
    MaybeEnterSoundCriticalSection();
    if (arg2 != 0) {
        MaybeStartVoiceFade(arg0, arg1, 0x15, 0, -1);
    }
    if (arg3 != 0) {
        MaybeStartVoiceFade(arg0, arg1, 0x16, 0, -1);
    }
    MaybeExitSoundCriticalSection();
}
