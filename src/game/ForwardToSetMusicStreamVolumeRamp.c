#include <dolphin/types.h>
#include "game/SetMusicStreamVolumeRamp.h"
#include "game/ForwardToSetMusicStreamVolumeRamp.h"


/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues35.c's OpSetMusicStreamVolumeRamp -
 * forwards both incoming argSlot values unchanged into
 * SetMusicStreamVolumeRamp (targetVolume, durationMs).
 */
void ForwardToSetMusicStreamVolumeRamp(s32 a, s32 b) {
    SetMusicStreamVolumeRamp(a, b);
}
