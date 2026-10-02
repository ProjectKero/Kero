#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/ScorecardContext.h"
#include "m2c_macros.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/ResetScene.h"

/**
 * @note Address: 0x80075F70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 9 (scorecard). See
 * game/ScorecardStateInit.c (InitScorecardState) and
 * game/ScorecardStateUpdate.c (UpdateScorecardState) for this same
 * state's `init`/`update`.
 */
void ExitScorecardState(void) {
    SetAmbientSoundChannel(0, 0);

    ResetScene(g_scene);

    Z_Free(g_scorecardContext);

    g_scorecardContext = NULL;
}
