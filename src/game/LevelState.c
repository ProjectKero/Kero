#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/Message.h"
#include "game/SaveSlotState.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/ScaleRecord.h"
#include "game/AllocScaleRecord.h"
#include "game/MaybeResetActorManager.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/SetTaskManagerSlot.h"

/* fn_800A0C2C/fn_800A0BF0 are now IDENTIFIED (game/WorkerThread.c:
 * MaybeCreateWorkerThread/MaybeResumeWorkerThread) - real signatures are
 * `void *MaybeCreateWorkerThread(s32 arg)` and
 * `s32 MaybeResumeWorkerThread(void *ctx)`, declared via the real shared
 * game/WorkerThread.h header (included above) rather than a local extern.
 * SetDvdReadMode/SetSyncDvdRead are likewise declared via game/game.h
 * (also included above) rather than local externs. */
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"

/* CONFIRMED via direct DOL byte read (.data:0x80167518, 7 consecutive
 * big-endian u32 words): {0x8014395c, 0x8014396c, 0x8014397c, 0x8014398c,
 * 0x8014399c, 0x0, 0x801439ac} - 6 real pointers into the same
 * 0x80143xxx code/data region as kFadeColorBlackOpaque/kFadeColorBlackTransparent's fade colors, plus
 * one NULL slot (index 5). g_stateAssetTable (g_stateAssetTable, read the same
 * way) is ALSO an array of pointers into that same address range - so
 * this is structurally the SAME kind of pointer table as its immediate
 * predecessor, just a smaller 7-entry extension covering the special-case
 * courses (0x1C/0x1D) plus one fallback slot (index 6), not a plain s32
 * value table. Real per-entry MEANING (what each pointer's target struct
 * represents) still isn't independently confirmed - LoadDvdAssetEntry
 * (was fn_800A1044) itself never dereferences the pointer it's given
 * directly; it just forwards it unread to OpenAndReadDvdAudioStream as that function's
 * own `desc` argument (which DOES dereference it, one level down, to
 * build a filename - see game/LoadDvdAssetEntry.c and game/OpenAndReadDvdAudioStream.c),
 * so this table's own per-entry layout still isn't pinned down by this
 * call alone. */
extern s32 lbl_80167518[7];
extern s32 g_textClearColor;
extern s8 g_frameTimeNeedsReset;
extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8DC;

/**
 * @note Address: 0x8000D284
 * @note Size: 0x240
 * @note Match: 99.69% (fuzzy)
 *
 * Game state 2 (Champion mode)'s `init`: resets per-level state, allocates
 * and zeroes the 0x86B0-byte `g_levelData` blob, copies the course index
 * and exit reason out of `g_levelTransitionParams`, and allocates the
 * course's scale record. `ctx[0]` becomes 8 (stream the selected course's
 * archive) or 9 (load the fallback archive `lbl_80167518[6]`); case 8 maps
 * the course index to a `lbl_80167518` entry (0x1C -> 4, 0x1D -> 0, else
 * (course-8)/4) and falls through to case 9 if that load fails. Course
 * 0x1D is the tutorial ("tutorial%s.db", only entered via
 * OpStartChampionOrStrokePlayPreset); 0x1C's `g_stateAssetTable` slot is
 * NULL. Finishes by starting the worker thread and a fade-in from opaque
 * black on g_screenFadeOverlay.
 *
 * Remaining gap: the tail after SetScreenFadeOverlayThresholds picks
 * r3/r4/r5 in a different order around the `g_textClearColor` store.
 */
void InitLevelState(void) {
    u8 *ctx;
    s32 courseIndex;
    s32 tableIndex;
    s32 sp10;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    MaybeResetActorManager(g_actorManager);
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (ctx[0x85F1] == 1 && *(u8 *) ((u8 *) g_currentSaveSlot + 0x41) == 0) {
        ctx[0] = 8;
    } else {
        ctx[0] = 9;
    }

    SetDvdReadMode(1);

    switch (ctx[0]) {
    case 8:
        /* Real disasm re-reads g_levelData fresh here rather than reusing
         * the local `ctx` - the "don't cache a nested pointer field" tell
         * recurring elsewhere in this project. */
        courseIndex = ((u8 *) g_levelData)[0x85F0];
        switch (courseIndex) {
        case 0x1C:
            tableIndex = 4;
            break;
        case 0x1D:
            tableIndex = 0;
            break;
        default:
            tableIndex = (courseIndex - 8) / 4;
            break;
        }

        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[tableIndex], &sp10);
        if (*(u32 *) (ctx + 0x5F0) != 0) {
            break;
        }
        ctx[0] = 9;
        /* fallthrough */
    case 9:
        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[6], &sp10);
        break;
    }

    SetSyncDvdRead();
    *(s32 *) (ctx + 0x2B8) = (s32) MaybeCreateWorkerThread((s32) ctx);
    MaybeResumeWorkerThread(ctx);

    colorStart.c = kFadeColorBlackOpaque;
    colorEnd.c = kFadeColorBlackTransparent;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, lbl_8029C8DC, lbl_8029C8C8);

    g_textClearColor = 0;
    g_screenFadeOverlay.flags |= 1;
    g_frameTimeNeedsReset = 1;
}
