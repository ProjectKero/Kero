#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/AllocAndInitHeapRecordBlock.h"
#include "game/fn_800AD458.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/fn_800BB0F4.h"
#include "game/fn_800BAF34.h"
#include "game/MaybeAllocViewportState.h"
#include "game/sweep/fn_800BEC50.h"
#include "game/fn_800BEDD8.h"
#include "game/MaybeMarkSlotType2.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/AmbientSoundChannel.h"
#include "game/game.h"
#include "game/CardWorkerThread.h"

extern void *lbl_8029C168; /* the Save-screen state's own private blob pointer, see game/MaybeExitSaveScreenState.c's own extern comment */
extern s32 g_frameTimeNeedsReset;
extern s32 g_resetHandled; /* .sbss:0x8029C058, real name confirmed via symbols.txt - see game/GameBoot.c/game/MainLoop.c's own use */
extern void *g_stateAssetTable[]; /* see game/LevelState.c's own extern comment */
extern char *g_saveTexCatPath; /* "savetex.cat" - slot 7 of the 12-slot .sdata:0x8029BC50 texture-catalog
                                 * table, see game/HubTransitionEntry.c's own extern comment for the full
                                 * slot list and game/HubTransitionEntry.c's own g_titleCatPath (slot 2) for
                                 * the established naming convention. */

/* Real signature is the 4-register shape (entry/srcPtr/size/flags) - see
 * game/FlushMessageTextureCacheEntry.h's own comment and
 * game/HubTransitionEntry.c's identical local shadow. */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet */
extern s32 kSaveScreenFadeInColorStart[4]; /* {0,0,0,1.0f} - see game/sweep_data/sweep_data_80143640.c's own comment */
extern s32 kSaveScreenFadeInColorEnd[4]; /* {0,0,0,0} */
extern f32 lbl_8029EB38; /* SetScreenFadeOverlayThresholds's own trailing e/f args - real role not confirmed, see game/WaitAndFadeSaveScreenTransition.c's own use of the same lbl_8029EB38 */
extern f32 lbl_8029EB60;

extern void fn_800A132C(void *ctx); /* no shared header exists project-wide for this one yet - real role not
                                      * confirmed, called with state+0x8C. */
extern u8 lbl_80167B98[0x80]; /* real .data object, size 0x80, real role/layout not confirmed - +0x58 is
                                * passed as fn_800BEDD8's own void** 2nd arg below. */

/**
 * @note Address: 0x8009F668
 * @note Size: 0x2E8
 * @note Match: 94.81%
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real `init` handler - see
 * game/GameStates.c's own dispatch table. Allocates the state's own
 * 0x2E39E0-byte blob via `GameHeapAlloc`, zeroes its first 0x2DF9E0
 * bytes via `memset` (leaving the trailing ~0x4A00 bytes, including the
 * save-record scratch area `BuildOrRepairSaveRecord.c`/`ValidateSaveRecordMagicChecksum.c` already
 * established, uninitialized on purpose), and stores it into the
 * shared `lbl_8029C168` pointer. Runs the cluster's shared per-screen
 * setup (`MaybeResetActorManager`/`ResetFontAtlases`/2 confirmed-0-arg
 * calls `fn_800BB260`/`fn_800BC7EC`, also seen in
 * game/MaybeExitSaveScreenState.c), opens a sound-source handle into
 * `state->unk1C` via `AllocAndInitHeapRecordBlock(0x100)` (same allocator
 * game/WaitAndFadeSaveScreenTransition.c's cluster siblings use elsewhere), then
 * synchronously streams `savetex.cat` (`g_stateAssetTable[7]`'s own
 * neighboring `.sdata:0x8029BC50`-family texture-catalog slot, NOT
 * `g_stateAssetTable` itself - see kero_save_screen_bathroom_easter_egg
 * memory for the full trace of why `g_stateAssetTable[7]`'s own
 * `save.db` slot is computed here but passed to `fn_800AD458` which
 * provably never reads it) via `LoadDvdAssetEntry`, binding each of the
 * loaded sub-asset's own `[start,end)` byte ranges into a
 * `MessageTextureCacheEntry` at `state->unk20 + i*0xC` via
 * `MaybeFlushMessageTextureCacheEntry` (4-arg local shape, same
 * convention as game/HubTransitionEntry.c/game/ResultsState.c) and
 * stashing the raw loaded buffer into `state->unk50`
 * (`dvdAssetList`, same role as SaveSlotSelectState.dvdAssetList).
 *
 * Allocates the shared hint/message widget via `fn_800BB0F4(0x20, 0xE0,
 * 0x14, 8)` into `state->unk10`, and if that succeeds, sets up several
 * of its own fields (a masked `+0x20` flag, `+0x1C`/`+0x1D` bytes,
 * `+0x38` word) via the SAME literal shape `DrawSaveScreenTextCrawl.c`'s own
 * `state->unk3`-gated quad-scale block references, flushes it via
 * `fn_800BAF34`, bumps its own `+4` halfword by 0xA, and ORs its own
 * `+0x20` bit 0x4 (the SAME "message hidden" flag every sibling
 * dispatch handler in this cluster toggles).
 *
 * Sets `state->unk74` to `0x4000`, calls `MaybeStartCardWorkerThread(state->unk2DF9E0,
 * 0x1000, 0x12)` and `fn_800A132C(state->unk8C)` (both real roles not
 * confirmed), latches `state->unk6A` (the "initialized" flag,
 * matching SaveSlotSelectState.initialized's own role), and allocates
 * `state->unk54` (`frameCopyPendingPtr`) via `MaybeAllocViewportState`.
 * If that succeeds, initializes it via `fn_800BEC50(ptr, 0, 0, 0x280,
 * 0x1E0)` and conditionally marks it via `fn_800BEDD8`/
 * `MaybeMarkSlotType2` (both gated the same way
 * game/MaybeUpdateSaveScreenState.c's own tail already documents for
 * this exact field). Finally clears `actorManager->unk44->unk14` (the
 * actor's own internal 21-way sub-phase index `UpdateSaveScreenActorState.c` already
 * established) back to 0.
 *
 * Starts the fade-IN (opposite direction of `WaitAndFadeSaveScreenTransition.c`'s own
 * fade-OUT): `SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1,
 * kSaveScreenFadeInColorStart{0,0,0,1.0f}, kSaveScreenFadeInColorEnd
 * {0,0,0,0}, ...)`, sets `g_screenFadeOverlay.flags |= 1`, flushes it via
 * `SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1)`, clears `g_fadeState[0]`,
 * and calls `MaybeSetAmbientSoundChannel(0, 6)` (the save screen's own
 * ambient loop channel - same helper game/MaybeExitSaveScreenState.c's
 * own `MaybeSetAmbientSoundChannel(0, 0)` mutes on exit). Sets
 * `g_frameTimeNeedsReset` to 1.
 *
 * NonMatching: real logic 100% confirmed - every one of the 19 distinct
 * call/global targets this function references appears an equal,
 * matched number of times on both sides of tools/elfutil.py's own
 * rawdiff output (no missing/extra logic). Found and fixed 2 real bugs
 * during landing: the `SetDvdReadMode(1)`/`SetSyncDvdRead()` pair
 * around both DVD-load sections (missing from the first pass entirely -
 * see game/MaybeInitBottleCapState.c's own comment for the same
 * established idiom), and `state->unk10`'s own widget pointer being
 * cached into a register across 6 field-setup accesses instead of
 * re-read fresh at each site (same "don't cache" pattern already
 * documented for game/MaybeExitSaveScreenState.c/
 * game/MaybeShowSaveScreenMessage.c). Remaining 125 real word diffs are
 * register-allocation/scheduling ties (register role swaps in the
 * sub-asset copy loop, `actorManager`/`state` register assignment, and
 * the fade-color array copy's own interleave order) - not chased
 * further given the size of this function, same bar as this cluster's
 * other NonMatching landings.
 */
void MaybeInitSaveScreenState(void) {
    ActorManager *actorManager = g_actorManager;
    void *state;
    void *buffer;
    s32 sizeOut;

    g_resetHandled = 0;
    state = GameHeapAlloc(0x2E39E0);
    lbl_8029C168 = state;
    if (state != NULL) {
        void *actor;

        memset(state, 0, 0x2DF9E0);
        MaybeResetActorManager(actorManager);
        ResetFontAtlases();
        fn_800BB260();
        fn_800BC7EC();
        *(void **) ((u8 *) state + 0x1C) = AllocAndInitHeapRecordBlock(0x100);

        SetDvdReadMode(1);
        fn_800AD458(actorManager, &g_stateAssetTable[7], 0, 0);

        buffer = LoadDvdAssetEntry(&g_saveTexCatPath, &sizeOut);
        if (buffer != NULL) {
            u32 count = *(u32 *) buffer;
            u32 i;

            for (i = 0; i < count; i++) {
                u32 start = *(u32 *) ((u8 *) buffer + 4 + i * 4);
                u32 end = *(u32 *) ((u8 *) buffer + 8 + i * 4);

                MaybeFlushMessageTextureCacheEntry(
                    (u8 *) state + 0x20 + i * 0xC,
                    (u8 *) buffer + start,
                    end - start,
                    0x530);
            }
        }
        *(void **) ((u8 *) state + 0x50) = buffer;
        SetSyncDvdRead();

        *(void **) ((u8 *) state + 0x10) = (void *) fn_800BB0F4(0x20, 0xE0, 0x14, 8);
        if (*(void **) ((u8 *) state + 0x10) != NULL) {
            *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) &= ~0x2000;
            *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) |= 0x8400;
            *(u8 *) (*(u8 **) ((u8 *) state + 0x10) + 0x1C) = 0x14;
            *(u8 *) (*(u8 **) ((u8 *) state + 0x10) + 0x1D) = 0x10;
            *(s32 *) (*(u8 **) ((u8 *) state + 0x10) + 0x38) = 0xC8FF;
            fn_800BAF34(*(void **) ((u8 *) state + 0x10), 0xA, 0x16);
            *(s16 *) (*(u8 **) ((u8 *) state + 0x10) + 4) += 0xA;
            *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) |= 4;
        }

        *(s32 *) ((u8 *) state + 0x74) = 0x4000;
        MaybeStartCardWorkerThread((u8 *) state + 0x2DF9E0, 0x1000, 0x12);
        fn_800A132C((u8 *) state + 0x8C);
        *(u8 *) ((u8 *) state + 0x6A) = 1;

        *(void **) ((u8 *) state + 0x54) = MaybeAllocViewportState();
        if (*(void **) ((u8 *) state + 0x54) != NULL) {
            fn_800BEC50((s32 *) *(void **) ((u8 *) state + 0x54), 0, 0, 0x280, 0x1E0);
            SetDvdReadMode(1);
            if (fn_800BEDD8(*(void **) ((u8 *) state + 0x54),
                    (void **) (lbl_80167B98 + 0x58), 1, 1) != 0) {
                MaybeMarkSlotType2(*(void **) ((u8 *) state + 0x54));
            }
            SetSyncDvdRead();
        }

        actor = actorManager->eventRecords;
        *(s32 *) ((u8 *) actor + 0x14) = 0;
    }

    {
        s32 colorStart[4] __attribute__((aligned(16)));
        s32 colorEnd[4] __attribute__((aligned(16)));

        colorStart[0] = kSaveScreenFadeInColorStart[0];
        colorStart[1] = kSaveScreenFadeInColorStart[1];
        colorStart[2] = kSaveScreenFadeInColorStart[2];
        colorStart[3] = kSaveScreenFadeInColorStart[3];
        colorEnd[0] = kSaveScreenFadeInColorEnd[0];
        colorEnd[1] = kSaveScreenFadeInColorEnd[1];
        colorEnd[2] = kSaveScreenFadeInColorEnd[2];
        colorEnd[3] = kSaveScreenFadeInColorEnd[3];

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
            kSaveScreenFadeInColorEnd[2], kSaveScreenFadeInColorEnd[1], kSaveScreenFadeInColorEnd[0],
            kSaveScreenFadeInColorEnd, lbl_8029EB38, lbl_8029EB60);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    MaybeSetAmbientSoundChannel(0, 6);
    g_frameTimeNeedsReset = 1;
}
