#include <dolphin/types.h>
#include "game/SetSeVolume.h"
#include "game/SoundSystem.h"

s8 g_volumeLevels[4] = {0, 60, 100, 127};

/**
 * @note Address: 0x800CC628
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Fades the sound effects to Options volume setting `level` over 20 ms.
 */
void SetSeVolume(s32 level) {
    FadeSeMasterVolume(g_volumeLevels[level], 20);
}
