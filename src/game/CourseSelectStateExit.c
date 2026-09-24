#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/CourseSelectState.h"
#include "game/AmbientSoundChannel.h"
#include "game/StopAmbientTrack.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C0A8; /* the real CourseSelectState blob pointer - shared slot with CharacterSelectState's own lbl_8029C0A8, see that state's own comment */

/**
 * @note Address: 0x80046F3C
 * @note Size: 0xD4
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_COURSE_SELECT (3)'s real teardown: frees 5 heap-allocated
 * per-planet-icon handles (state->iconSlots, offset 0x1FC), then runs
 * the shared help-overlay/DVD-asset/actor-manager teardown.
 */
void ExitCourseSelectState(void) {
    s32 i;
    CourseSelectState *state = (CourseSelectState *) lbl_8029C0A8;

    SetAmbientSoundChannel(0, 0);
    StopAmbientTrack(3);
    StopAmbientTrack(2);

    for (i = 0; i < 5; i++) {
        if (state->iconSlots[i].handle != NULL) {
            GameHeapFree(state->iconSlots[i].handle);
        }
        state->iconSlots[i].handle = NULL;
    }

    if (state->helpOverlayHandle != 0) {
        ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
    }
    if (state->dvdAssetEntry != NULL) {
        GameHeapFree(state->dvdAssetEntry);
        state->dvdAssetEntry = NULL;
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C0A8);
    lbl_8029C0A8 = NULL;
}
