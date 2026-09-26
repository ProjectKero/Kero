#include <dolphin/types.h>
#include "game/HubItem.h"
#include "game/ExitLoadingScreenState.h"
#include "game/GameSystem.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/game.h"


/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0xa4 field). Possibly the same function
 * include/game/GameState.h's own HubTransitionUpdate writeup calls
 * "SetupHubTransitionHintWidget" at this identical address (a lazily-
 * allocated help-overlay handle, gated on a flag) - that identification
 * was made in a different investigation context and not independently
 * re-confirmed here, so kept as ReleasePadTriggerPopupRecord rather than asserting the
 * name. Not yet independently landed. */

/**
 * @note Address: 0x8002599C
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_LOADING (0)'s real exit handler: clears pad slot 1's
 * flags, mutes the ambient sound channel, conditionally releases the
 * state's own +0xa4 field via ReleasePadTriggerPopupRecord, conditionally frees the
 * state's own +0x9c and +0xa0 fields via GameHeapFree (clearing
 * each), then unconditionally frees the whole state blob via
 * GameHeapFree (no null check on `state` itself here, unlike sibling
 * exit handlers) and clears the state pointer.
 */
void ExitLoadingScreenState(void) {
    ClearPadSlotFlags(1);
    SetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) g_hubState + 0xa4) != NULL) {
        ReleasePadTriggerPopupRecord(*(void **) ((u8 *) g_hubState + 0xa4));
    }
    if (*(void **) ((u8 *) g_hubState + 0x9c) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_hubState + 0x9c));
        *(void **) ((u8 *) g_hubState + 0x9c) = NULL;
    }
    if (*(void **) ((u8 *) g_hubState + 0xa0) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_hubState + 0xa0));
        *(void **) ((u8 *) g_hubState + 0xa0) = NULL;
    }
    GameHeapFree(g_hubState);
    g_hubState = NULL;
}
