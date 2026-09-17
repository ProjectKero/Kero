#include <dolphin/types.h>
#include "game/SoundBankState.h"

extern void MaybeStartDoubleVoiceFadeSafe(s32 arg0, s32 arg1, u8 arg2, u8 arg3);

/**
 * @note Address: 0x800CDDA4
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Stores `a` into g_songBankState's own `+9` SE-volume byte, then starts
 * only the SE-side fade (effect 0x16) via MaybeStartDoubleVoiceFadeSafe,
 * leaving the BGM-side fade (effect 0x15) untouched.
 */
void fn_800CDDA4(s32 a, s32 b) {
    g_songBankState.seVolume = a;
    MaybeStartDoubleVoiceFadeSafe((u8) a, (u16) b, 0, 1);
}
