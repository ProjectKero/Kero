#include <dolphin/types.h>
#include <string.h>
#include "game/MaybeInitSlideshowState.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SaveSlotState.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

extern void *g_actorManager;
extern u8 g_frameTimeNeedsReset;
extern u8 g_screenFadeOverlay[0xA0];
extern u8 g_fadeState[0x40];
extern void fn_800BB260(void); /* real void(void) - see game/MaybeExitSlideshowState.c's own extern comment for the confirmation history */
extern void fn_800BC7EC(void);
extern void SetDvdReadMode(s32 mode);
extern void SetSyncDvdRead(void);
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags); /* real 4-arg shape - see game/HubTransitionEntry.c's own local extern comment for why this differs from the shared 3-arg header */
extern void fn_8013FC14(s32 *arg0, s32 arg1); /* game/SetIndirectWord.c */
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/fn_8009EF48.c's own copy of this same extern */
extern s32 lbl_8029BC5C; /* the slideshow's own DVD asset-table entry, forwarded to LoadDvdAssetEntry - sibling of lbl_8029BC60 used elsewhere */

/**
 * @note Address: 0x80082D30
 * @note Size: 0x19C
 *
 * Init handler for game state 12 (slideshow) - allocates+zeroes a
 * 0x38-byte context (GameHeapAlloc, stored to lbl_8029C108, freed by
 * game/MaybeExitSlideshowState.c's own MaybeExitSlideshowState above),
 * resets the actor manager/font atlases, unconditionally calls the same
 * 0-arg fn_800BB260/fn_800BC7EC pair that function's own exit path also
 * calls, forces synchronous DVD reads while loading the slideshow's own
 * asset via LoadDvdAssetEntry (registering up to 2 sub-images into the
 * message texture cache via MaybeFlushMessageTextureCacheEntry if the
 * load succeeded), applies a sound-mode flag (from the current save
 * slot's own SaveSlotData.flags bit 1) via fn_8013FC14, sets up the
 * shared g_screenFadeOverlay fade-in (same MaybeSetScreenFadeOverlayThresholds_6arg
 * kind=1 {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * MaybeInitSoundTestState/MaybeInitHolePreviewState, this time with
 * e=1.0/f=0.5), and resets the ambient sound channel; finally marks a
 * global "slideshow active" byte.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; the DVD-asset blob's own +4/+8/+0xc field layout forwarded to
 * MaybeFlushMessageTextureCacheEntry isn't independently understood (same
 * class of opaque-cluster-internal gap this project already accepts
 * elsewhere) - not chased further.
 */
void MaybeInitSlideshowState(void) {
    extern void *lbl_8029C108;
    extern void *g_currentSaveSlot;
    extern s32 lbl_8029C068;
    void *blob = GameHeapAlloc(0x38);
    s32 assetSize;
    u8 *asset;

    lbl_8029C108 = blob;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    fn_800BB260();
    fn_800BC7EC();

    memset(blob, 0, 0x38);

    SetDvdReadMode(1);
    asset = (u8 *) LoadDvdAssetEntry(&lbl_8029BC5C, &assetSize);
    SetSyncDvdRead();

    if (asset != NULL) {
        u32 off1 = *(u32 *) (asset + 4);
        u32 off2 = *(u32 *) (asset + 8);
        u32 off3 = *(u32 *) (asset + 0xc);

        MaybeFlushMessageTextureCacheEntry((u8 *) blob + 0x1c, asset + off1, off2 - off1, 0x430);
        MaybeFlushMessageTextureCacheEntry((u8 *) blob + 0x28, asset + off2, off3 - off2, 0x430);
    }
    *(void **) ((u8 *) blob + 0x34) = asset;

    fn_8013FC14(&lbl_8029C068, ((SaveSlotData *) g_currentSaveSlot)->flags >> 1 & 1);

    {
        s32 thresholdsA[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 thresholdsB[4] = {0, 0, 0, 0};
        MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, 1.0f, 0.5f);
    }

    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;

    MaybeSetAmbientSoundChannel(0, 3);

    g_frameTimeNeedsReset = 1;
}
