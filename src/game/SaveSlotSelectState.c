#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/GameState.h"
#include "game/GameSettings.h"
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/AmbientSoundChannel.h"
#include "game/AdvanceGrowState.h"
#include "game/UpdateFadeState.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/MaybeResetActorManager.h"
#include "game/MTRandom.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/StoreDualSlotValue.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/fn_800BB0F4.h"
#include "game/fn_800BAF34.h"
#include "game/CardWorkerThread.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BC618.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_800BC998.h"
#include "game/fn_800BB594.h"
#include "game/fn_800BEF70.h"
#include "game/MaybeDrawColorFadeWidget.h"
#include "game/fn_8013F0F0.h"
#include "game/MaybeSetColorFadeWidgetThresholds.h"
#include "game/SetProgressBarWidgetMode.h"
#include "game/sweep/fn_800BA768.h"
#include "game/sweep_800BEC50.h"
#include "game/game.h"

extern s32 g_actorManager;
extern void *g_currentSaveSlot;
extern s16 g_gameStateIndex;
extern s16 g_nextGameStateIndex;
extern s8 g_frameTimeNeedsReset;
extern PadSlot *g_padStatus;
extern SaveSlotSelectState *lbl_8029C168;
extern void Thunk_800CC608(s32 unused);
/* Defined in game/SaveSlotSelectDraw.c (no shared header - declared there
 * as a plain global, taken by address/called only from this file). */
extern void MaybeDrawSaveSlotSelectScreen(SaveSlotSelectState *state);

/* .data:0x8016EFF0 - the 18-entry phase-handler dispatch table this file's
 * own MaybeUpdateSaveSlotSelectState indexes by `state->phase` (real 18
 * `void*` entries/callees already defined in game/sweep_data/
 * sweep_data_8016A5F8.c - see that file for the concrete function list).
 * Declared+cast here exactly like game/HubTransitionUpdate.c's own
 * `g_hubTransitionHandlers`/`HubPhaseHandler` pair, which this table's real
 * per-entry signature (confirmed via this file's own disasm - args/return
 * match exactly) mirrors. */
extern u8 lbl_8016EFF0[0x48];
typedef s32 (*SaveSlotSelectPhaseHandler)(void *item, PadSlot *pad, f32 elapsedSeconds);

extern u8 g_colorFadeWidget[0xA0]; /* shared progress-bar/growth widget, see game/AdvanceGrowState.c */
extern u8 g_fadeStateWidget[0x40]; /* shared fade-state widget - real symbol size is 0x40 (config/GKREB2/symbols.txt), not a lone byte; see game/ShopState.c's own comment for the undersized-extern SDA miscompile this avoids */

/* Per-language message-pointer-table base array (6 entries: JP/EN/ES/FR/
 * DE/IT), already declared this exact way by every sibling table-entry
 * handler (game/sweep/sweep_8009B638.c and siblings). Indexed here by
 * `MaybeGetLanguage()`, then by `state->messageKind - 1` (1-based) to reach
 * one localized message pointer - see include/game/SaveSlotSelectState.h's
 * own `messageKind` comment. */
extern void *lbl_80169B4C[6];

/* fn_800BA768's own real signature is `void fn_800BA768(void *widget)`
 * (include/game/sweep/fn_800BA768.h) - but its real compiled body's LAST
 * store is to `widget+0x2C`, leaving whatever value that store used in r3
 * at return, which THIS caller's very next instruction (a `bl` to
 * MaybeGetLanguage with no intervening r3 load) genuinely relies on being
 * left alone. Rather than fabricate a fake "return value", MaybeGetLanguage
 * is locally re-declared 0-arg here (matching the real
 * `s32 MaybeGetLanguage(s32 unused)` from include/game/GetLanguage.h, with
 * its own dead `unused` argument dropped) - same technique already used by
 * game/sweep/sweep_8009BF64.c for this exact fn_800BA768-then-MaybeGetLanguage
 * call pair. */
extern s32 MaybeGetLanguage(void);

/**
 * @note Address: 0x8009DA84
 * @note Size: 0x80
 *
 * Loads the save-slot-select screen's own small DVD sub-asset group via
 * LoadDvdAssetEntry(&lbl_8029BC68, &size) - a "LZ"-tagged blob whose own
 * header word is a sub-asset count, followed by a cumulative byte-offset
 * table (confirmed via disasm: each loop iteration reads TWO consecutive
 * table words as [start,end), 4 bytes apart - not a stride-0xC struct
 * array). For each of the `count` sub-assets, evicts/(re)binds one
 * `MessageTextureCacheEntry` at `ctx+0x20 + i*0xC` via
 * MaybeFlushMessageTextureCacheEntry, pointing it at that sub-asset's own
 * byte range inside the loaded blob. Finally stores the raw loaded-blob
 * pointer into `ctx->dvdAssetList` (+0x50) so MaybeExitSaveSlotSelectState
 * can free it later. Sole caller: MaybeInitSaveSlotSelectState below,
 * passed `&lbl_8029BC68` (a real but still-unclaimed 4-byte .sdata symbol -
 * likely a DVD asset-table id/format-string slot, same role
 * LoadDvdAssetEntry's own header documents for its `tableEntry` argument;
 * not independently confirmed here). `entry 0`'s own `boundIndex` (ctx+0x28)
 * is `state->bgTextureCacheIndex` - see that field's own header comment.
 *
 * NonMatching first-cut, ported via this project's m2c pipeline against
 * ground-truth disasm then hand-cleaned (m2c mis-guessed LoadDvdAssetEntry's
 * real 2-arg shape as 1-arg, dropping `tableEntry`). Retail keeps this a
 * real separate `bl fn_8009DA84`, not inlined into its sole caller -
 * `#pragma dont_inline` bracketed below (same technique as game/
 * LevelStateUpdateStrokePlay.c's own fn_8000623C) to stop MWCC's
 * `-inline auto` from auto-inlining this single-call-site `static` helper.
 *
 * Verified via tools/objdiff_check.py: 96.88% instruction match (32 real
 * instructions, 14 flagged) - EVERY flagged instruction is a plain
 * register-number DIFF_ARG_MISMATCH tie (identical mnemonic/relocation both
 * sides, e.g. r29 vs r31 throughout the loop), a genuine accepted
 * register-allocation tie-break, not chased further.
 */
#pragma dont_inline on
static void fn_8009DA84(void *tableEntry, void *ctx) {
    /* Real per-call-site 4-arg shape (entry, srcPtr, size, flags), same
     * class of locally-overridden signature as game/CourseSelectStateInit.c's
     * own extern (see that file's own comment) - the shared 3-arg
     * include/game/FlushMessageTextureCacheEntry.h declaration doesn't
     * match this call site. */
    extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

    s32 size;
    s32 *list = (s32 *) LoadDvdAssetEntry(tableEntry, &size);

    if (list != NULL) {
        s32 count = list[0];
        s32 *cursor = list;
        u8 *dst = (u8 *) ctx;
        s32 i;

        for (i = 0; i < count; i++) {
            s32 start = cursor[1];
            s32 end = cursor[2];

            MaybeFlushMessageTextureCacheEntry(dst + 0x20, (u8 *) list + start, end - start, 0x530);
            cursor += 1;
            dst += 0xC;
        }
    }
    M2C_FIELD(ctx, s32 **, 0x50) = list;
}
#pragma dont_inline reset

/**
 * @note Address: 0x8009D864
 * @note Size: 0x220
 *
 * `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE].init`
 * (include/game/GameState.h) - the real "PLAY WHICH GAME?"/"Delete a saved
 * game" 4-save-slot picker screen's init entry point. Takes NO real
 * arguments (confirmed via disasm: the dynamic-stack-alignment prologue
 * never reads r3/r4 before overwriting them), same convention as
 * MaybeInitShopState/InitLevelState.
 *
 * Allocates+zeroes a CONFIRMED 0x2E39E0-byte block (`lbl_8029C168`, the
 * real symbol this whole file's own SaveSlotSelectState struct describes -
 * this is far larger than the currently-modeled struct fields, most of it
 * almost certainly the trailing per-sub-asset MessageTextureCacheEntry[]
 * run fn_8009DA84 populates plus further decoded-texture scratch space not
 * named this pass), resets the actor manager and font atlases, opens a
 * fn_800BB0F4-allocated UI widget/"record" (real 4-arg `(6, 0xE0, 0x14, 8)`
 * shape, same allocator CharacterSelectState.widget uses) and configures it
 * via fn_800BAF34 (real 3-arg `(widget, 0xA, 0x16)` shape - m2c badly
 * over-guessed a 6-arg call here, picking up 3 unrelated leftover live
 * registers already consumed by earlier stores; the real header only takes
 * 2 s16 args besides the widget), switches to async DVD-read mode for its
 * own asset load (`SetDvdReadMode(1)`/`SetSyncDvdRead` - see game/
 * DvdReadMode.c's own extern comment for the confirmed polarity), loads the
 * screen's own small DVD sub-asset group via fn_8009DA84 above, and
 * finally configures the shared loading/progress-bar widget (`MaybeSetColorFadeWidgetThresholds`,
 * real 10-arg signature - game/MaybeSetColorFadeWidgetThresholds.h, same
 * thresholdsA/thresholdsB-copied-onto-the-stack shape as game/ShopState.c's
 * own MaybeInitShopState/game/HubTransitionAwaitSaveSlotSelectLoad.c) before
 * enabling ambient sound channel 3 and requesting a frame-time reset.
 *
 * `state->mode` (+0x60) is set here to `(g_gameStateIndex ==
 * GAME_STATE_SAVE_SLOT_DELETE)` - the real, disasm-confirmed evidence
 * behind include/game/SaveSlotSelectState.h's own top-comment writeup on
 * how ONE shared init/update/exit triple serves both the "pick a slot to
 * play" and "pick a slot to delete" entry points.
 *
 * NonMatching first-cut, ported via this project's m2c pipeline against
 * ground-truth disasm then hand-cleaned: fixed fn_800BAF34's bogus 6-arg
 * m2c guess (real 3-arg signature, include/game/fn_800BAF34.h), fixed
 * memset's dropped-first-argument m2c guess (real 3-arg
 * `memset(ctx, 0, 0x2DF9E0)`, not `memset(0, 0x2DF9E0)`), and reproduced
 * the real `MaybeSetColorFadeWidgetThresholds` 10-arg call shape (a=thresholdsB[2],
 * b=thresholdsB[1], c=thresholdsB[0], d=&thresholdsB - same pattern already
 * documented in game/HubTransitionAwaitSaveSlotSelectLoad.c's own top
 * comment) with real 16-byte-aligned stack locals for the dynamic-stack-
 * alignment prologue (same technique as game/ShopState.c's own
 * MaybeInitShopState), and stopped MWCC's `-inline auto` from inlining
 * fn_8009DA84 into this function (`#pragma dont_inline`, see that
 * function's own comment). Verified via tools/objdiff_check.py: 91.67%
 * instruction match (140 real instructions, 28 flagged - the large
 * majority plain register-number ties; one real remaining structural gap
 * is retail's `MaybeSetColorFadeWidgetThresholds` thresholdsA/thresholdsB argument-loading
 * sequence using a `lwzu`-chained addressing form for one array where this
 * compile uses individual immediate-offset loads for both - tried the
 * game/HubTransitionAwaitSaveSlotSelectLoad.c-style unrolled-straight-line
 * alternative, which regressed the object's own size by 4 bytes instead of
 * improving it, so kept as the interleaved `for` loop; not chased further
 * this pass). fn_800A132C/MaybeStartCardWorkerThread (a post-memset-boundary block init
 * and a small substruct init respectively) and the widget-setup block's
 * exact field roles are kept as raw offset casts, real layout not
 * independently confirmed.
 */
void MaybeInitSaveSlotSelectState(void) {
    extern void *fn_800A132C(void *arg0);
    extern s32 lbl_8014C840[4];
    extern s32 lbl_8014C850[4];
    extern u32 lbl_8029BC68;
    extern f32 lbl_8029EAF0; /* 1.0f */
    extern f32 lbl_8029EB04; /* 0.5f */

    s32 actorManager = g_actorManager;
    SaveSlotSelectState *ctx;

    g_currentSaveSlot = NULL;
    ctx = (SaveSlotSelectState *) GameHeapAlloc(0x2E39E0);
    lbl_8029C168 = ctx;

    if (ctx != NULL) {
        memset(ctx, 0, 0x2DF9E0);
        MaybeResetActorManager((void *) actorManager);
        ResetFontAtlases();
        fn_800BB260();
        fn_800BC7EC();
        SetDvdReadMode(1);
        fn_8009DA84(&lbl_8029BC68, ctx);
        SetSyncDvdRead();

        ctx->widget = (void *) fn_800BB0F4(6, 0xE0, 0x14, 8);
        if (ctx->widget != NULL) {
            /* Real disasm re-reads `ctx->widget` (+0x10) fresh from memory
             * before EACH of these field writes/the fn_800BAF34 call,
             * rather than caching it in one register across the whole
             * block - kept as repeated `ctx->widget` dereferences (not a
             * local) to match. */
            M2C_FIELD(ctx->widget, u16 *, 0x20) = (u16) (M2C_FIELD(ctx->widget, u16 *, 0x20) & ~0x2000);
            M2C_FIELD(ctx->widget, u16 *, 0x20) = (u16) (M2C_FIELD(ctx->widget, u16 *, 0x20) | 0x8400);
            M2C_FIELD(ctx->widget, s8 *, 0x1C) = 0x14;
            M2C_FIELD(ctx->widget, s8 *, 0x1D) = 0x10;
            M2C_FIELD(ctx->widget, s32 *, 0x38) = 0xC8FF;
            fn_800BAF34(ctx->widget, 0xA, 0x16);
            M2C_FIELD(ctx->widget, s16 *, 4) = (s16) (M2C_FIELD(ctx->widget, s16 *, 4) + 0xA);
            M2C_FIELD(ctx->widget, u16 *, 0x20) = (u16) (M2C_FIELD(ctx->widget, u16 *, 0x20) | 4);
        }

        M2C_FIELD(ctx, s32 *, 0x74) = 0x4000;
        MaybeStartCardWorkerThread((u8 *) ctx + 0x2DF9E0, 0x1000, 0x12);
        fn_800A132C((u8 *) ctx + 0x8C);
        ctx->initialized = 1;
        ctx->mode = (u8) (g_gameStateIndex == GAME_STATE_SAVE_SLOT_DELETE);
    }

    {
        s32 thresholdsA[4] __attribute__((aligned(16)));
        s32 thresholdsB[4] __attribute__((aligned(16)));
        s32 i;

        /* Retail's own copy loop uses a `lwzu`-chained addressing form for
         * one of the 2 arrays (confirmed via disasm) - tried an unrolled
         * straight-line version (matching game/
         * HubTransitionAwaitSaveSlotSelectLoad.c's own technique) but it
         * compiled to a real 4-byte SIZE regression here instead of an
         * improvement, so kept as the interleaved `for` loop (closer
         * overall - see this function's own top comment). */
        for (i = 0; i < 4; i++) {
            thresholdsA[i] = lbl_8014C840[i];
            thresholdsB[i] = lbl_8014C850[i];
        }

        MaybeSetColorFadeWidgetThresholds(g_colorFadeWidget, 1, thresholdsA, thresholdsB,
                    thresholdsB[2], thresholdsB[1], thresholdsB[0], thresholdsB,
                    lbl_8029EAF0, lbl_8029EB04);
    }
    g_colorFadeWidget[3] |= 1;
    fn_80140098(g_colorFadeWidget, 1);
    g_fadeStateWidget[0] = 0;
    MaybeSetAmbientSoundChannel(0, 3);
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8009D3E4
 * @note Size: 0x368
 *
 * `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE].update`
 * - the save-slot-select screen's real per-frame update. Real 1-arg
 * signature (`elapsedFrames`, same convention as MaybeUpdateShopState/
 * MaybeUpdateCourseSelectState).
 *
 * Advances `pulsePhase` once by real elapsed time (wraps past 37.699112 =
 * 12*pi, the same wrap constant HubItem's own scroll-phase idiom uses),
 * then runs an elapsed-frame catch-up loop (`elapsedFrames` iterations,
 * each also advancing the SEPARATE `bgScrollPhase` counter by 1, wrapping
 * at 0x780) that: re-polls the pad on every iteration but the first
 * (`g_padStatus = UpdatePadSystem(0)`, same "already polled once this real
 * frame outside the catch-up loop" idiom as game/HubTransitionUpdate.c's
 * own MaybeUpdateLoadingScreenState), dispatches through the shared
 * 18-entry `lbl_8016EFF0[state->phase]` phase-handler table (exact same
 * `handler(item, pad, delta) -> s32` shape/transition-on-changed-return
 * idiom as g_hubTransitionHandlers), refreshes the shared hint/message
 * widget whenever `messageKind` changes (fn_800BA768 + MaybeStoreDualSlotValue,
 * reading `lbl_80169B4C[MaybeGetLanguage()][messageKind-1]` - or hides it
 * via a flags-word bit when `messageKind` is 0), opens/closes a
 * SetupHubTransitionHintWidget-allocated help overlay gated on
 * `showHelpOverlay` (kind 1 if `mode==0` else kind 2 - the real evidence
 * behind SaveSlotSelectState.mode's own 2-icon-set/2-message-kind role),
 * re-rolls 2 independent decorative random timers (`randTimerA`/
 * `randTimerB`, each reloading to `180 + MTRandomSmall()%240` and a fresh
 * mod-3/mod-2 phase value on reaching 0), feeds the real pad trigger state
 * into 2 shared per-frame input-forwarding helpers
 * (fn_800BB594/fn_800BC998), and advances the shared grow/fade-state
 * widgets (`g_colorFadeWidget`/`g_fadeStateWidget`) when active. After the loop:
 * resets/reconfigures shared text render state, draws the whole screen
 * (`MaybeDrawSaveSlotSelectScreen`, game/SaveSlotSelectDraw.c), flushes the
 * grow/fade widgets' own pending draw calls (MaybeDrawColorFadeWidget/fn_8013F0F0, gated
 * on the SAME dirty byte the earlier per-iteration advance calls check -
 * `lbzu`-style "load flag, use its own post-increment address" idiom, same
 * pattern already documented in include/game/MaybeDrawColorFadeWidget.h), restores GX
 * render state and finishes the frame copy, and finally forwards
 * `frameCopyPendingPtr` to Thunk_800BEC64 when a copy is pending.
 *
 * NonMatching first-cut, ported via this project's m2c pipeline against
 * ground-truth disasm then hand-cleaned: fixed 3 real m2c call-arg
 * misattributions - fn_800B9B10's bogus 2nd argument (real 1-arg signature,
 * include/game/GetStride0xCArrayElementAddress.h - the 2nd "argument" m2c
 * picked up is really `SetupHubTransitionHintWidget`'s own literal `-1` 2nd
 * arg, loaded into r4 AFTER the fn_800B9B10 call), fn_800BA768's bogus
 * return-value-as-argument shape (real `void` return, include/game/
 * sweep/fn_800BA768.h - see this file's own MaybeGetLanguage extern
 * comment above for how retail's real "no r3 reload between these 2 calls"
 * shape is reproduced), and MaybeStoreDualSlotValue's bogus 4-arg guess
 * (real 2-arg signature, include/game/StoreDualSlotValue.h - the extra 2
 * "arguments" m2c picked up are leftover live registers from the language-
 * table lookup, never actually passed). Also found and fixed 1 real logic
 * bug during instruction-level verification (tools/objdiff_check.py): an
 * earlier pass of this file wrongly "corrected" the randTimerA/randPhaseA
 * block to share ONE MTRandomSmall() roll for both fields - ground-truth
 * disasm shows 2 SEPARATE `bl MTRandomSmall` calls there (matching the
 * already-correct randTimerB/randPhaseB shape below it), re-fixed back to
 * 2 independent rolls. Also moved the `handlers` (lbl_8016EFF0) base-address
 * computation from a top-of-function declaration down to immediately before
 * the loop, matching retail's real instruction placement (batched with
 * g_colorFadeWidget/g_fadeStateWidget's own base addresses there).
 *
 * Verified via tools/objdiff_check.py: 94.29% instruction match (224 real
 * instructions, 63 flagged). The large majority are plain register-number
 * DIFF_ARG_MISMATCH ties (e.g. r29 vs r30 throughout the loop body, same
 * mnemonic/relocation both sides). 4 genuine structural residuals remain,
 * none of them logic bugs (re-checked instruction-by-instruction, all
 * produce the SAME observable behavior via a different register/
 * instruction shape): (1) the `bgScrollPhase` increment-then-wrap sequence
 * reorders one reload relative to its own compare; (2) the language-index
 * computation (`lbl_80169B4C[lang]`) computes `lang*4` at the array-access
 * point instead of immediately after MaybeGetLanguage() returns, an extra
 * `mr` register copy retail doesn't have; (3) the `kind = mode==0 ? 1 : 2`
 * ternary compiles to a compare+select rather than retail's real
 * cntlzw/extrwi/neg/addi bit-trick, shifting a couple of registers around
 * the fn_800B9B10 call; (4) the tail `g_fadeStateWidget[0] != 0` check compiles
 * as a plain `lbz` here vs retail's `lbzu` (address-post-increment) form -
 * same documented addressing-mode class already flagged in include/game/
 * MaybeDrawColorFadeWidget.h. None chased further this pass. `lbl_8016EFF0`'s own 18
 * callees and the shared hint-widget's exact field roles remain
 * undecompiled/raw-offset, same honest-first-cut bar as game/
 * UpdateVsArenaSetupState.c.
 */
void MaybeUpdateSaveSlotSelectState(s32 elapsedFrames) {
    SaveSlotSelectPhaseHandler *handlers;
    SaveSlotSelectState *item = lbl_8029C168;
    s32 i;

    item->pulsePhase += (f32) elapsedFrames * (1.0f / 30.0f);
    if (item->pulsePhase > 37.699112f) {
        item->pulsePhase -= 37.699112f;
    }

    /* Real disasm computes this, g_colorFadeWidget's, and g_fadeStateWidget's own
     * base addresses together right here (immediately before the loop),
     * not at function entry - moved down from an earlier top-of-function
     * declaration to match (that placement pushed this load ahead of the
     * pulsePhase block instead). */
    handlers = (SaveSlotSelectPhaseHandler *) lbl_8016EFF0;

    for (i = 0; i < elapsedFrames; i++) {
        s32 result;
        u8 phase;

        item->bgScrollPhase += 1U;
        if (item->bgScrollPhase >= 0x780U) {
            item->bgScrollPhase = 0U;
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        phase = item->phase;
        result = handlers[phase](item, g_padStatus, 1.0f / 30.0f);
        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = (u8) result;
            item->subStep = 0;
            item->showHelpOverlay = 0;
        }

        if (item->messageKind != item->prevMessageKind) {
            fn_800BA768(item->widget);
            if (item->messageKind > 0) {
                s32 lang = MaybeGetLanguage();

                MaybeStoreDualSlotValue(item->widget,
                                         ((u32 *) lbl_80169B4C[lang])[item->messageKind - 1]);
                M2C_FIELD(item->widget, u16 *, 0x20) &= ~4;
            } else {
                M2C_FIELD(item->widget, u16 *, 0x20) |= 4;
            }
            item->prevMessageKind = (u8) item->messageKind;
        }

        if (item->showHelpOverlay != 0) {
            if (M2C_FIELD(item, void **, 0x18) == NULL) {
                s32 kind = (item->mode == 0) ? 1 : 2;
                s32 growAmount = fn_800B9B10(9);

                M2C_FIELD(item, void **, 0x18) = SetupHubTransitionHintWidget(kind, -1, (u32) growAmount);
            }
        } else if (M2C_FIELD(item, void **, 0x18) != NULL) {
            fn_800BC618(M2C_FIELD(item, void **, 0x18));
            M2C_FIELD(item, void **, 0x18) = NULL;
        }

        if (item->randTimerA == 0) {
            s32 roll = (s32) MTRandomSmall();
            s32 phaseRoll;

            item->randTimerA = (u16) (roll % 240 + 0xB4);
            /* Real disasm rolls a 2nd, INDEPENDENT MTRandomSmall() here for
             * randPhaseA (reduced via `% 3`) - confirmed via ground-truth
             * disasm (2 separate `bl MTRandomSmall`, not 1 reused result;
             * an earlier pass of this file wrongly "fixed" this into a
             * single shared roll based on a misreading, re-corrected back
             * to the real 2-call shape). Same 2-independent-rolls pattern
             * as randTimerB/randPhaseB below. */
            phaseRoll = (s32) MTRandomSmall();
            item->randPhaseA = (s8) (phaseRoll % 3);
        } else {
            item->randTimerA -= 1;
        }

        if (item->randTimerB == 0) {
            s32 roll = (s32) MTRandomSmall();
            s32 phaseRoll;

            item->randTimerB = (u16) (roll % 240 + 0xB4);
            /* 2nd independent MTRandomSmall() for randPhaseB, reduced via
             * `& 1` (not `% 2`) - matches retail's real
             * `clrlwi r0, r3, 31`. */
            phaseRoll = (s32) MTRandomSmall();
            item->randPhaseB = (s8) (phaseRoll & 1);
        } else {
            item->randTimerB -= 1;
        }

        fn_800BB594(g_padStatus->trg, 1.0f / 30.0f);
        fn_800BC998((s32) g_padStatus->trg, 1.0f / 30.0f);

        if (g_colorFadeWidget[0] != 0) {
            MaybeAdvanceGrowState(g_colorFadeWidget, 1.0f / 30.0f);
        }
        if (g_fadeStateWidget[0] != 0) {
            MaybeUpdateFadeState(g_fadeStateWidget, 1.0f / 30.0f);
        }
    }

    MaybeResetTextWindows();
    MaybeSetTextRenderState();
    MaybeDrawSaveSlotSelectScreen(item);
    fn_800BB32C();
    fn_800BC8B8();
    if (g_colorFadeWidget[0] != 0) {
        MaybeDrawColorFadeWidget(g_colorFadeWidget);
    }
    if (g_fadeStateWidget[0] != 0) {
        fn_8013F0F0();
    }
    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
    if (item->frameCopyPendingPtr != NULL) {
        Thunk_800BEC64(item->frameCopyPendingPtr);
    }
}

/**
 * @note Address: 0x8009D74C
 * @note Size: 0x118
 *
 * `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE].exit`
 * - takes NO real arguments (confirmed via disasm). When no real state
 * transition is pending (`g_nextGameStateIndex == 0`), just silences
 * ambient sound channel 0; otherwise pushes the active save slot's own
 * sound settings (+0x3E flags word / +0xB6 bgmVolume / +0xB7 seVolume /
 * +0xC8 controllerType - all real GameSettings-shaped fields, see include/
 * game/SaveSlotState.h) live via Thunk_800CC608/MaybeSetBgmVolume/
 * MaybeSetSeVolume and copies them into `g_gameSettings` (the SAME 4 fields
 * at the SAME 0x0/0x2/0x3/0x4 offsets GameSettings.h already models - a
 * direct confirmation of that struct's layout from an independent caller).
 * Then unconditionally tears down: `widget` (+0x10, via
 * FreeRecordHeapBuffers - NOT the generic fn_800BAFC4 teardown other
 * widgets use), the help-overlay handle (+0x18, fn_800BC618), the
 * `frameCopyPendingPtr` resource (+0x54, fn_800BEF70), `dvdAssetList`
 * (+0x50, plain GameHeapFree), the shared grow/fade-state widgets
 * (fn_800BB260/fn_800BC7EC - same pair MaybeInitSaveSlotSelectState opens
 * with), and finally the whole `lbl_8029C168` block itself.
 *
 * NonMatching first-cut, ported via this project's m2c pipeline against
 * ground-truth disasm then hand-cleaned: fixed FreeRecordHeapBuffers'
 * dropped-argument m2c guess (real 1-arg signature, include/game/
 * FreeRecordHeapBuffers.h) and GameHeapFree's dropped-argument m2c guess
 * for the `dvdAssetList` free.
 *
 * Verified via tools/objdiff_check.py: 86.64% instruction match (73 real
 * instructions, 13 flagged). One real structural gap, not a logic bug:
 * retail caches `lbl_8029C168` into a saved register (an extra
 * `stw r31, 0xc(r1)` in its own prologue) and reuses that ONE register for
 * all 4 of the `widget`/help-overlay-handle/`frameCopyPendingPtr`/
 * `dvdAssetList` field accesses in the teardown block below; this compile
 * instead reloads `lbl_8029C168` fresh via SDA before each access (the same
 * computed addresses/values either way - confirmed via full instruction-by-
 * instruction comparison, no DIFF_INSERT/DELETE beyond this one caching
 * choice). A genuine register-allocation-strategy residual, not chased
 * further this pass.
 */
void MaybeExitSaveSlotSelectState(void) {
    SaveSlotSelectState *item = lbl_8029C168;

    if (g_nextGameStateIndex == 0) {
        MaybeSetAmbientSoundChannel(0, 0);
    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0xB6) != 0) {
        /* Real disasm re-reads every one of these 4 fields fresh a 2nd time
         * below for the g_gameSettings copy, rather than reusing the values
         * already loaded for Thunk_800CC608/MaybeSetBgmVolume/
         * MaybeSetSeVolume - kept as literal re-reads (not cached locals)
         * to match. */
        Thunk_800CC608((M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) & 1) ^ 1);
        MaybeSetBgmVolume(M2C_FIELD(g_currentSaveSlot, u8 *, 0xB6));
        MaybeSetSeVolume(M2C_FIELD(g_currentSaveSlot, u8 *, 0xB7));
        MaybeSetAmbientSoundChannel(0, 3);
        g_gameSettings.soundModeOffset = M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E);
        g_gameSettings.bgmVolume = M2C_FIELD(g_currentSaveSlot, u8 *, 0xB6);
        g_gameSettings.seVolume = M2C_FIELD(g_currentSaveSlot, u8 *, 0xB7);
        g_gameSettings.controllerType = M2C_FIELD(g_currentSaveSlot, u8 *, 0xC8);
    }

    if (item->widget != NULL) {
        FreeRecordHeapBuffers(item->widget);
    }
    if (M2C_FIELD(item, void **, 0x18) != NULL) {
        fn_800BC618(M2C_FIELD(item, void **, 0x18));
    }
    if (item->frameCopyPendingPtr != NULL) {
        fn_800BEF70(item->frameCopyPendingPtr);
    }
    if (item->dvdAssetList != NULL) {
        GameHeapFree(item->dvdAssetList);
        item->dvdAssetList = NULL;
    }

    fn_800BB260();
    fn_800BC7EC();
    GameHeapFree(lbl_8029C168);
    lbl_8029C168 = NULL;
}
