#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/MaybeInitLoadingScreenState.h"
#include "game/GameHeap.h"
#include "game/HubTransition.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"

#include "game/LevelTransitionParams.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/InitSoundEngineState.h"
#include "game/FadeColors.h"

extern void *lbl_8029C098; /* the Loading-screen state's own private blob pointer, size 0x8 per symbols.txt, see game/ExitLoadingScreenState.c's own extern comment - this function's only write site */
extern f32 kHalf2; /* 0.5f - see game/HubTransitionUpdate.c's own extern comment */
extern u8 g_frameTimeNeedsReset;

/**
 * @note Address: 0x80025A30
 * @note Size: 0x130
 * @note Match: 94.61% (fuzzy)
 *
 * GAME_STATE_LOADING (0)'s real init handler - see game/GameStates.c's
 * own dispatch table. Clears g_levelTransitionParams entirely (the
 * results/podium-screen input data written by several other states'
 * exit handlers - see game/MaybeExitVsArenaState.c/game/
 * MaybeExitVsSetupState.c's own comments), resets the actor manager,
 * calls the 2 still-unclaimed 0-arg siblings FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords
 * (same pair game/MaybeExitSaveScreenState.c/game/MaybeExitSlideshowState.c
 * call), then MaybeInitSoundEngineState/ResetFontAtlases - the same
 * generic per-level-entry cleanup sequence game/MaybeInitGashaponState.c/
 * game/MaybeInitVsArenaState.c's own comments already document.
 *
 * Allocates a 0x500-byte state blob (GameHeapAlloc, zeroed) - this IS the
 * real HubItem (include/game/HubItem.h), confirmed via
 * game/HubTransitionUpdate.c's own identical GameHeapAlloc(0x500) callee
 * - and seeds its own byte 0 (HubItem.phase) to HUB_PHASE_ENTRY, the hub
 * dispatcher's real first phase (see include/game/HubTransition.h), then
 * stores it into lbl_8029C098 (this screen's own private blob pointer,
 * read by game/ExitLoadingScreenState.c but with a completely
 * different real struct shape/size accessed there - only a handful of
 * its 0x500 bytes are used by either landed function so far).
 *
 * Finishes by starting a full-screen fade from opaque to transparent black
 * on g_screenFadeOverlay (there is no loading progress bar), configuring
 * pad repeat, and setting g_frameTimeNeedsReset.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r30
 * (with a matching prologue save/restore) because it computes both
 * argument addresses before the copy; this compile computes `&colorEnd`
 * after it and uses a volatile register instead.
 */
void MaybeInitLoadingScreenState(void) {
    void *state;
    Color4f colorEnd;
    Color4f colorStart;

    memset(&g_levelTransitionParams, 0, 0xAC);
    MaybeResetActorManager(g_actorManager);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    MaybeInitSoundEngineState();
    ResetFontAtlases();

    state = GameHeapAlloc(0x500);
    memset(state, 0, 0x500);

    colorStart = kFadeColorOpaqueBlack;
    colorEnd = kFadeColorTransparentBlack;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, kHalf2, kHalf2);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    *(u8 *) state = HUB_PHASE_ENTRY;
    lbl_8029C098 = state;
    ConfigurePadRepeatState(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}
