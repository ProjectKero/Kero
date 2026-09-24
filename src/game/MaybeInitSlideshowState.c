#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/MaybeInitSlideshowState.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SaveSlotState.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/game.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/SetIndirectWord.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/Color4f.h"

extern u8 g_frameTimeNeedsReset;
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */
extern s32 lbl_8029BC5C; /* the slideshow's own DVD asset-table entry, forwarded to LoadDvdAssetEntry - sibling of lbl_8029BC60 used elsewhere */

/**
 * @note Address: 0x80082D30
 * @note Size: 0x19C
 * @note Match: 89.42% (fuzzy)
 *
 * Init handler for game state 12 (slideshow) - allocates+zeroes a
 * 0x38-byte context (GameHeapAlloc, stored to lbl_8029C108, freed by
 * game/MaybeExitSlideshowState.c's own MaybeExitSlideshowState above),
 * resets the actor manager/font atlases, unconditionally calls the same
 * 0-arg FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords pair that function's own exit path also
 * calls, forces synchronous DVD reads while loading the slideshow's own
 * asset via LoadDvdAssetEntry (registering up to 2 sub-images into the
 * message texture cache via MaybeFlushTextureCacheEntry if the
 * load succeeded), applies a sound-mode flag (from the current save
 * slot's own SaveSlotData.flags bit 1) via fn_8013FC14, sets up the
 * shared g_screenFadeOverlay fade-in (same SetScreenFadeOverlayThresholds
 * kind=1 {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * MaybeInitSoundTestState/MaybeInitHolePreviewState, this time with
 * e=1.0/f=0.5), and resets the ambient sound channel; finally marks a
 * global "slideshow active" byte.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; the DVD-asset blob's own +4/+8/+0xc field layout forwarded to
 * MaybeFlushTextureCacheEntry isn't independently understood (same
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

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    memset(blob, 0, 0x38);

    SetDvdReadMode(1);
    asset = (u8 *) LoadDvdAssetEntry(&lbl_8029BC5C, &assetSize);
    SetSyncDvdRead();

    if (asset != NULL) {
        u32 off1 = *(u32 *) (asset + 4);
        u32 off2 = *(u32 *) (asset + 8);
        u32 off3 = *(u32 *) (asset + 0xc);

        MaybeFlushTextureCacheEntry((u8 *) blob + 0x1c, asset + off1, off2 - off1, 0x430);
        MaybeFlushTextureCacheEntry((u8 *) blob + 0x28, asset + off2, off3 - off2, 0x430);
    }
    *(void **) ((u8 *) blob + 0x34) = asset;

    fn_8013FC14(&lbl_8029C068, ((SaveSlotData *) g_currentSaveSlot)->flags >> 1 & 1);

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 3);

    g_frameTimeNeedsReset = 1;
}
