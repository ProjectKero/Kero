#include <dolphin/types.h>

#include "game/InvokeMarkerCallbackE.h"
#include "game/LevelExitSoundCategoryThunks.h"

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Plays sound effect `sfxId` at full volume, centered, and returns its
 * voice (ForwardToSndFXStartEx).
 */
s32 PlaySfx(s32 sfxId) {
    return ForwardToSndFXStartEx(sfxId, 0x7f, 0x40);
}
