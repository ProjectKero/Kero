#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"
#include "game/LanguageMenu.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/GameBoot.h"
#include "game/AmbientSoundChannel_2.h"
#include "game/DrawBootSplashBackground.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/InitMusicStreamStateThunk.h"
#include "game/UpdateCardBootLoad.h"
#include "game/InitResourceSlotTable.h"
#include "game/SetGameLanguage.h"
#include "game/GetLanguage.h"
#include "game/StartBootFinalLoadFade.h"
#include "game/StartBootSplashExitFade.h"
#include "game/StopCardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/ResetResourceRecordManager.h"
#include "game/ResetPadTriggerRecordManager.h"
#include "game/SongBank.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/MessageTextureCacheEntry.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;
/* real global pad-state cache, mirrored right after every UpdatePadSystem
 * call - see game/MainLoop.c's own `g_padStatus = padStatus;` for the
 * confirmed twin pattern this one follows. */
extern PadSlot* g_padStatus;

/* Real interactive language-select menu (found via user recollection that
 * one exists right after the boot splash, before the main menu) - a 2-way
 * D-pad toggle between exactly 2 packed byte codes in g_languageSelectCodes
 * (.sdata2:0x8029CBC8), with a confirm button and a smooth highlight-scale
 * animation between the 2 choices (shared animation-target constants
 * g_menuCursorScaleMax/g_menuCursorScaleMin - the same ones UpdateMainMenuState's own
 * highlight animation uses). Confirmed via full m2c decompile: on first
 * call (state 0) seeds the cursor from g_languageSelectCodes[g_gameSettings.language]
 * (the same byte MaybeHubTransitionFirstBoot, game/HubTransition.c, also
 * touches - the two subsystems coordinate through it) and advances to
 * state 1 (the interactive toggle loop); returns 0 while running, 1 once
 * confirmed (state 2). Runs once here in the boot sequence's own case 3,
 * and again later via g_hubTransitionHandlers' phase 8
 * (MaybeUpdateLanguageSettingScreen) - confirmed via its own disasm to
 * embed ANOTHER UpdateLanguageSelectMenu instance, and on confirm map the
 * 0/1 cursor through g_optionsLanguageCodes (a separate 2-byte table from
 * g_languageSelectCodes) into the real active-language byte
 * (g_gameSettings.language, falls back to 1 if the mapped value isn't 1 or 2),
 * applying it via the already-confirmed MaybeSetLanguageStringTables, then
 * showing a brief "applying" transition before returning to phase 7. So
 * the same interactive widget IS genuinely reused somewhere beyond the
 * one-time boot prompt - but NOT confirmed to be the real Options menu:
 * the user checked the actual retail Options screen (Sound/BGM/SE/
 * Vibration/Controller Type) and found no path back to a language picker
 * from it. This phase's real trigger is still unconfirmed - could be
 * region-specific, debug-only, or reached through some other screen not
 * yet found. Named descriptively based on confirmed BEHAVIOR only, not a
 * confirmed reachability claim. See game/LanguageMenu.h for
 * UpdateLanguageSelectMenu's real declaration. */
 /* formerly fn_8014003C, now landed - game/AdvanceGrowState.c */

/* Real shared fade-overlay struct - see include/game/ScreenFadeOverlay.h
 * for the full confirmed field map (kind/easingType/elapsed/duration/etc). */

/* Real "suppress in-game text/pad rendering, per-state update, and normal
 * VI frame-swap" guard flag (named g_frameUpdateSuspended - see
 * game/MainLoop.c's own comment for the full cross-file confirmation) -
 * same global game/MainLoop.c's own `if (g_frameUpdateSuspended == 0)`
 * checks (confirmed via relocation ground truth: this file's own 2 guard
 * checks resolve to g_frameUpdateSuspended, NOT lbl_8029C068 - a real bug,
 * conflating it with the unrelated global below, that raw_bytes_match's
 * relocation-aware diff caught after a naive mnemonic-only diff missed it
 * entirely). */
extern s32 g_frameUpdateSuspended;
/* Real per-loading-stage-machine result cache for InitPadRumbleChannelTable - a genuinely
 * separate global from g_frameUpdateSuspended above, confirmed via the same
 * relocation ground truth (only case 8's store resolves here). */
extern s32 lbl_8029C068;
/* CONFIRMED via direct DOL byte read (.sdata2:0x8029C8A0, u16 = 0x0102):
 * a packed {1, 2} byte pair, the same "2 packed byte codes" shape as
 * g_languageSelectCodes (see UpdateLanguageSelectMenu's own comment) but a
 * SEPARATE compile-time copy at a different address, genuinely a "confirm"
 * MESSAGE ID for each language choice (message #1 vs #2, passed straight
 * into SetGameLanguage(u8 messageId)), not a language code itself. Typed
 * here as a 2-element array wrapped in a struct (LanguageConfirmMessageIdPair)
 * rather than a bare `u16`: retail copies this global into the local
 * `languageCode` with a single 16-bit `lhz`/`sth` pair (confirmed via
 * disasm) - a plain `u8[2]` local can't reproduce that (arrays aren't
 * assignable in C, forcing a real `memcpy` call retail never makes,
 * confirmed by testing it: fuzzy match 98.86% -> 95.77%), but a struct
 * wrapping the array IS assignable via `=` and compiles to the same single
 * lhz/sth pair as a bare u16 would - while still exposing a real indexable
 * `.codes[cursor]` array field at the read site below, instead of a
 * `*((u8*)&languageCode + cursor)` pointer-cast reinterpretation. */
typedef struct { u8 codes[2]; } LanguageConfirmMessageIdPair;
extern LanguageConfirmMessageIdPair g_bootLanguageConfirmMessageIds;
extern f32 kBootProgressAccumInit;    /* CONFIRMED = 0.0 via DOL byte read (.sdata2:0x8029C8A4) - initial value for elapsedAccum, the stage-0 splash hold-timer accumulator */
extern f32 kVsyncTicksPerSecond;      /* CONFIRMED = 60.0 via DOL byte read (.sdata2:0x8029C8A8) - divides a VI-retrace-tick delta into elapsedSeconds (NTSC 60Hz), matching this project's own g_lastRetraceCount frame-pacing model */
extern f32 kTextClearDepthScale;              /* CONFIRMED = 1.0 via DOL byte read (.sdata2:0x8029C8AC) - passed as MaybeSetCopyClearParams's 2nd (f32 b) argument, confirmed via game/RenderPipelineState.c's own MaybeSetCopyClearParams body to be a depth-clear scale (multiplied by lbl_8029FDF4 to produce g_renderState.clearZValue); 1.0 = full/far-plane depth clear at every call site in this file and game/MainLoop.c */
extern f32 kBootSplashHoldSeconds;    /* CONFIRMED = 1.5 via DOL byte read (.sdata2:0x8029C8B0) - stage-0's own completion threshold (elapsedAccum accumulates real elapsedSeconds each frame; stage 0 ends once it exceeds this) */
extern f32 kBootFadeInDurationSeconds; /* CONFIRMED = 3.0 via DOL byte read (.sdata2:0x8029C8B4) - divides elapsedSeconds before feeding AdvanceScreenFadeOverlay/g_screenFadeOverlay's own elapsed/duration timer in stage 2 - the SAME fade-in overlay StartBootSplashExitFade started in stage 1, so this is that fade's own 3-second duration, not an independent progress bar */

/* Real game boot/loading state machine, called once from MainLoop before its
 * own real per-frame loop starts. Allocates the game heap (8MB) and a second
 * ~3MB cardState blob, then runs an 11-stage switch (0-10) once per real
 * frame, advancing to the next stage only when each stage's own real
 * completion condition is met (a timer for stage 0, an elapsed-vs-target
 * progress compare via AdvanceScreenFadeOverlay/g_screenFadeOverlay for stages 2 and 10, the
 * real interactive language-select menu - see UpdateLanguageSelectMenu's
 * own comment - for stage 3, which only runs on the very first boot: this
 * is the ONE-TIME, non-state-machine "language menu right after the boot
 * splash" the user remembers, confirmed by disasm; it is NOT anywhere in
 * the reusable g_gameStates machine, which is why earlier searches through
 * that table (see game/LogoState.c / game/HubTransition.c's own comments)
 * never found it). All 11 stages now have real names and confirmed
 * behavior - see include/game/GameBoot.h's own BootStage enum.
 *
 * `cardState`'s own confirmed sub-layout (0x2E39A0 bytes total; the first
 * 0x28 bytes are now a real `BootCardState` below, the rest stays raw
 * offset-cast bytes since nothing past +0x28 is small/fixed enough to
 * usefully name as struct fields - see the CardFileRecord/CARDMemoryCard/
 * worker-stack regions listed below):
 *   +0x00 u8  started      - set by game/UpdateCardBootLoad.c's own phase 0
 *   +0x01 u8  phase        - UpdateCardBootLoad's own sub-state cursor, 0-5
 *   +0x02 u8  cardMounted
 *   +0x03 u8  saveLoaded   - gates the language-byte read below
 *   +0x04 u8  done
 *   +0x08 s32 recordCount
 *   +0x0C      LanguageMenuState languageMenu (0x1C bytes, see
 *              game/LanguageMenu.h)
 *   +0xC0      CardFileRecord[127] - the scanned card directory (game/
 *              CardFileRecordScan.c), immediately followed by:
 *   +0x2D4580  CARDMemoryCard workArea (CARD_WORKAREA_SIZE = 0xA000)
 *   +0x2DF580  u8[0x1000] - the card worker thread's own stack
 *   +0x2DF9A0  a found RibbitKing save file's own read destination
 *              (inside the worker thread's stack region above - see
 *              game/UpdateCardBootLoad.c's own top comment)
 *   +0x2E31F0  that same loaded save file's own persisted
 *              language-preference byte (0x3850 bytes into the read
 *              data) - read here and applied via SetGameLanguage once
 *              `cardSaveLoaded` confirms a save was actually found. NOT
 *              an arbitrary offset into an unstructured blob: fully
 *              reconciled against a real, named save-file format (see
 *              include/game/SaveSlotState.h) via 2 independent reference
 *              points: game/fn_8009E46C.c/game/sweep/sweep_8009C960.c both
 *              confirm their own analogous ~3MB card-scan buffers hold a
 *              verbatim copy of the real `g_saveDataBuffer` global (0x4-byte
 *              CRC32 checksum, then a 0x414-byte payload whose own +0x10 is
 *              confirmed - fn_8009E46C.c - to be this exact active-language
 *              byte) at a shared absolute `+0x2E3220` (checksum) /
 *              `+0x2E3224` (payload) offset. THIS file's own buffer uses the
 *              identical template, just shifted by a confirmed flat -0x40:
 *              sweep_8009C960.c's own analogous RibbitKing-file read
 *              destination is `arg0+0x2DF9E0`, exactly 0x40 bytes LATER
 *              than this file's own `+0x2DF9A0` (both land inside the same
 *              worker-thread stack region, just at different sub-offsets) -
 *              every downstream offset shifts by that same 0x40, so
 *              `+0x2E3230` (the other files' own language-byte position,
 *              0x2E3220 + 0x10) - 0x40 = `+0x2E31F0`, an EXACT match to
 *              this file's own confirmed read site. Gap fully closed, not
 *              just plausible.
 * All bytes not listed above (including most of the space between
 * +0x28 and +0xC0, and after +0x2E31F1) are never read or written by
 * this file and remain unconfirmed.
 *
 * UPDATED: was missing -use_lmw_stmw on (fixed - now cflags_base default
 * project-wide, closes a whole-function register-cascade this caused).
 * Also found and fixed several real bugs along the way:
 * - FlushTextRingSegment1(languageMenuTextureCache)/FlushTextRingSegment2(splashTextureCache) were called with
 *   zero args, but retail's disasm shows both real bodies (game/Message.c)
 *   still get languageMenuTextureCache/splashTextureCache passed as dead arguments at this - their ONLY -
 *   call site project-wide. Since there's no other caller to conflict
 *   with, game/Message.h's own declarations now take a real (ignored)
 *   `void *unused` parameter matching this call site exactly, rather than
 *   keeping a `void(void)` header declaration plus a function-local
 *   shadowing extern here just to reconcile the mismatch.
 * - MaybeSetCopyClearParams(3, 0, kTextClearDepthScale) had its 2nd/3rd arguments
 *   SWAPPED versus the real signature `(u32 clearMode, f32 b, s32 c)` (see
 *   game/RenderPipelineState.h) - this forced an unwanted float<->int
 *   conversion (fctiwz+stfd+lwz) that retail doesn't have; fixed to
 *   MaybeSetCopyClearParams(3, kTextClearDepthScale, 0), matching every other call site
 *   of this function project-wide (game/MainLoop.c, src/main.c,
 *   game/DiscErrorMessage.c).
 * - This file's two `if (X == 0)` render-suppression guards, and the case-2
 *   `>=`-vs-`<` completion check's C shape (rewritten from an early
 *   `if (<) break;` to a wrapping `if (>=) { ... }`, matching case 10's
 *   already-correct shape and eliminating a redundant double bounds-check
 *   the compiler otherwise emitted for the switch).
 * - The guard checks were conflated with an unrelated global: confirmed via
 *   relocation ground truth (raw_bytes_match, not the mnemonic-only diff
 *   that missed this) that they resolve to g_frameUpdateSuspended - the same global
 *   game/MainLoop.c's own identical guard uses - not lbl_8029C068, which is
 *   a genuinely separate InitPadRumbleChannelTable result cache only case 8 touches.
 * - `cardState->languageMenu.cursor` is a real signed (s8) sentinel reset
 *   to -1, not an unsigned 0xFF - confirmed via retail's `li r0,-1`
 *   (0xFFFF-immediate) vs the wrong-typed write's `li r0,0xFF`
 *   byte-for-byte difference at the reset site, plus a matching `extsb`
 *   at the later read site.
 * - `elapsedSeconds`'s u32-retrace-count difference needs an explicit
 *   `(s32)` cast before the `(f32)` cast - confirmed by retail's `xoris`
 *   sign-flip step in its u32-to-double magic-constant conversion, which a
 *   bare unsigned conversion doesn't emit; matches the already-confirmed
 *   `s32 elapsed` typing of the identical retrace-diff idiom in
 *   game/MainLoop.c.
 *
 * These fixes took raw_bytes_match from 206 raw diffs (1092 vs retail's
 * 1084 bytes) down to 71 raw diffs at the CORRECT 1084 byte size - stmw/lmw
 * now save/restore the exact same r25-r31 range retail does (was r24-r31,
 * one register too many).
 *
 * UPDATED (decomp-permuter, fresh genetic-mode pass): moving `tableOffset`'s
 * own declaration to the TOP of the locals list (before `saveBlob`) took
 * fuzzy match 97.58% -> 97.88%, real object rebuild confirmed (not just the
 * standalone permuter score - relocations differ between the two, so this
 * was cross-checked via a real `ninja build/GKREB2/report.json` + register-
 * range sanity check on the linked .o). This is a DIFFERENT declaration
 * than the one point 1 below already ruled out (that testing only tried
 * repositioning `cardState`'s own declaration, never `tableOffset`'s) - so
 * the "not sensitive to declaration order" conclusion below is now known to
 * be narrower than originally stated: true for `cardState`, not for
 * `tableOffset`. The same permuter pass's genetic mode also produced a
 * higher-scoring but INVALID candidate (aliased `cardState` into a new local
 * across the whole switch body) that silently regressed stmw/lmw back to
 * the wrong r24-r31 range - confirmed broken by direct register-range
 * inspection of the standalone-compiled candidate, not landed.
 *
 * UPDATED (decomp-permuter, genetic-mode pass, 2026-09-13): moving `done`'s
 * own declaration up next to `saveBlob` (ahead of `cardState`), combined
 * with swapping the initial `tableOffset = BOOT_STAGE_SPLASH;` /
 * `g_resetInProgress = 0;` statement order, took fuzzy match 97.88% ->
 * 98.86% and raw_bytes_match from 55 real differences down to 22 (real
 * object rebuild confirmed via `ninja build/GKREB2/report.json` +
 * `elfutil.diff_symbol(..., full=True)`, not just the standalone permuter
 * score). This is the SAME statement swap an earlier non-genetic run tried
 * alone (see the rejected-595 note this replaces) and found to scramble
 * the initial zeroing block's relocations - pairing it with `done`'s
 * declaration move fixes that: the rebuilt diff confirms the whole zeroing
 * block (g_resetInProgress/g_resetButtonPressed/g_retraceCount/
 * g_frameStartRetraceCount/g_resetHandled stores) now matches retail's
 * real order exactly, with no scrambling - the earlier rejection was
 * specific to the swap in isolation, not to reaching this ordering at all.
 * A ~28.7k-iteration genetic-mode permuter run (3rd overall on this
 * function, following the two pre-genetic runs below) found this
 * candidate at iteration 170-ish and then plateaued (best score 170 vs the
 * prior runs' 595-730), confirmed via a 483s stall with no further
 * improvement - the residual below is now confirmed closed under genetic
 * mode too, not just the earlier plain mode.
 *
 * The remaining gap (down from 71 raw diffs before the tableOffset fix, 55
 * before the done/tableOffset-swap fix just above) is a genuinely chased,
 * not-further-reducible register-allocation/scheduling residual, confirmed
 * via 2 full pre-genetic decomp-permuter runs (~28k combined iterations,
 * -j 8 --stop-on-zero --best-only) plus the genetic-mode run above (~28.7k
 * iterations) plus ~25 manual C-shape variants, breaking down into 3
 * independent pieces - every one of the current 22 raw_bytes_match
 * differences accounted for by these 3 plus the anonymous-vs-named
 * constant/table gap below, none unexplained:
 * 1. A pure register-NUMBER rotation, not a count mismatch: our compile
 *    already uses the exact same r25-r31 role set as retail (jump-table
 *    byte offset, cardState pointer, done flag, tableOffset, &g_screenFadeOverlay
 *    cache, cardState's upper-immediate cache for the 0x2E31F0 access, and
 *    the 0x4330 float-conversion constant) but with 4 of the 7 roles
 *    rotated onto different specific register numbers than retail (e.g.
 *    cardState in r27 here vs r26 in retail). Confirmed NOT sensitive to
 *    `cardState`'s own local-declaration textual order the way
 *    game/ReleaseAllPoolNodesInArray.c's tie was (tried moving the
 *    cardState-derived alias's declaration to every position in the locals
 *    list, eliminating it entirely by typing `cardState` itself as `u8*`
 *    instead of `void*`, and - later - giving it a real `BootCardState*`
 *    struct type with named fields instead of raw offset casts: same
 *    rotation every time, but also confirmed ZERO regression from the
 *    struct retype, so `cardState` is kept struct-typed for readability) -
 *    see the two declaration-order moves above (`tableOffset`, `done`)
 *    that DID help, without touching this rotation.
 * 2. `g_resetInProgress = 1;` immediately followed by `if (!g_resetHandled)`
 *    inside the loop's reset-button handling (a SEPARATE site from the
 *    initial zeroing block the fix above touches): retail's compile stores
 *    g_resetInProgress THEN reloads g_resetHandled (both through r0,
 *    store-then-reload); ours reloads g_resetHandled FIRST (hoisted a load
 *    ahead of an independent store, using r0 for the load and r3 for the
 *    store) - a pure instruction-scheduling choice between 2 provably-
 *    independent globals, not reproducible by reordering the (already
 *    source-correct) statements themselves.
 * A separate, already-documented-elsewhere residual also touches this
 * function: `elapsedSeconds`'s u32-to-float magic constant resolves to
 * this TU's own anonymous pooled double instead of retail's real named
 * global (lbl_8029C8B8, .sdata2, confirmed via symbols.txt) - the exact
 * same class of gap as game/FloatSplitUtil.c's own documented one. Tried
 * that file's same fix here too (a real union-based hi=0x43300000/
 * lo=diff^0x80000000/result=u.d-lbl_8029C8B8 reconstruction of retail's
 * confirmed real technique) - regressed badly (1072 bytes, 267 raw diffs),
 * consistent with FloatSplitUtil.c's own note that MWCC's fp_contract
 * fusion of the double-subtract-then-narrow is sensitive to source shape
 * in a way not reverse-engineered there either; reverted to the plain
 * cast. The `tableOffset` switch's own dispatch table has the identical
 * class of gap (MWCC synthesizes its own anonymous local jump table
 * instead of reusing retail's real named `jumptable_8016472C`) - same
 * anonymous-vs-named-symbol issue, different symbol. The previously-
 * documented `lbzu`-vs-`lbz` opcode tie on the `g_screenFadeOverlay.kind`
 * check is no longer present in the diff as of the ScreenFadeOverlay
 * struct/fuse work landed separately (both sides now emit `lbzu`) -
 * resolved incidentally, not by this fix. */
void RunBootSequence(void) {
    BootStage tableOffset;
    void* saveBlob;
    BOOL done;
    BootCardState* cardState;
    PadSlot* pad;
    MessageTextureCacheEntry languageMenuTextureCache; /* real type confirmed via include/game/MessageTextureCacheEntry.h's own cross-reference to game/LanguageSelectMenuDraw.c - passed here uninitialized (never memset, and FlushTextRingSegment1/2 below ignore their own dead argument), so its own +8 boundIndex is genuinely garbage the very first time MaybeDrawBootSplashBackground/MaybeDrawLanguageSelectMenu read it */
    MessageTextureCacheEntry splashTextureCache;
    LanguageConfirmMessageIdPair languageCode;
    f32 elapsedAccum;
    f32 targetSeconds;
    f32 elapsedSeconds;

    tableOffset = BOOT_STAGE_SPLASH;
    g_resetInProgress = 0;
    elapsedAccum = kBootProgressAccumInit;
    done = FALSE;
    g_resetButtonPressed = 0;
    languageCode = g_bootLanguageConfirmMessageIds;
    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    g_resetHandled = 0;

    ResetFontAtlases();
    FlushTextRingSegment1(&languageMenuTextureCache);
    FlushTextRingSegment2(&splashTextureCache);

    saveBlob = GameHeapAlloc(0x800000);
    /* 0x2E39A0 is NOT sizeof(BootCardState) - confirmed via a real compile-time
     * check (sizeof(BootCardState) == 0x2D4580, ending right after `records`).
     * The extra 0xF420 bytes are the CARDMemoryCard workArea/worker-thread
     * stack/RibbitKing-save read destination past the array - see
     * game/UpdateCardBootLoad.c's own top comment for why those stay raw
     * offset-documented bytes instead of further struct fields. */
    cardState = GameHeapAlloc(0x2E39A0);
    GameHeapFree(saveBlob);
    memset(cardState, 0, 0x2E39A0);
    ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    cardState->languageMenu.cursor = -1;
    targetSeconds = kVsyncTicksPerSecond;

    while (!done) {
        elapsedSeconds = (f32) (s32) (g_retraceCount - g_frameStartRetraceCount) / targetSeconds;
        g_frameStartRetraceCount = g_retraceCount;

        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState()) {
                g_resetInProgress = 1;
                if (!g_resetHandled) {
                    VISetBlack(TRUE);
                    VIFlush();
                    VIWaitForRetrace();
                    OSResetSystem(0, 0, 0);
                }
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = 1;
        }

        if (g_frameUpdateSuspended == 0) {
            MaybeSetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, kTextClearDepthScale, 0);
        }

        pad = UpdatePadSystem(0);
        g_padStatus = pad;

        switch (tableOffset) {
            case BOOT_STAGE_SPLASH:
                elapsedAccum += elapsedSeconds;
                if (elapsedAccum <= kBootSplashHoldSeconds) {
                    break;
                }
                tableOffset++;
                /* fallthrough */
            case BOOT_STAGE_SPLASH_EXIT:
                StartBootSplashExitFade();
                tableOffset++;
                break;
            case BOOT_STAGE_CARD_LOAD:
                UpdateCardBootLoad(cardState);
                AdvanceScreenFadeOverlay(&g_screenFadeOverlay, elapsedSeconds / kBootFadeInDurationSeconds);
                if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
                    if (cardState->cardMounted != 0) {
                        SubmitCardUnmountJob(0);
                        cardState->cardMounted = 0;
                    }
                    if (cardState->started != 0) {
                        StopCardWorkerThread(0);
                        cardState->started = 0;
                    }
                    if (cardState->saveLoaded == 0) {
                        ResetLanguageToDefault();
                    } else {
                        SetGameLanguage(*((u8*) cardState + 0x2E31F0));
                    }
                    /* switches to the async DVD-read+disc-error-polling
                     * mode (see game/DvdReadMode.c's own extern comment)
                     * for the rest of the boot sequence's own loading work
                     * below (stages 3-9, including LoadSongBank());
                     * restored to the plain-sync default once stage 10's
                     * own fade-out timer (see game/StartBootFinalLoadFade.c)
                     * completes. */
                    SetDvdReadMode(1);
                    tableOffset++;
                }
                break;
            case BOOT_STAGE_LANGUAGE_SELECT:
                /* real language-select menu (see this file's own extern
                 * comment) - runs until the player confirms a choice */
                if (UpdateLanguageSelectMenu(pad, &cardState->languageMenu, elapsedSeconds) != 0) {
                    SetGameLanguage(languageCode.codes[cardState->languageMenu.cursor]);
                    InitResourceSlotTable();
                    ResetResourceRecordManager(4);
                    ResetPadTriggerRecordManager(8);
                    tableOffset++;
                }
                break;
            case BOOT_STAGE_AMBIENT_TRACK_A:
                MaybePlayAmbientTrack(0, 0x14);
                tableOffset++;
                break;
            case BOOT_STAGE_AMBIENT_TRACK_B:
                MaybePlayAmbientTrack(1, 0);
                tableOffset++;
                break;
            case BOOT_STAGE_SONG_BANK_LOAD:
                LoadSongBank();
                tableOffset++;
                break;
            case BOOT_STAGE_MUSIC_STREAM_INIT:
                InitMusicStreamStateThunk();
                tableOffset++;
                break;
            case BOOT_STAGE_PAD_RUMBLE_INIT:
                lbl_8029C068 = InitPadRumbleChannelTable();
                tableOffset++;
                break;
            case BOOT_STAGE_FINAL_LOAD_FADE:
                StartBootFinalLoadFade();
                tableOffset++;
                break;
            case BOOT_STAGE_FINAL_LOAD:
                AdvanceScreenFadeOverlay(&g_screenFadeOverlay, elapsedSeconds);
                if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
                    done = TRUE;
                    SetSyncDvdRead();
                }
                break;
        }

        if (g_frameUpdateSuspended == 0) {
            MaybeResetTextWindows();
            MaybeSetTextRenderState();
            if (tableOffset == BOOT_STAGE_SPLASH) {
                MaybeDrawBootSplashBackground(&splashTextureCache);
            } else {
                MaybeDrawLanguageSelectMenu(&languageMenuTextureCache, &cardState->languageMenu);
            }
            if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
                DrawScreenFadeOverlay(&g_screenFadeOverlay);
            }
            MaybeRestoreRenderState();
            MaybeFinishFrameCopy();
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            SwapFrameBuffer();
            g_retraceCount = VIGetRetraceCount();
        } else {
            MaybeShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }

    GameHeapFree(cardState);
}
