#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/MaybeExitBottleCapState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/AmbientSoundChannel.h"
#include "game/GameSystem.h"

extern ActorManager *g_actorManager;
extern void *lbl_8029C138; /* the Bottle Cap gallery state's own private blob pointer, size 0x8 per symbols.txt, same sibling-global convention as game/MaybeExitLoadingScreenState.c's own lbl_8029C098 - this function's only write site */

/**
 * @note Address: 0x8008C378
 * @note Size: 0x48
 *
 * GAME_STATE_BOCAP (15)'s real exit handler - see game/GameStates.c's
 * own dispatch table. Mutes the ambient sound channel, clears pad
 * slot 1's flags, resets the actor manager, then unconditionally frees
 * the state blob and clears the pointer.
 */
void MaybeExitBottleCapState(void) {
    MaybeSetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C138);
    lbl_8029C138 = NULL;
}
