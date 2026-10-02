#include <dolphin/types.h>
#include "game/CandidateActors.h"
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetPickedActorsSettled.h"
#include "game/RingShapeIndices.h"

/**
 * @note Address: 0x80086624
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Resets 6 s32 globals: lbl_8029BD60/lbl_8029BD64 to -1,
 * g_pickedActorsSettled/g_currentSpiderweb/g_pickedCount/lbl_8029C130 to 0. Confirmed
 * caller is ResetLevelExitState (game/ResetLevelExitGlobals.c), called
 * unconditionally as the first step of ExitLevelState
 * (game/LevelStateExit.c). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile.
 */
void ResetPickedActorGlobals(void) {
    lbl_8029BD60 = -1;
    lbl_8029BD64 = -1;
    g_currentSpiderweb = NULL;
    lbl_8029C130[0] = 0;
    g_pickedCount = 0;
    g_pickedActorsSettled = 0;
}

/**
 * @note Address: 0x80086648
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of ResetPickedActorGlobals above: resets just
 * g_pickedActorsSettled (one of the 6 globals above) to 0 and returns 1.
 */
s32 ResetPickedActorsSettled(void) {
    g_pickedActorsSettled = 0;
    return 1;
}
