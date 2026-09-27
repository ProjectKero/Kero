#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SoundBankState.h"
#include "game/FadeMasterVolume.h"

/**
 * @note Address: 0x800CDDE4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Fades the music master volume to `volume` over `fadeMs` milliseconds.
 */
void FadeBgmMasterVolume(s32 volume, s32 fadeMs) {
    g_songBankState.bgmVolume = volume;
    sndMasterVolume(volume, fadeMs, 1, 0);
}
