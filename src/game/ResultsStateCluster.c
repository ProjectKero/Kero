#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameSystem.h"
#include "game/ScaleRecord.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/IsScaleRecordFinished.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/fn_800BB594.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/ScreenFadeOverlay.h"
#include "game/UpdateFadeState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawChampionActorManagerFrame.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_8013F0F0.h"
#include "game/sweep/IsScaleRecordActive.h"
#include "game/fn_8006F0D4.h"
#include "game/fn_8008A920.h"
#include "game/fn_8008ABF4.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeResetActorManager.h"
#include "game/StopAmbientTrack.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/fn_80026D7C.h"
#include "game/ConditionalHeapFree.h"
#include "game/fn_8006FA00.h"
#include <string.h>
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/Message.h"
#include "game/SetVec3.h"
#include "game/AttachMessageTextureCacheEntry.h"
#include "game/InitSmoothedRumbleValue.h"
#include "game/sweep_8013F710.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/AllocAndInitHeapRecordBlock.h"


extern PadSlot *g_padStatus;
/* results-screen context blob, real allocation site is MaybeInitResultsState
 * below (game/ResultsState.c originally) - already referenced by name, as a
 * raw void*, by 10+ other already-landed files project-wide. */
extern void *lbl_8029C0D8;

/* The 8-entry per-substate dispatch table for GAME_STATE_RESULTS (see
 * game/sweep_data/sweep_data_8016A5F8.c's own `lbl_8016C46C` definition) -
 * same "claim a substate handler by a small state-index byte" family as
 * Champion/Attract Mode/Stroke Play's own per-mode dispatch tables
 * (`lbl_80164760+0x14`/`lbl_8016E4BC`/`lbl_8016E77C`), but scoped to the
 * results/ranking screen's own substates (title card, podium reveal,
 * "continue?" prompt, etc - not independently identified per-entry yet). */
typedef s32 (*ResultsSubStateFn)(void *ctx, PadSlot *pad, f32 dt);
extern void *lbl_8016C46C[8]; /* real definition is a struct of 8 void* in
                                  game/sweep_data/sweep_data_8016A5F8.c - same
                                  memory layout, declared here as an array so
                                  it can be indexed by ctx[0] */

#include "game/FadeState.h"
extern f32 lbl_8029E010; /* this state's own per-frame delta-time, same role as Champion's lbl_8029C9A0 */

extern void *g_currentSaveSlot;
extern u8 *lbl_8029C040; /* "who just leveled up an unlock" descriptor, real shape unconfirmed - see this function's own body */

/* returns the locally-active player's index into g_levelTransitionParams' rank array */
/* game/ConditionalHeapFree.c, no header yet */

/* Retail's own disasm reloads BOTH g_currentSaveSlot and lbl_8029C0D8 fresh
 * (a full re-derivation via their real SDA-relative symbol, never a stack
 * reload) at nearly every single use throughout this function - it never
 * caches either pointer into a local. These macros exist only so each call
 * site can stay readable while still expanding to the exact same repeated
 * expression retail's own compiler saw (see kero_dont_cache_pointer_fields
 * memory) - caching either one into a real local regresses the match. */
#define SAVE ((u8 *) g_currentSaveSlot)
#define CTX  ((u8 *) lbl_8029C0D8)

extern s8 g_frameTimeNeedsReset;
extern void *g_stateAssetTable[];   /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern struct { f32 a, b; } lbl_8016C3C0[0xA]; /* podium-slot position table, see game/sweep_data/sweep_data_8016A5F8.c */
extern u8 lbl_8016C458[0x14];  /* costume/state remap table, see that same file's own comment */
extern u8 lbl_801677F8[];      /* costume/character record table indexed by lbl_8016C458's own result * 8 */
extern void *lbl_8029BC64;     /* DVD asset table entry for this state's own message/UI texture data */
#include "game/ScreenFadeOverlay.h"
#include "game/ResolvedCourseHandle.h"
extern u16 lbl_8029C070;       /* course/table-index selector, see game/GameBoot.c's own use */
extern const f32 kFloatZero; /* .sdata2:0x8029DFC8 */
extern f32 lbl_8029E014, lbl_8029E018; /* 3 position/rotation floats, same shape as PicwickState.c/ShopState.c's own SetVec3 callers */
extern f32 lbl_8029E000, lbl_8029E01C, lbl_8029E008; /* InitSmoothedRumbleValue's own rect/duration floats */

/**
 * @note Address: 0x800710A4
 * @note Size: 0x24C
 * @note Match: 88.48%
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `update`. `ctx` is the results
 * screen's own GameHeapAlloc'd 0x14D8-byte context blob (see
 * game/ResultsState.c's own `MaybeInitResultsState` for the allocation and
 * most of this struct's other confirmed fields) - held in the file-scope
 * global `lbl_8029C0D8` (already referenced by name, as a raw `void*`, by
 * 10+ other already-landed files in this project; e.g.
 * game/ForwardActorResultFromGameStateResults.c reads its own `+0x13CC`
 * sound-source-handle field).
 *
 * For each of `elapsedFrames` ticks: refreshes this frame's 4 `PadSlot*`
 * pointers at `ctx+0x70..0x7C` (port 0 reuses the already-current-frame
 * `g_padStatus` on the FIRST tick only, exactly the same idiom
 * `UpdateLevelState` uses for `g_levelData+0x2BC`), dispatches to
 * this screen's own current substate handler via `lbl_8016C46C[ctx[0]]`
 * (passing `ctx`, the port-0 pad, and this state's own delta-time) and, if
 * that handler returns a new state index different from `ctx[0]`, latches
 * `ctx[1]=oldState`/`ctx[0]=newState` and clears `ctx[2]`/`ctx+0x13E4`
 * (an "just changed substate" reset, same shape as every other per-mode
 * dispatch table in this project). Ticks a "focus overlay" widget in/out
 * via `SetupHubTransitionHintWidget`/`ReleasePadTriggerPopupRecord` gated on `ctx+0x13E4`'s own flag byte,
 * accumulates elapsed time into each of the (up to 4) per-player
 * `ScaleRecord*` widgets at `ctx+0x13BC..0x13C8` (see
 * `game/ConditionalHeapFree2.c`'s own `AllocScaleRecord`) while
 * `IsScaleRecordActive`/`IsScaleRecordFinished` say that widget is both active and not yet
 * finished, then ticks the results screen's own sound-source handle
 * (`ctx+0x13CC`) and its port-0 "newly pressed" input handlers
 * (`fn_800BB594`/`UpdateActivePadTriggerPopupRecords`, passed 0 instead of the real `trg` bits
 * while `ctx+0x13E4` is set - i.e. input is swallowed while the substate
 * transition/overlay flag is active) plus the 2 shared fade structs
 * (`g_screenFadeOverlay`/`g_fadeState`).
 *
 * After the tick loop: resets/re-applies the shared text-window and
 * render-state machinery (`MaybeResetTextWindows`/`DrawChampionActorManagerFrame`/
 * `SetTextRenderState`), a further pair of per-context/per-sound-
 * source ticks (`fn_8006F0D4`/`fn_8008A920`), 2 more generic UI ticks
 * (`DrawActiveWidgetRecords`/`fn_800BC8B8`), and one-shot "finished" callbacks for the
 * 2 shared fade structs (`DrawScreenFadeOverlay`/`fn_8013F0F0`) before restoring render
 * state and finishing the frame copy - the SAME closing sequence shape
 * every other top-level state's own `update` uses.
 *
 * No per-player score/hole-count field, no cross-player comparison, and no
 * win-condition check anywhere in this function - it is a pure results-
 * screen UI tick (pad input routed to a substate dispatch table, widget
 * animation, sound-source housekeeping). Whatever computed each player's
 * displayed rank/score already happened before this state was ever
 * entered (see `game/ResultsState.c`'s own `MaybeInitResultsState`, which
 * only ever READS the already-populated `g_levelTransitionParams` rank/
 * score fields, never computes them).
 *
 * NonMatching, not yet built/diffed against retail - real struct/field
 * names for `ctx` beyond the ones cited above are unconfirmed; the 8
 * `lbl_8016C46C` substate handlers themselves are still undecompiled.
 */
void MaybeUpdateResultsState(s32 elapsedFrames) {
    u8 *ctx = (u8 *) lbl_8029C0D8;
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        u8 oldState;
        s32 newState;
        ScaleRecord **scaleRecords;
        s32 j;
        u32 trg;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x70) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x70) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x74) = UpdatePadSystem(1);
        *(PadSlot **) (ctx + 0x78) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x7C) = UpdatePadSystem(3);

        newState = ((ResultsSubStateFn) lbl_8016C46C[ctx[0]])(ctx, *(PadSlot **) (ctx + 0x70), lbl_8029E010);
        if (newState >= 0) {
            oldState = ctx[0];
            if (newState != (s32) oldState) {
                ctx[1] = oldState;
                ctx[0] = (u8) newState;
                ctx[2] = 0;
                *(u32 *) (ctx + 0x13E4) = 0;
            }
        }

        if (ctx[0x13E4] != 0) {
            if (*(u32 *) (ctx + 0x14) == 0) {
                *(void **) (ctx + 0x14) = SetupHubTransitionHintWidget(5, -1, *(u32 *) (ctx + 0x8C));
            }
        } else if (*(u32 *) (ctx + 0x14) != 0) {
            ReleasePadTriggerPopupRecord(*(void **) (ctx + 0x14));
            *(void **) (ctx + 0x14) = NULL;
        }

        scaleRecords = (ScaleRecord **) (ctx + 0x13BC);
        for (j = 0; j < 4; j++) {
            if (IsScaleRecordActive(scaleRecords[j]) != 0 && IsScaleRecordFinished(scaleRecords[j]) == 0) {
                AccumulateOptionalFloat((f32 *) scaleRecords[j], lbl_8029E010);
            }
        }

        fn_8008ABF4(*(s32 *) (ctx + 0x13CC), lbl_8029E010);

        trg = (*(PadSlot **) (ctx + 0x70))->trg;
        fn_800BB594(trg, lbl_8029E010);
        UpdateActivePadTriggerPopupRecords(ctx[0x13E4] != 0 ? 0U : trg, lbl_8029E010);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E010);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, lbl_8029E010);
        }
    }

    MaybeResetTextWindows();
    DrawChampionActorManagerFrame((s32) g_actorManager);
    SetTextRenderState();
    fn_8006F0D4(ctx);
    fn_8008A920(*(s32 *) (ctx + 0x13CC));
    DrawActiveWidgetRecords();
    fn_800BC8B8();

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        fn_8013F0F0(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

   /* "who just leveled up an unlock" descriptor, real shape unconfirmed - see this function's own body */

/* returns the locally-active player's index into g_levelTransitionParams' rank array */
/* game/ConditionalHeapFree.c, no header yet */

/* Retail's own disasm reloads BOTH g_currentSaveSlot and lbl_8029C0D8 fresh
 * (a full re-derivation via their real SDA-relative symbol, never a stack
 * reload) at nearly every single use throughout this function - it never
 * caches either pointer into a local. These macros exist only so each call
 * site can stay readable while still expanding to the exact same repeated
 * expression retail's own compiler saw (see kero_dont_cache_pointer_fields
 * memory) - caching either one into a real local regresses the match. */
#define SAVE ((u8 *) g_currentSaveSlot)
#define CTX  ((u8 *) lbl_8029C0D8)

/**
 * @note Address: 0x800712F0
 * @note Size: 0x48C
 * @note Match: 99.88% (fuzzy)
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `exit` - real post-round REWARD/
 * UNLOCK bookkeeping (course-completion counters, sound-test/gallery
 * unlock flags, a persistent points/money total), NOT a per-hole score
 * comparison or win-condition check.
 *
 * First, if `g_currentSaveSlot+0xC9` is set, latches `+0x6F`. Then
 * switches on the exit-reason byte `g_levelTransitionParams[0]`:
 *  - reason 0: bumps a "rounds played" counter at `g_currentSaveSlot+0x43`
 *    (capped at 10, firing achievement 0x28 the round it reaches the cap),
 *    then sets one bit of a 5-bit "course group cleared" field at
 *    `g_currentSaveSlot+0x74` (bit index derived from the course index at
 *    `g_levelTransitionParams[1]` via the SAME "0x1D/0x1C special-case,
 *    else (courseIndex-8)/4" mapping Champion/Attract Mode's own init use
 *    for course-group lookups) - firing achievement 0x2E once all 5 bits
 *    are set.
 *  - reasons 1 and 7 (share one body): if the locally-active player (index
 *    from `fn_8006FA00()`) has a stored rank of 0 (i.e. they placed 1st -
 *    `g_levelTransitionParams[0xA8+playerIdx]`), adds this round's earned-
 *    points delta (`lbl_8029C0D8+0x13E0` - see
 *    `game/ActorEventHandlerCluster_80026A30.c`'s own comment for how that
 *    delta itself is computed) into the persistent points/money total at
 *    `g_currentSaveSlot+0x70`, clamped to 999999. If `lbl_8029C040` is
 *    non-NULL and the exit reason is exactly 1, ORs a per-group unlock bit
 *    into `+0x40`/`+0x44`, bumps a per-item-kind "seen" counter at
 *    `g_currentSaveSlot + ((lbl_8029C040[3]>>3)&3)` (+0x3B bitfield,
 *    +0x3A running count) and a per-kind play counter at
 *    `+0x46 + lbl_8029C040[0]*2`, firing `MaybeSetUnlockFlag(0)` once
 *    `+0x40` reaches 0x1F. Also, ONLY when reason is 1: walks the finisher
 *    list in `g_levelTransitionParams` looking for the FIRST one whose own
 *    `+4` byte reads 1, and for that finisher only, sets a bit of a
 *    SEPARATE 5-bit field at `g_currentSaveSlot+0x42` the same course-group
 *    way as the reason-0 branch above (firing achievement 1 once all 5
 *    bits are set) - CONFIRMED real retail control flow via direct disasm
 *    (`b`/`bdnz` targets): the moment a match is found it jumps straight
 *    past the loop's own increment/counted-branch to the code after the
 *    loop, i.e. it's a real `break` after the first hit, NOT "for every
 *    finisher whose +4 reads 1" - only ever the first one gets recorded
 *    per call, even though multiple finishers could in principle satisfy
 *    it. Then bumps 2 more capped counters (`+0x88` up to 0x28, firing
 *    achievements 0x2B/0x2C at 0x28/0x14; `+0xF4` up to 10, firing
 *    `MaybeSetUnlockFlag(2)`/`MaybeSetUnlockFlag(5)` at 5/10). If the
 *    active player did NOT place 1st, instead just bumps `+0x86` (capped
 *    at 10, firing achievement 0x2A at the cap) and resets `+0xF4` to 0.
 *  - reason 7 additionally always ORs bit 0x80 into `+0x42`.
 *
 * Reason 7 is the "tutorial preset" exit reason set by game/
 * ActorEventHandlerCluster_8002A358.c's own `OpStartChampionOrStrokePlayPreset`
 * (which always drives Champion/Stroke-Play with course index 29 =
 * `g_stateAssetTable`'s "tutorial%s.db" entry - see that function's own
 * updated comment). `+0x42` bit 0x80 (separate from that same byte's 5
 * "world cleared" bits, set only in the reason-1 branch below) is
 * therefore the real persistent "tutorial completed" save flag; no code
 * found this pass reads it back. `case 29: group = 0` immediately below
 * (and its reason-1-branch twin) is the SAME course-index special case
 * as game/LevelState.c's own `courseIndex == 0x1D` background-asset
 * branch - tutorial rounds are folded into course-group 0 (the "green
 * world" slot) for achievement/unlock bookkeeping purposes, reusing that
 * slot rather than getting a dedicated 6th group bit.
 *
 * Then, unconditionally: ticks 4 ambient sound channels down
 * (`StopAmbientTrack(7)`..`StopAmbientTrack(4)`), frees the results screen's own 4
 * per-player `ScaleRecord*` widgets (`lbl_8029C0D8+0x13BC..0x13C8`) and its
 * sound-source handle (`+0x13CC`), tears down the focus-overlay widget if
 * still active (`+0x14`), resets the shared UI/text machinery
 * (`FreeAllWidgetRecords`/`fn_800BC7EC`), resets the actor manager, frees the DVD
 * asset descriptor at `+0x98` if present, then frees the whole context
 * blob and clears `lbl_8029C0D8`.
 *
 * No per-hole running score field, no "have we played N holes" check, and
 * no comparison of one player's total against another's anywhere in this
 * function - every rank/placement byte it reads (`g_levelTransitionParams`'s
 * own `[0xA8+i]`/`[4+i*0x24]` fields) was already computed before the
 * Results state was ever entered (see `game/LevelStateExit.c`'s own
 * per-player copy-out, which likewise only COPIES a `field0x17` value it
 * never computes itself). This function's own real job is converting an
 * already-known outcome into persistent save-file rewards (currency,
 * achievement/unlock flags) - not determining that outcome.
 *
 * NonMatching, 99.88% fuzzy (up from an un-diffed first pass at 67.4%, then
 * 99.73%; object size byte-EXACT at 0x48C/1164). Real disasm confirmed this
 * function never caches `g_currentSaveSlot`/`lbl_8029C0D8` into a local at
 * all - every single field access re-derives the pointer fresh from its
 * real SDA symbol (see the `SAVE`/`CTX` macros above); it also never caches
 * `g_levelTransitionParams[0]` (the exit reason byte), re-reading it fresh
 * at every comparison throughout the function, and the same "always
 * re-read, never cache" rule applies to the `u16` counter fields at
 * `+0x86`/`+0x88`/`+0xF4` (re-read from memory for a 2nd threshold check
 * right after being incremented, rather than reusing the just-computed
 * value) - all fixed to match. Also fixed: the reason 0/1/7 dispatch was
 * written as a `switch`, which compiles to a range-check branch chain
 * retail doesn't have - retail's real shape is a plain `if/else if` (see
 * body); the "did we place 1st" rank-byte check needs a SIGNED comparison
 * (`(s8) ... == 0`, matching retail's `extsb.`) instead of an unsigned one;
 * and the reason-1 finisher-scan loop has the real `break`-after-first-hit
 * quirk described above. A decomp-permuter pass (2026-09-06) closed part
 * of the former 16-byte `+0x3B` bitmask-block register-tie-break: the
 * exit-reason check now goes through a real `reasonPtr` local (matches
 * retail computing the SDA address once into a register before the byte
 * load), the `kind & 7` mask inside the "seen" bitmask block now reads
 * from a `kindMaskBits` local materialized right after the `+0x40` OR
 * (matches retail keeping the constant 7 live in a register across that
 * span) with the `bit` computation itself moved earlier (no data
 * dependency on `countState`/`seenMask`, safe reorder), and the final
 * `lbl_8029C0D8+0x14` non-NULL check dropped its explicit `!= 0` (retail
 * uses the raw truthiness test). A 2nd decomp-permuter pass (2026-09-10,
 * ~86k iterations across 2 focused runs, -j 8, genetic) closed the
 * reason-0 "rounds played" counter's register tie-break: masking the
 * `+0x43` byte load with an explicit `& 0xFF` and splitting the course-
 * group `switch` default case's `(courseIndex - 8) / 4` into 2 statements
 * (raw index first, then the divide) both turned out to matter for which
 * register retail keeps the save-slot pointer vs. the loaded byte in
 * across that block - no logic change, pure codegen-shape match. The
 * SAME 2nd pass found no further improvement on the remaining `+0x3B`
 * "seen" bitmask block gap (5 raw byte differences at +0x1B0..+0x1C0,
 * confirmed via rawdiff) after ~32.7k more iterations stalled with no new
 * candidate for 480s - residual confirmed still open, not chased further.
 *
 * Real struct/field names for `g_currentSaveSlot`/`lbl_8029C0D8`/
 * `lbl_8029C040` beyond the raw offsets cited above are unconfirmed;
 * `fn_8006FA00`/`lbl_8029C040`'s own real shape and 2 called-but-unresolved
 * achievement helpers (`MaybeSetUnlockFlag`/`fn_80026D7C`) are still
 * undecompiled.
 */
void MaybeExitResultsState(void) {
    s32 j;
    u8 *reasonPtr;

    if (SAVE[0xC9] != 0) {
        SAVE[0x6F] = 1;
    }

    reasonPtr = &g_levelTransitionParams.exitReason;
    if (*reasonPtr == 0) {
        u8 rounds = SAVE[0x43] & 0xFF;
        s32 group;

        if (rounds < 0xA) {
            rounds += 1;
            SAVE[0x43] = rounds;
            if (rounds >= 0xA) {
                fn_80026D7C(0x28);
            }
        }

        switch ((s32) g_levelTransitionParams.courseIndex) {
        case 28: group = 4; break;
        case 29: group = 0; break;
        default:
            group = (s32) g_levelTransitionParams.courseIndex;
            group = (group - 8) / 4;
            break;
        }
        SAVE[0x74] = (u8) (SAVE[0x74] | (1 << group));
        if ((SAVE[0x74] & 0x1F) == 0x1F) {
            fn_80026D7C(0x2E);
        }
    } else if (g_levelTransitionParams.exitReason == 1 || g_levelTransitionParams.exitReason == 7) {
        s32 playerIdx = fn_8006FA00();

        /* Real disasm reads this rank byte as SIGNED (`extsb.`, not an
         * unsigned `cmplwi`) - written here as `(s8) ... == 0` to match,
         * while keeping the SAME if/else-if placement as the original
         * (first-place body first, not-first as a later `else if`) -
         * swapping which branch is the fall-through vs. the away-jump
         * target (tried and reverted) changes which body compiles as the
         * near/far branch and regresses this part of the match. */
        if (playerIdx >= 0 && (s8) g_levelTransitionParams.rank[playerIdx] == 0) {
            s32 total = *(s32 *) (SAVE + 0x70) + *(s32 *) (CTX + 0x13E0);

            if (total < 0) {
                total = 0;
            } else if (total > 999999) {
                total = 999999;
            }
            *(s32 *) (SAVE + 0x70) = total;

            if (lbl_8029C040 != NULL && g_levelTransitionParams.exitReason == 1) {
                s32 kindMaskBits;

                SAVE[0x40] = (u8) (SAVE[0x40] | (1 << ((lbl_8029C040[3] >> 5) & 7)));
                kindMaskBits = 7;
                *(u16 *) (SAVE + 0x44) = (u16) (*(u16 *) (SAVE + 0x44) | (1 << lbl_8029C040[0]));
                if (lbl_8029C040[0] != 1) {
                    u8 kind = lbl_8029C040[3];
                    s32 bit = 1 << (kind & kindMaskBits);
                    u8 *countState = SAVE + ((kind >> 3) & 3);
                    u8 seenMask = countState[0x3B];

                    if (!(seenMask & bit)) {
                        countState[0x3B] = (u8) (seenMask | bit);
                        SAVE[0x3A] = (u8) (SAVE[0x3A] + 1);
                    }
                }
                ((u16 *) (SAVE + 0x46))[lbl_8029C040[0]] += 1;
                if (SAVE[0x40] == 0x1F) {
                    MaybeSetUnlockFlag(0);
                }
            }

            if (g_levelTransitionParams.exitReason == 1) {
                /* Real disasm loads the finisher count straight into `ctr`
                 * and walks a raw incrementing pointer with `bdnz`, and -
                 * confirmed real bug/quirk, not a naming gap - jumps
                 * straight past the rest of the finishers (and the
                 * loop's own increment) the moment ONE finisher's own `+4`
                 * byte reads 1, rather than continuing to check the rest:
                 * only the FIRST such finisher's course group is ever
                 * recorded per call. */
                {
                    u8 *rec = (u8 *) &g_levelTransitionParams;
                    s32 n = g_levelTransitionParams.playerCount;

                    for (; n > 0; n--) {
                        if (rec[4] == 1) {
                            s32 group;

                            switch ((s32) g_levelTransitionParams.courseIndex) {
                            case 28: group = 4; break;
                            case 29: group = 0; break;
                            default: group = ((s32) g_levelTransitionParams.courseIndex - 8) / 4; break;
                            }
                            SAVE[0x42] = (u8) (SAVE[0x42] | (1 << group));
                            if ((SAVE[0x42] & 0x1F) == 0x1F) {
                                fn_80026D7C(1);
                            }
                            break;
                        }
                        rec += 0x24;
                    }
                }

                /* Real disasm re-reads this field FRESH from memory for
                 * EACH comparison (never keeps the just-incremented value
                 * in a register across the 2 threshold checks) - written
                 * here with no local, matching that. */
                if (*(u16 *) (SAVE + 0x88) < 0x28) {
                    *(u16 *) (SAVE + 0x88) += 1;
                    if (*(u16 *) (SAVE + 0x88) >= 0x28) {
                        fn_80026D7C(0x2B);
                    }
                    if (*(u16 *) (SAVE + 0x88) >= 0x14) {
                        fn_80026D7C(0x2C);
                    }
                }

                if (*(u16 *) (SAVE + 0xF4) < 0xA) {
                    *(u16 *) (SAVE + 0xF4) += 1;
                    if (*(u16 *) (SAVE + 0xF4) >= 5) {
                        MaybeSetUnlockFlag(2);
                    }
                    if (*(u16 *) (SAVE + 0xF4) >= 0xA) {
                        MaybeSetUnlockFlag(5);
                    }
                }
            }
        } else if (g_levelTransitionParams.exitReason == 1) {
            /* Same "always re-read fresh, never cache a u16 field in a
             * local" pattern confirmed above - real disasm reloads this
             * field from memory again for the post-increment check too. */
            if (*(u16 *) (SAVE + 0x86) < 0xA) {
                *(u16 *) (SAVE + 0x86) += 1;
                if (*(u16 *) (SAVE + 0x86) >= 0xA) {
                    fn_80026D7C(0x2A);
                }
            }
            *(u16 *) (SAVE + 0xF4) = 0;
        }

        if (g_levelTransitionParams.exitReason == 7) {
            SAVE[0x42] |= 0x80;
        }
    }

    for (j = 0; j < 4; j++) {
        StopAmbientTrack(7 - j);
    }

    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13BC));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C0));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C4));
    MaybeConditionalHeapFree2(*(ScaleRecord **) (CTX + 0x13C8));
    ConditionalHeapFree(*(void **) (CTX + 0x13CC));

    if (*(u32 *) (CTX + 0x14)) {
        ReleasePadTriggerPopupRecord(*(void **) (CTX + 0x14));
    }

    FreeAllWidgetRecords();
    fn_800BC7EC();
    MaybeResetActorManager(g_actorManager);

    if (*(void **) (CTX + 0x98) != NULL) {
        GameHeapFree(*(void **) (CTX + 0x98));
        *(void **) (CTX + 0x98) = NULL;
    }

    GameHeapFree(CTX);
    lbl_8029C0D8 = NULL;
}

#include "game/SpawnResultsPodiumActor.h"
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/fn_8006E930.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
/* real signature unconfirmed */
/* real signature unconfirmed */

/* Real signature is the 4-register shape (entry/srcPtr/size/flags) - see
 * game/FlushMessageTextureCacheEntry.h's own comment and
 * game/HubTransitionEntry.c's identical local shadow. */
#include "game/FlushMessageTextureCacheEntry.h"

/**
 * @note Address: 0x8007177C
 * @note Size: 0x418
 * @note Match: 72.05% (fuzzy)
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `init`. Allocates and zeroes a
 * 0x14D8-byte context blob (`lbl_8029C0D8`, see `game/ResultsStateUpdate.c`/
 * `game/ResultsStateExit.c` for this same global's other confirmed
 * fields), resets the actor manager/font atlases/UI machinery, and opens
 * this state's own sound-source handle (`ctx+0x13CC`, via `AllocAndInitHeapRecordBlock`)
 * before synchronously streaming the current course's own asset table
 * (`g_stateAssetTable[lbl_8029C070]`, the SAME per-course asset table Champion/
 * Attract Mode/Stroke Play's own `init` functions stream from) via
 * `fn_800AD458`.
 *
 * Then, for each of the course's own scenery/entity templates at
 * `g_resolvedCourseHandle.templates` (bounded by its own `courseCount` field - the SAME
 * template array Attract Mode's/Stroke Play's own `init` spawn entities
 * from), spawns that template's own costume/trophy actor group via
 * `SpawnResultsPodiumActor` and, if the primary part was created, copies that
 * template's own position (`+0x8/+0xC/+0x10`) and a kind byte
 * (`+0x14`, fed through `fn_801420F8`) into the record's own transform
 * fields - i.e. this builds the results screen's own 3D podium/trophy
 * scene from the course's own scenery data, not a gameplay computation.
 *
 * Picks a podium-layout base index from the player count
 * (`g_levelTransitionParams[2]`: 1 player -> 9, 2 -> 0, 3 -> 2, 4 -> 5)
 * into the 10-entry `lbl_8016C3C0` position table, then for each player
 * (bounded by that same count): if their ALREADY-COMPUTED rank byte
 * (`g_levelTransitionParams[0xA8+i]`) is non-negative, spawns that
 * rank's own costume/trophy actor group (`SpawnResultsPodiumActor`) and positions it via the podium
 * table - this state only ever READS the rank byte here, it never
 * computes it (see `game/LevelStateExit.c`'s own `field0x17` comment for
 * where that byte is copied FROM - its own original write site is still
 * not located). For exit reasons 4/5 specifically, also cross-references
 * each player's finisher-list time (`g_levelTransitionParams+4+i*0x24`)
 * by matching rank byte and copies it into a local `+0x98` field on this
 * state's own per-player record array - display-only.
 *
 * Loads this state's own message/UI texture entry (`lbl_8029BC64`) via
 * `LoadDvdAssetEntry`, splits it into 2 message-texture-cache slots
 * (`ctx+0x80`/`ctx+0x8C`) via `MaybeFlushMessageTextureCacheEntry`
 * (called here with the confirmed real 4-register shape - see that
 * function's own header comment), then for every player, remaps their
 * costume/state byte through `lbl_8016C458`/`lbl_801677F8` (the same
 * remap-table family Attract Mode/Stroke Play use for per-player costume
 * claiming) and calls `LoadAndPlayAmbientTrackFromDvd` if the resulting record lookup
 * (`fn_800CCDE4`) fails - a per-player "make sure this costume's assets
 * are resident" check, not a scoring step.
 *
 * Finally allocates the 4 per-player `ScaleRecord*` widgets
 * (`ctx+0x13BC..0x13C8`, see `game/ConditionalHeapFree2.c`'s own
 * `AllocScaleRecord`) and configures the shared fade-state struct
 * (`g_fadeState`) for the results screen's own fade-in.
 *
 * No per-hole score accumulation, no "N holes played" check, and no
 * player-vs-player comparison anywhere in this function - every rank/
 * score value it touches (`g_levelTransitionParams[0xA8+i]`,
 * `+4+i*0x24`) is read-only here, already computed by whatever wrote
 * `g_levelTransitionParams` before this state was entered.
 *
 * NonMatching, not yet built/diffed against retail. Several call sites
 * (`SetVec3`, `SetDvdReadMode`, `SetSyncDvdRead`,
 * `AttachMessageTextureCacheEntry`) are called here with fewer arguments
 * than m2c's raw output suggested - the extra values are leftover live
 * registers from immediately-preceding
 * stores/calls (the SAME "real historical prototype mismatch, callee
 * ignores the extra register" class already documented at several other
 * call sites project-wide, e.g. `game/ForwardActorResultFromGameStateResults.c`),
 * not genuine arguments - each of those callees' OWN confirmed-matching
 * signature (cited via its real header) was used instead. `SpawnResultsPodiumActor`
 * is now decompiled (see its own file); `fn_800CCDE4`/
 * `LoadAndPlayAmbientTrackFromDvd`/`fn_8006E930` are still undecompiled -
 * their signatures above are working guesses from this call site only.
 */
void MaybeInitResultsState(void) {
    u8 *ctx;
    void *actorManager = g_actorManager;
    void *viewport = ((ActorManager *) actorManager)->primaryWidget;
    s32 podiumBase;
    s32 i;

    lbl_8029C0D8 = GameHeapAlloc(0x14D8);
    ctx = (u8 *) lbl_8029C0D8;
    memset(ctx, 0, 0x14D8);
    ctx[0] = 0;
    ctx[4] = 0x10;

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    fn_800BC7EC();

    *(void **) (ctx + 0x13CC) = AllocAndInitHeapRecordBlock(0x100);
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable[lbl_8029C070], 1, 0);

    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        void *rec = SpawnResultsPodiumActor(tmpl[0]);

        if (rec != NULL) {
            *(f32 *) ((u8 *) rec + 0x44) = *(f32 *) (tmpl + 0x14);
            *(f32 *) ((u8 *) rec + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) rec + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) rec + 0x40) = *(f32 *) (tmpl + 0x10);
        }
    }

    switch ((s32) g_levelTransitionParams.playerCount) {
    case 1: podiumBase = 9; break;
    case 2: podiumBase = 0; break;
    case 3: podiumBase = 2; break;
    case 4: podiumBase = 5; break;
    default: podiumBase = 0; break;
    }

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        s8 rank = (s8) g_levelTransitionParams.rank[i];

        if (rank >= 0) {
            void *rec = SpawnResultsPodiumActor((u8) rank);

            if (rec != NULL) {
                *(f32 *) ((u8 *) rec + 0x38) = lbl_8016C3C0[podiumBase + i].a;
                *(f32 *) ((u8 *) rec + 0x40) = lbl_8016C3C0[podiumBase + i].b;
            }

            if (g_levelTransitionParams.exitReason == 4 || g_levelTransitionParams.exitReason == 5) {
                s32 j;

                for (j = 0; j < (s32) g_levelTransitionParams.playerCount; j++) {
                    if (rank == (s8) g_levelTransitionParams.players[j].id) {
                        *(s32 *) (ctx + 0x98 + i * 4) = g_levelTransitionParams.players[j].score;
                    }
                }
            }
        }
    }

    ctx[3] = g_levelTransitionParams.field3;
    *(s32 *) ((u8 *) viewport + 0x2F0) = 0;
    SetVec3(viewport, kFloatZero, lbl_8029E014, lbl_8029E018);
    fn_8012D284(viewport);

    {
        s32 entrySize;
        s32 *entry = (s32 *) LoadDvdAssetEntry(&lbl_8029BC64, &entrySize);

        if (entry != NULL) {
            s32 off0 = entry[1];
            s32 off1 = entry[2];

            MaybeFlushMessageTextureCacheEntry(ctx + 0x80, (u8 *) entry + off0, entry[2] - off0, 0x530);
            MaybeFlushMessageTextureCacheEntry(ctx + 0x8C, (u8 *) entry + off1, entry[3] - off1, 0x530);
        }
        *(void **) (ctx + 0x98) = entry;
    }
    SetSyncDvdRead();

    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 costume = lbl_8016C458[g_levelTransitionParams.players[i].id];

        /* Real bug fixed: was passing the raw record address instead of
         * dereferencing it - fn_800CCDE4's real signature takes a plain
         * s32 value (see its own header), matching the SAME
         * `*(s32 *)(lbl_801677F8 + idx * 8)` pattern already used by
         * LevelStateAttractMode.c/LevelStateStrokePlay.c's own identical
         * costume-claim loops against this same table. */
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + costume * 8)) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, costume);
        }
    }

    *(ScaleRecord **) (ctx + 0x13BC) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C0) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C4) = AllocScaleRecord();
    *(ScaleRecord **) (ctx + 0x13C8) = AllocScaleRecord();

    AttachMessageTextureCacheEntry(&g_fadeState, (void *) fn_800B9B10(5));
    InitSmoothedRumbleValue(&g_fadeState, 1, lbl_8029E000, lbl_8029E01C, kFloatZero, lbl_8029E008);
    fn_8013F710((s8 *) &g_fadeState, 1);
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    g_fadeState.flags |= 1;
    *(s32 *) (ctx + 0x13D4) = -1;
    fn_8006E930(ctx, g_fadeState.flags, &g_fadeState);

    g_frameTimeNeedsReset = 1;
}
