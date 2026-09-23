#include <dolphin/types.h>
#include "game/ExitLoadingScreenState.h"
#include "game/GameSystem.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/game.h"

extern void *lbl_8029C098; /* the Loading-screen state's own private blob pointer, size 0x8 per symbols.txt (sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 and similar) */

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
    if (*(void **) ((u8 *) lbl_8029C098 + 0xa4) != NULL) {
        ReleasePadTriggerPopupRecord(*(void **) ((u8 *) lbl_8029C098 + 0xa4));
    }
    if (*(void **) ((u8 *) lbl_8029C098 + 0x9c) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C098 + 0x9c));
        *(void **) ((u8 *) lbl_8029C098 + 0x9c) = NULL;
    }
    if (*(void **) ((u8 *) lbl_8029C098 + 0xa0) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C098 + 0xa0));
        *(void **) ((u8 *) lbl_8029C098 + 0xa0) = NULL;
    }
    GameHeapFree(lbl_8029C098);
    lbl_8029C098 = NULL;
}
