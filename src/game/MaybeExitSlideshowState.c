#include <dolphin/types.h>
#include "game/MaybeInitSlideshowState.h"
#include "game/ActorManager.h"
#include "game/MaybeExitSlideshowState.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); not yet independently landed. */
/* Real 0-arg signature CONFIRMED (2026-09-11 correction, superseding
 * this comment's own earlier "1-arg, r3=state" guess): ground-truth
 * disasm shows the branch target for the guarding `if` lands directly
 * on `bl FreeAllWidgetRecords` with no register load anywhere before either
 * this call or the following `bl ReleaseAllPadTriggerPopupRecords` - genuinely 0-arg, not a
 * coincidental r3=state carryover from the preceding `stw`. Matches
 * game/MaybeExitSaveScreenState.c's own already-corrected declaration for
 * the same 2 functions. */

/**
 * @note Address: 0x80082CAC
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_SLIDESHOW (12)'s real exit handler: if the state's own
 * +0x10 field is non-NULL, releases it via ToggleRecordFlagAndTeardown and clears it;
 * unconditionally calls FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords() (both 0-arg);
 * resets the actor manager; frees the state's own +0x34 field via
 * GameHeapFree if non-NULL (clearing it); frees the whole state blob
 * via GameHeapFree if non-NULL; clears the state pointer.
 */
void MaybeExitSlideshowState(void) {
    if (*(void **) ((u8 *) g_slideshowState + 0x10) != NULL) {
        ToggleRecordFlagAndTeardown(*(void **) ((u8 *) g_slideshowState + 0x10));
        *(void **) ((u8 *) g_slideshowState + 0x10) = NULL;
    }
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    MaybeResetActorManager(g_actorManager);
    if (*(void **) ((u8 *) g_slideshowState + 0x34) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_slideshowState + 0x34));
        *(void **) ((u8 *) g_slideshowState + 0x34) = NULL;
    }
    if (g_slideshowState != NULL) {
        GameHeapFree(g_slideshowState);
    }
    g_slideshowState = NULL;
}
