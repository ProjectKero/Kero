#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/InvokeMarker.h"
#include "game/SoundBankState.h"

/**
 * @note Address: 0x800CD31C
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * Plays sound effect `fxId` once at `pos` (a game-space position; MusyX's
 * Y axis points the other way) through MusyX's 3D emitter system, audible
 * up to `maxDistance` (callers pass 100 or 20).
 */
void PlaySfxAtPosition(s32 fxId, f32 *pos, s32 volume, f32 maxDistance) {
    SND_FVECTOR adjustedPos;
    SND_FVECTOR dir = g_positionSfxDir;

    adjustedPos.x = pos[0];
    adjustedPos.y = -pos[1];
    adjustedPos.z = pos[2];

    sndAddEmitter(NULL, &adjustedPos, &dir, maxDistance, g_songBankState.emitterComp, 0, fxId, volume, 0, NULL);
}
