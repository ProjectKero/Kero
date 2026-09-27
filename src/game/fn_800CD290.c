#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/fn_800CD290.h"
#include "game/SoundBankState.h"

/**
 * @note Address: 0x800CD290
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * Starts sound effect `fxId` on the caller-owned 3D emitter `emitter` at
 * `pos` (Y flipped into MusyX's axes), audible up to `maxDistance`.
 */
void StartSfxEmitter(s32 fxId, SND_EMITTER *emitter, f32 *pos, s32 volume, f32 maxDistance) {
    SND_FVECTOR adjustedPos;
    SND_FVECTOR dir = g_emitterSfxDir;

    adjustedPos.x = pos[0];
    adjustedPos.y = -pos[1];
    adjustedPos.z = pos[2];

    sndAddEmitter(emitter, &adjustedPos, &dir, maxDistance, g_songBankState.emitterComp, 0xF, fxId, volume, 0, NULL);
}
