#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SoundBankState.h"
#include "game/FadeMasterVolume.h"

/**
 * @note Address: 0x800CDDA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Fades the sound effects master volume to `volume` over `fadeMs` milliseconds.
 */
void FadeSeMasterVolume(s32 volume, s32 fadeMs) {
    g_songBankState.seVolume = volume;
    sndMasterVolume(volume, fadeMs, 0, 1);
}
