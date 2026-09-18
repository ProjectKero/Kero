#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"
#include "game/fn_800AD458.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/SaveSlotState.h"
#include "game/MaybeInitHolePreviewState.h"
#include "game/AmbientSoundChannel.h"

#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/game.h"
#include "game/ConfigurePadRepeatState.h"
extern u8 g_stateAssetTable[0xD0];
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */
extern void ForwardZeroArgToSetSoundModeByte(s32 unused); /* real void(void) (game/StereoMonoModeThunk.c) - this call site's own dead-r3 setup reproduced as a 1-arg local extern, same technique game/OptionsMenu.c's own copy of this extern already documents */

/**
 * @note Address: 0x800C6708
 * @note Size: 0x180
 * @note Match: 83%
 *
 * Init handler for game state 19 (hole preview) - allocates+zeroes this
 * state's own 0x40-byte context (GameHeapAlloc, stored to lbl_8029C1A0,
 * freed by MaybeExitHolePreviewState below), resets actor manager/font
 * atlases, sets a computed float into its own +0x1c field, forces
 * synchronous DVD reads (SetDvdReadMode(1)/fn_800AD458(g_actorManager,
 * g_stateAssetTable+0xC8, 0, 0)/SetSyncDvdRead - same shared
 * per-state-entry DVD-load pattern game/MaybeInitVsArenaState.c's own
 * comment already documents), sets up the shared g_screenFadeOverlay
 * fade-in (same SetScreenFadeOverlayThresholds_6arg kind=1
 * {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * game/SoundTestState.c's own MaybeInitSoundTestState), then re-syncs
 * live audio to the current save slot's own saved settings
 * (ForwardZeroArgToSetSoundModeByte/MaybeSetBgmVolume/MaybeSetSeVolume from
 * g_currentSaveSlot's real SaveSlotData fields, matching game/
 * OptionsMenu.c's own "back button" resync) and resets the ambient
 * sound channel.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; ConfigurePadRepeatState's own real role is unconfirmed (kept opaque, same
 * class of gap this project already accepts for the sibling
 * MaybeInitSoundTestState) - not chased further.
 */
void MaybeInitHolePreviewState(void) {
    extern void *lbl_8029C1A0;
    extern void *g_currentSaveSlot;
    SaveSlotData *saveSlot;
    void *ctx = GameHeapAlloc(0x40);

    memset(ctx, 0, 0x40);
    lbl_8029C1A0 = ctx;
    *(f32 *) ((u8 *) ctx + 0x1c) = 4.0f;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    SetDvdReadMode(1);
    fn_800AD458(g_actorManager, g_stateAssetTable + 0xc8, 0, 0);
    SetSyncDvdRead();

    {
        s32 colorStart[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 colorEnd[4] = {0, 0, 0, 0};
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 1, colorStart, colorEnd, 1.0f, -1.4f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    saveSlot = (SaveSlotData *) g_currentSaveSlot;
    ForwardZeroArgToSetSoundModeByte(!(saveSlot->flags & 1));
    MaybeSetBgmVolume(saveSlot->bgmVolume);
    MaybeSetSeVolume(saveSlot->seVolume);

    SetAmbientSoundChannel(0, 3);
    ConfigurePadRepeatState(0x1f, 0xf, 8, 4);
}

/**
 * @note Address: 0x800C66CC
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Exit handler for game state 19 (hole preview): clears pad-slot 0x1F's
 * flags, resets the actor manager, then frees and clears this state's own
 * context (lbl_8029C1A0, allocated by MaybeInitHolePreviewState above).
 */
void MaybeExitHolePreviewState(void) {

    extern void *lbl_8029C1A0;

    ClearPadSlotFlags(0x1FU);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A0);

    lbl_8029C1A0 = 0;

}
