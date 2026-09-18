#include <dolphin/types.h>
#include "game/MaybeSetMusicStreamVolumeRamp.h"


/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues35.c's OpForwardTwoValues35 -
 * forwards both incoming argSlot values unchanged into
 * MaybeSetMusicStreamVolumeRamp (targetVolume, durationMs).
 */
void ForwardToMaybeSetMusicStreamVolumeRamp(s32 a, s32 b) {
    MaybeSetMusicStreamVolumeRamp(a, b);
}
