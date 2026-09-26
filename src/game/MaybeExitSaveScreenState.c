#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/ActorManager.h"
#include "game/MaybeExitSaveScreenState.h"
#include "game/ConditionalHeapFree.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/AmbientSoundChannel.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"


/* Real 2-arg signature confirmed via this call site (called with (0,
 * 0)); not yet independently landed. */
/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); real name via symbols.txt, not yet
 * independently landed. */
/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x54 field); not yet independently landed. */
#include "game/fn_800BEF70.h"
/* Real call-site argument NOT confirmed - no explicit register load
 * precedes either of these 2 calls in retail's own disasm (see this
 * file's own top comment), so whatever value r3 happens to hold at each
 * site (ConditionalHeapFree's own return, unconfirmed) may just be
 * leftover, not a deliberate argument. Declared 0-arg here rather than
 * guessing a signature from a coincidental register value - same
 * functions game/MaybeExitSlideshowState.c calls, whose own comment
 * previously (wrongly) asserted a confirmed 1-arg `state` signature for
 * the identical reason; that file needs the same correction. */

/**
 * @note Address: 0x8009F5CC
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real exit handler: mutes the ambient
 * sound channel; conditionally releases the state's own +0x10 field
 * via FreeRecordHeapBuffers and its +0x54 field via fn_800BEF70;
 * conditionally frees the state's own +0x50 field via GameHeapFree
 * (clearing it); calls ConditionalHeapFree(state->0x1c) then
 * FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords() (both 0-arg); resets the actor manager;
 * frees the whole state blob via GameHeapFree; clears the state
 * pointer.
 */
void MaybeExitSaveScreenState(void) {
    SetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) g_saveSlotSelectState + 0x10) != NULL) {
        FreeRecordHeapBuffers(*(void **) ((u8 *) g_saveSlotSelectState + 0x10));
    }
    if (*(void **) ((u8 *) g_saveSlotSelectState + 0x54) != NULL) {
        fn_800BEF70(*(s32 **) ((u8 *) g_saveSlotSelectState + 0x54));
    }
    if (*(void **) ((u8 *) g_saveSlotSelectState + 0x50) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_saveSlotSelectState + 0x50));
        *(void **) ((u8 *) g_saveSlotSelectState + 0x50) = NULL;
    }
    ConditionalHeapFree(*(void **) ((u8 *) g_saveSlotSelectState + 0x1c));
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(g_saveSlotSelectState);
    g_saveSlotSelectState = NULL;
}
