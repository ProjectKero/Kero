#include <dolphin/types.h>
#include "game/Scene.h"
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeResetScene.h"

/**
 * @note Address: 0x80075F70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 9 (scorecard). See
 * game/ScorecardStateInit.c (MaybeInitScorecardState) and
 * game/ScorecardStateUpdate.c (MaybeUpdateScorecardState) for this same
 * state's `init`/`update`.
 */
void MaybeExitScorecardState(void) {

    extern void *lbl_8029C0F0;

    SetAmbientSoundChannel(0, 0);

    MaybeResetScene(g_scene);

    GameHeapFree(lbl_8029C0F0);

    lbl_8029C0F0 = 0;

}
