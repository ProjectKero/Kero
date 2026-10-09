#include <dolphin/types.h>
#include "game/SetBgmVolume.h"
#include "game/FadeMasterVolume.h"
#include "game/SoundSystem.h"

/**
 * @note Address: 0x800CC658
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Fades the music to Options volume setting `level` over 20 ms.
 */
void SetBgmVolume(s32 level) {
    FadeBgmMasterVolume(g_volumeLevels[level], 20);
}
