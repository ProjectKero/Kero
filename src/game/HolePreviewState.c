#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/fn_800AD458.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/SaveSlotState.h"
#include "game/MaybeInitHolePreviewState.h"
#include "game/AmbientSoundChannel.h"

extern u8 g_screenFadeOverlay[0xA0];
extern u8 g_fadeState[0x40];
extern u8 g_stateAssetTable[0xD0];
extern void SetDvdReadMode(s32 mode);
extern void SetSyncDvdRead(void);
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/fn_8009EF48.c's own copy of this same extern */
extern void Thunk_800CC608(s32 unused); /* real void(void) (game/StereoMonoModeThunk.c) - this call site's own dead-r3 setup reproduced as a 1-arg local extern, same technique game/OptionsMenu.c's own copy of this extern already documents */
extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d); /* still-undecompiled, real role unconfirmed */

/**
 * @note Address: 0x800C6708
 * @note Size: 0x180
 *
 * Init handler for game state 19 (hole preview) - allocates+zeroes this
 * state's own 0x40-byte context (GameHeapAlloc, stored to lbl_8029C1A0,
 * freed by MaybeExitHolePreviewState below), resets actor manager/font
 * atlases, sets a computed float into its own +0x1c field, forces
 * synchronous DVD reads (SetDvdReadMode(1)/fn_800AD458(g_actorManager,
 * g_stateAssetTable+0xC8, 0, 0)/SetSyncDvdRead - same shared
 * per-state-entry DVD-load pattern game/MaybeInitVsArenaState.c's own
 * comment already documents), sets up the shared g_screenFadeOverlay
 * fade-in (same MaybeSetScreenFadeOverlayThresholds_6arg kind=1
 * {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * game/SoundTestState.c's own MaybeInitSoundTestState), then re-syncs
 * live audio to the current save slot's own saved settings
 * (Thunk_800CC608/MaybeSetBgmVolume/MaybeSetSeVolume from
 * g_currentSaveSlot's real SaveSlotData fields, matching game/
 * OptionsMenu.c's own "back button" resync) and resets the ambient
 * sound channel.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; fn_8012ED64's own real role is unconfirmed (kept opaque, same
 * class of gap this project already accepts for the sibling
 * MaybeInitSoundTestState) - not chased further.
 */
void MaybeInitHolePreviewState(void) {
    extern void *g_actorManager;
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
        s32 thresholdsA[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 thresholdsB[4] = {0, 0, 0, 0};
        MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, 1.0f, -1.4f);
    }

    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;

    saveSlot = (SaveSlotData *) g_currentSaveSlot;
    Thunk_800CC608(!(saveSlot->flags & 1));
    MaybeSetBgmVolume(saveSlot->bgmVolume);
    MaybeSetSeVolume(saveSlot->seVolume);

    MaybeSetAmbientSoundChannel(0, 3);
    fn_8012ED64(0x1f, 0xf, 8, 4);
}

/* Exit handler for game state 19 (hole preview). Real logic confirmed via
 * disasm; init/update not yet ported to real C. */
void MaybeExitHolePreviewState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* extern */

    extern s32 g_actorManager;

    extern void *lbl_8029C1A0;

    ClearPadSlotFlags(0x1FU);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A0);

    lbl_8029C1A0 = 0;

}
