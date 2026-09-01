#include <dolphin/types.h>

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real names/signatures for the 3
 * extern calls are still unconfirmed guesses (same guesses already used
 * by game/sweep/sweep_80109EC0.c for the first two) - treat "fn_"/arg0-3
 * as placeholders too. */
extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);
extern void MaybeStartVoiceFade(s32 a, s32 b, s32 c, s32 d, s32 e);

void fn_8010A278(s32 arg0, s32 arg1, u8 arg2, u8 arg3) {
    MaybeEnterSoundCriticalSection();
    if (arg2 != 0) {
        MaybeStartVoiceFade(arg0, arg1, 0x15, 0, -1);
    }
    if (arg3 != 0) {
        MaybeStartVoiceFade(arg0, arg1, 0x16, 0, -1);
    }
    MaybeExitSoundCriticalSection();
}
