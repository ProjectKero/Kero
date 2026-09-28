#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/Scene.h"
#include "game/ExitSaveScreenState.h"
#include "game/TypewriterText.h"
#include "game/ResetScene.h"
#include "game/GameHeap.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/AmbientSoundChannel.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/Movie.h"


/* Real 2-arg signature confirmed via this call site (called with (0,
 * 0)); not yet independently landed. */
/* Real 1-arg signature confirmed via this call site (called with the
 * state's widget); real name via symbols.txt, not yet
 * independently landed. */
/* Real call-site argument NOT confirmed - no explicit register load
 * precedes either of these 2 calls in retail's own disasm (see this
 * file's own top comment), so whatever value r3 happens to hold at each
 * site (DestroyTypewriterText's own return, unconfirmed) may just be
 * leftover, not a deliberate argument. Declared 0-arg here rather than
 * guessing a signature from a coincidental register value - same
 * functions game/ExitSlideshowState.c calls, whose own comment
 * previously (wrongly) asserted a confirmed 1-arg `state` signature for
 * the identical reason; that file needs the same correction. */

/**
 * @note Address: 0x8009F5CC
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real exit handler: mutes the ambient
 * sound channel; conditionally releases the state's widget
 * via FreeRecordHeapBuffers and its movie via DestroyMovie;
 * conditionally frees its dvdAssetList via GameHeapFree
 * (clearing it); calls DestroyTypewriterText(state->typewriter) then
 * FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords() (both 0-arg); resets the scene;
 * frees the whole state blob via GameHeapFree; clears the state
 * pointer.
 */
void ExitSaveScreenState(void) {
    SetAmbientSoundChannel(0, 0);
    if (g_saveSlotSelectState->widget != NULL) {
        FreeRecordHeapBuffers(g_saveSlotSelectState->widget);
    }
    if (g_saveSlotSelectState->movie != NULL) {
        DestroyMovie(g_saveSlotSelectState->movie);
    }
    if (g_saveSlotSelectState->dvdAssetList != NULL) {
        GameHeapFree(g_saveSlotSelectState->dvdAssetList);
        g_saveSlotSelectState->dvdAssetList = NULL;
    }
    DestroyTypewriterText(g_saveSlotSelectState->typewriter);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);
    GameHeapFree(g_saveSlotSelectState);
    g_saveSlotSelectState = NULL;
}
