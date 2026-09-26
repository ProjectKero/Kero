#include <dolphin/types.h>
#include "game/HubItem.h"
#include "game/ActorManager.h"
#include "game/ExitBottleCapState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/AmbientSoundChannel.h"
#include "game/GameSystem.h"

extern void *lbl_8029C138; /* the Bottle Cap gallery state's own private blob pointer, size 0x8 per symbols.txt, same sibling-global convention as game/ExitLoadingScreenState.c's own g_hubState - this function's only write site */

/**
 * @note Address: 0x8008C378
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_BOCAP (15)'s real exit handler - see game/GameStates.c's
 * own dispatch table. Mutes the ambient sound channel, clears pad
 * slot 1's flags, resets the actor manager, then unconditionally frees
 * the state blob and clears the pointer.
 */
void ExitBottleCapState(void) {
    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C138);
    lbl_8029C138 = NULL;
}
