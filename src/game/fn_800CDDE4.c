#include <dolphin/types.h>
#include "game/SoundBankState.h"
#include "game/MaybeStartDoubleVoiceFadeSafe.h"

/**
 * @note Address: 0x800CDDE4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Stores `a` into g_songBankState's own `+8` BGM-volume byte, then
 * starts only the BGM-side fade (effect 0x15) via
 * MaybeStartDoubleVoiceFadeSafe, leaving the SE-side fade (effect 0x16)
 * untouched.
 */
void fn_800CDDE4(s32 a, s32 b) {
    g_songBankState.bgmVolume = a;
    MaybeStartDoubleVoiceFadeSafe((u8) a, (u16) b, 1, 0);
}
