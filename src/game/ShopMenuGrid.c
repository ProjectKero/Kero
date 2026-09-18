#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/AmbientSoundChannel.h"
#include "game/ShopMenuGrid.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/fn_8006E3DC.h"
#include "game/SwitchAnimChannel.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/BuildRotationMatrices.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_80026D7C.h"
#include <dolphin/pad.h>
#include "game/ScreenFadeOverlay.h"
#include "game/PlayUISound.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"

/**
 * @note Address: 0x80063F84
 * @note Size: 0x16FC
 * @note Match: 76.87%
 *
 * The Shop screen's (game state 5) real per-frame update core - called
 * directly from `MaybeUpdateShopState` (game/ShopStateUpdate.c) as
 * `MaybeUpdateShopMenuGrid(lbl_8029C0D0, arg)`, the exact same
 * "state-block + caller's own arg" convention `UpdatePicwickState`
 * uses to forward to its own real update function (`UpdatePicwickScreenFrame`) - see
 * game/PicwickState_2.c. CONFIRMED (not just guessed) once
 * MaybeUpdateShopState itself was decompiled this pass: its own real
 * disasm does exactly `r3 = r4 = lbl_8029C0D0; r4 = <own incoming arg>;
 * bl MaybeUpdateShopMenuGrid`, matching this file's signature verbatim.
 * NOT unclaimed/unreferenced: this was a completely unclaimed 0x16FC-byte
 * gap in splits.txt (no Object() at all) before this pass, found only by
 * disassembling the raw retail bytes directly and locating its own `bl`
 * from `MaybeUpdateShopState`.
 *
 * `arg1` (the outer `for (playerIndex = 0; playerIndex < arg1; playerIndex++)`
 * bound) is a per-active-controller count: player 0 re-reads the cached
 * `g_padStatus` pointer (matching game/GameBoot.c's own convention: it's
 * refreshed once per real frame elsewhere, not here), every other slot
 * re-polls `UpdatePadSystem`. Per player, drives one `ctx` (`arg0`,
 * really an array of per-player shop-menu-state blocks, `arg0 + playerIndex*?`
 * - stride not resolved, only playerIndex==0 confirmed exercised by any
 * known caller) through:
 *
 *  - Stick-driven cursor scrolling: `ctx+0x30`/`ctx+0x34` (X/Y) accumulate
 *    `PadSlot.prevStickX`/`prevStickY` past a +-0x1E deadzone, clamped to
 *    +-0x1F4 - and *reuse the literal PAD_BUTTON_LEFT/RIGHT/DOWN/UP bit
 *    values* (1/2/4/8) as synthetic "phantom d-pad press" flags whenever
 *    an axis' accumulator crosses either threshold, on top of the real
 *    hardware bits already present in `PadSlot.trg`. This is what lets
 *    holding the stick scroll the grid continuously instead of requiring
 *    repeated taps - confirmed via dolphin/pad.h's real PAD_BUTTON_*
 *    values matching exactly.
 *  - A `ctx+0x0` byte mode dispatched through a real 9-entry jump table
 *    (`jumptable_8016BBCC`, cases 0-8: idle/input, several are a
 *    fixed-length open/close animation sequence for the shop UI panel -
 *    confirmed via the many `ctx+0x0 = <next mode>` transitions chained
 *    case-to-case). Case 0 (idle, awaiting input) is the real gate:
 *     - PAD_BUTTON_B -> requests GAME_STATE_COURSE_SELECT (back out to
 *       the course/hub screen).
 *     - PAD_BUTTON_X -> requests GAME_STATE_PICWICK (the real, and only
 *       confirmed, entry point into game state 4 found this session -
 *       RequestPicwickTransition's own wrapper has zero real
 *       callers, see that file's own comment).
 *     - PAD_BUTTON_A -> attempts to buy the currently-selected grid item
 *       (checked against `g_currentSaveSlot+0x70`, a money/points
 *       total), advancing to mode 2 (a purchase-animation sequence) on
 *       success.
 *     - Otherwise, d-pad/phantom bits move the grid cursor
 *       (`ctx+0x1`=row, `ctx+0x2`=column-ish flag) with a real bought/
 *       cooldown gate (`ctx+0x3`) before allowing further movement.
 *  - Per-item cursor-highlight easing (`ctx+0xE4..0xE9` etc, scaled by
 *    `lbl_8029DD88`) and a real inline paired-single position-blend,
 *    hand-transcribed as an `asm{}` block (m2c can't decode ps_sub/
 *    ps_muls0/ps_add - kero_ps_math_asm_blocks memory; established
 *    convention, see game/HubTransitionUpdate.c's own
 *    ScaleBoxAboutCenterAndDraw / game/DrawText.c's scale-about-pivot
 *    transform) directly from disasm at 0x800655A4-0x800655F0, followed
 *    by a call into `AdvanceAnimTimerAndEvaluate` (confirmed via direct disasm to be a
 *    SEPARATE, genuinely 2-arg call - `ctx`/`lbl_8029DD88` - not part of
 *    the blend itself; see that function's own header for what's
 *    confirmed of its body). CONFIRMED REAL BUG found via this
 *    transcription: a prior scalar port blended a bogus 4TH field
 *    (renderCtx+0x44, sourced from target+0xC) that doesn't exist -
 *    retail's real Vec3 blend only ever touches renderCtx+0x38/+0x3C/
 *    +0x40 against `lbl_8016B738`'s own real 3-float (0xC-byte) per-tab
 *    record; `target+0xC` was actually reading/writing the NEXT tab's
 *    own first field. See the blend's own inline comment for the full
 *    writeup.
 *
 * NonMatching, honest first-cut: real control flow, field offsets, and
 * call arguments cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80063A08_text.s) and 2 established real
 * signatures already confirmed elsewhere in this codebase
 * (fn_801402A8/Mtx44Identity - see game/DrawEngineFlush.c/game/AllocTask.c),
 * PLUS several more m2c argument-count misattributions found and fixed by
 * hand: fn_8006E3DC's 2 single-arg-looking call sites are both missing
 * their real 1st arg, `g_currentSaveSlot`, silently reused from far
 * earlier in the function (same class of bug as
 * game/OptionsLanguageSetting.c's documented ConfigurePadRepeatState case);
 * SwitchAnimChannel's call site guessed a bogus 5-arg signature (real signature
 * is 2-arg, `(ctx, mode)`, already independently confirmed by 4 other
 * callers project-wide - see include/game/SwitchAnimChannel.h); AdvanceAnimTimerAndEvaluate's
 * call site guessed 2 more bogus args on top of a wrong 2nd-arg value.
 * `fn_80069B20`/`fn_80069B6C` are now `Mtx44ToMtx33`/`Mtx33ToMtx44Alt`
 * (`Alt` because game/Mtx33ToMtx44.c already owns the plain name for a
 * different real function at a different address - see
 * game/Mtx44Mtx33Convert.c); `fn_80142330` is now decompiled alongside
 * its retail-contiguous twin `fn_801421E8` in game/BuildRotationMatrices.c;
 * `TickChampionActorManagerFrame`/`fn_8006E3DC`/`fn_80026D7C`/`SwitchAnimChannel` all have real,
 * project-wide-confirmed signatures via their own shared headers.
 * `AdvanceAnimTimerAndEvaluate` remains only signature-confirmed (its own body depends on
 * 3 more still-unclaimed keyframe-table helpers, fn_8012AD28/fn_8012A8F0/
 * fn_8012AB2C, not chased this pass).
 *
 * Re-verified pass: cases 2/3's "anchor" lookup (`&g_renderSlotHandleTable +
 * ctx[tab*8+8]*8` in a prior guess) was a genuine bug, not just a
 * coincidentally-fine scaling quirk - direct disasm at 0x800643ac and
 * 0x800644f8 shows the real address is `&g_renderSlotHandleTable + itemId*4 + 0x28`
 * (itemId = `ctx[tab*8+8]`, a byte already read the same way elsewhere in
 * this function). Since 0x28 bytes = 10 `s32` elements, and
 * `g_renderSlotHandleTable` is the SAME 640-entry `s32[]` render-slot-handle array
 * ActorEventHandlerCluster_*.c files already established (see e.g.
 * game/ActorEventHandlerCluster_8002DC24.c's own comment) - not a
 * separate single-pointer "per-item render-slot table" as this file
 * previously declared it - the real expression is just
 * `g_renderSlotHandleTable[itemId + 10]`, no `M2C_FIELD`/`+0x28` needed. Fixing the
 * extern's type from `void *` to `s32[]` also fixed a real codegen
 * side effect: MWCC was treating the old 4-byte `void *` declaration as
 * small-data-eligible and emitting an out-of-range `R_PPC_EMB_SDA21`
 * relocation for it (`&g_renderSlotHandleTable` is ~0x40F68 bytes from both
 * _SDA_BASE_ and _SDA2_BASE_, far outside the +-32KB reach) instead of
 * retail's real `lis`/`addi` pair - fixed as a side effect of using the
 * project's own established array type. Raised this function's own fuzzy
 * match 51.52% -> 52.68% (no other function regressed). This also
 * reconciles part of the "2 usages not reconciled" open question noted in
 * game/LevelStateUpdate.c's own `g_renderSlotHandleTable` comment - ShopState.c and
 * ShopStateUpdate.c still use the old `extern void *g_renderSlotHandleTable` local
 * declaration and haven't been re-checked against the array type this
 * pass.
 *
 * UPDATED (byte-level pass via tools/elfutil.py diff_symbol/raw_bytes_match,
 * ground truth over fuzzy_match_percent throughout): 52.68% -> 58.10%
 * fuzzy, object size 0x1330 vs retail's real 0x16FC (still NonMatching,
 * this function is too large for one pass to close fully). 3 real,
 * confirmed fixes landed:
 *  1) The paired-single position-blend (see above) transcribed as a real
 *     `asm{}` block, which also fixed a genuine bogus-4th-field bug (see
 *     that block's own comment).
 *  2) `g_currentSaveSlot` was cached into one local (`saveSlot`) at
 *     function entry and reused everywhere - real retail disasm shows it
 *     reloaded fresh via `@sda21` at multiple points through the function
 *     instead (confirmed via relocation-count diff: retail has 8 distinct
 *     `g_currentSaveSlot` relocations, the cached-local version only had
 *     1). Removed the local, every use now references `g_currentSaveSlot`
 *     directly - same bug class as this project's other "redundant reload,
 *     not shared cache" fixes this session (game/ShopStateUpdate.c's
 *     `MaybeForwardSimpleEvent1` note). NOTE: this compile now reloads it
 *     18 times (more than retail's 8) - closer to retail's real
 *     non-cached shape than the single-cache version, but not yet an exact
 *     match; the remaining gap is register-allocation/scheduling policy
 *     (accepted residual, not chased further).
 *  3) The post-switch "item price/afford state" block was NOT the single
 *     `if (ctx->3 != 3) { <fn_8006E3DC-gated 3-way> } else { item->1=3; }`
 *     a prior guess assumed. Real disasm (0x80064b64-0x80064c2c) gates on
 *     `ctx->3 == 3` for the item->1=3 case, and its "else" side is itself
 *     split on `ctx->2` into 2 STATICALLY separate (byte-identical)
 *     `fn_8006E3DC(g_currentSaveSlot, item->0)`-then-threshold blocks -
 *     confirmed via `find_bl_callers`: this function has 5 real
 *     `fn_8006E3DC` call sites total, not 4 (the prior single-call-site
 *     version was missing one). `ctx->2` doesn't change the outcome (both
 *     branches compute the same result) but is reproduced verbatim since
 *     retail's own compiled code genuinely branches on it rather than
 *     folding the duplicate away.
 * UPDATED 2026-09-06 (session 2): 58.10% -> 77.09% fuzzy, object size
 * closed from 0x1330 (976 bytes SHORT of retail's real 0x16FC) to 0x16A8
 * (only 84 bytes short) via 3 real structural fixes, all found by
 * disassembling retail's real prologue/body directly (`python -c
 * "...section_by_name/disasm..."` over `build/GKREB2/obj/game/
 * ShopMenuGrid.o`'s own `.text`, which is exactly this one symbol at
 * offset 0 - gives real function-relative addresses matching objdiff's
 * own branch-target hex, unlike trying to align a 2-column diff by line
 * count):
 *  1) CONFIRMED REAL BRANCH-DUPLICATION BUG (the dominant fix - alone
 *     responsible for the vast majority of the 976-byte gap): the
 *     highlight-quantize `for(i<4)`/`selected!=0` pair AND the entire
 *     `switch(ctx->3)` 6-field highlight-ease block were each written as
 *     "compute all deltas, then ONE shared clamp+quantize-to-byte tail"
 *     - clean, DRY C, but structurally wrong. Direct disasm
 *     (0x800648c0-0x80064960 for the small pair, 0x80063e3c-0x800651d8
 *     for the big switch) shows retail inlines the clamp-then-quantize-
 *     then-store step INSIDE every branch/case, duplicated once per
 *     branch (case 0's if/else each get their own full copy of all 4
 *     fields' clamp+quantize, converging on a shared tail ONLY for the
 *     2 fields computed identically either way; cases 1/2/3 each inline
 *     all 6 fields with zero sharing - 24 quantize sites total, not 6).
 *     Rewrote both blocks to duplicate the clamp+quantize per-branch,
 *     matching retail exactly (see each block's own inline comment).
 *  2) A SEPARATE branch-duplication+expression-form bug in the "16
 *     near-identical ease field toward 0" block (was written as "7 pairs"
 *     via a `for` loop over a `static const s32 offs[7]` table plus 9
 *     more hand-duplicated statements): real retail disasm
 *     (0x80064adc-0x80064b74) is a real 16x fully-unrolled sequence with
 *     NO loop and NO array at all - a `for`-over-array port compiles to a
 *     completely different shape (MWCC hoists the array's element values
 *     into extra callee-saved GPRs at function ENTRY, visible as a bogus
 *     `offs$267`-referencing prologue insert). Also fixed the expression
 *     form itself: `-((factor*v) - v)` compiles to a separate
 *     fmuls+fsubs+fneg, while the algebraically-identical `v - factor*v`
 *     (since `-(a*b-c) == c-a*b`) matches retail's real single fused
 *     `fnmsubs` instruction, once per field.
 *  3) Retail's real prologue caches 3 heavily-reused `.sdata2` float
 *     constants (`one`=1.0f/`lbl_8029DCD4`, `easeFactor`=`lbl_8029DD40`,
 *     `wrapDelta`=`lbl_8029DD90`) into callee-saved FP registers (f29/
 *     f31/f28) ONCE, before the per-player loop even starts - confirmed
 *     via the real prologue saving 4 FP registers (f28-f31), not the 1
 *     (f31) a compile without this caching produces, AND via the exact
 *     same 16-byte dynamic-stack-realignment prologue shape (`clrlwi/
 *     subfic/stwux`) this file's own comment used to flag as "not yet
 *     root-caused" - it was caused by the local `tmp0`-`tmp3` Mtx44
 *     scratch buffers needing `__attribute__((aligned(16)))` (this
 *     project's established convention, see game/DrawItemListSetup.c),
 *     now added. Declared `one`/`easeFactor`/`wrapDelta` as real function-
 *     top locals initialized before the loop, replacing ~23 scattered
 *     direct `lbl_XXX` references throughout the switch/blocks below.
 * RE-TRIED (2026-09-06) and did NOT help, reverted: caching
 * `g_currentSaveSlot` into a function-top local the same way (retail's
 * prologue DOES preload it once into r30, suggesting this might also
 * apply) - empirically regressed the object size further (0x1678, 132
 * bytes short, worse than the direct-reference version's 84) confirming
 * this session 1 already-documented finding (direct reference, ~18
 * reloads, is closer to retail's real shape than a single function-wide
 * cache) - NOT a contradiction of finding (3) above, since `g_currentSave
 * Slot` is a `void *` GLOBAL/BSS pointer read repeatedly across widely-
 * separated call sites (getting reloaded after intervening clobbers),
 * while the 3 floats above are `.sdata2` CONSTANTS with no aliasing risk
 * at all - the two cases are not analogous despite both appearing
 * "preloaded at entry" in retail's own prologue.
 * UPDATED 2026-09-06 (session 3): found 2 more real redundant-reload
 * bugs via the same static per-symbol usage-count audit technique -
 * case 2's `else if (ctx->0x310 < lbl_8029DCF0) {...}` branch reloaded
 * `lbl_8029DCF4` separately for its 2 stores (fixed with a local
 * `delta`, matching the earlier `one`/`easeFactor`/`wrapDelta` pattern);
 * more subtly, `lbl_8029DCF0` ITSELF was reloaded a 3rd time in the
 * final `else` branch's own 2 uses, even though retail's disasm shows
 * it's loaded exactly ONCE, for the `else if` condition test, with that
 * same register (f6) surviving untouched all the way into the `else`
 * branch (nothing between the test and the `else` body clobbers it).
 * Fixed by restructuring `if/else-if/else` into a nested `if { } else {
 * threshold = ...; if { } else { } }` - not just a `retail=1,ours=1`
 * local-cache-in-place fix, since the LIVE RANGE (and thus the load's
 * conditional timing) needed to span both the condition test and the
 * final `else` branch, not just the `else if` body. Same 3 identical
 * symbols (`lbl_8029DCF0`/`lbl_8029DCF4`) closed to their exact real
 * retail counts (1/1) with this pair of fixes; case 3's sibling `else if`
 * does NOT need the same treatment (its own `else` branch never
 * references the loop's shared constant at all, confirmed via the same
 * audit - a real, not just apparent, structural difference between the
 * two cases). fuzzy_match_percent essentially unchanged (77.06% ->
 * 77.00%, within the usual branch-offset-shift noise for a size-neutral
 * register-count fix) but the object's real relocations now match
 * retail's exact symbol-usage counts for both constants - a genuine
 * correctness improvement raw_bytes_match/fuzzy_match_percent alone
 * can't fully capture at this function's size.
 * Remaining ~84-byte gap: small residual one-sided disasm chunks (an
 * indexed-vs-immediate-offset addressing choice in case 8's counter-
 * increment block, and `selected` re-derived fresh vs reused from its own
 * cached local at one `if` check) - real register/addressing-mode
 * tie-breaks, not further chased this pass. Also confirmed (via a static
 * per-symbol usage-count audit, retail vs ours) 3 sites where this
 * function's `(f32)(intExpr)` casts (the `tab*0x61+0x4C`-style
 * s32-to-float conversions in case 7) resolve to an anonymous MWCC pool
 * label (`@425`) instead of retail's real named `lbl_8029DD98` int-to-
 * float magic-double bias constant - this is the SAME project-wide,
 * already-investigated compiler-idiom class documented in
 * game/FloatSplitUtil.c/game/DrawText.c's own comments: manually
 * reconstructing retail's real union-based bit-trick to reference the
 * named constant explicitly gets the STRUCTURE right but regresses the
 * match (MWCC's fp_contract fusion of the double-subtract-then-narrow
 * into one `fsubs` is sensitive to source shape in a way not reverse-
 * engineered there) - not re-attempted here for the same documented
 * reason, kept as the plain cast. Plus the `jumptable_8016BBCC`
 * vs an anonymous compiler-local jump-table symbol naming difference
 * (same class of objdiff-cli symbol-identity false-positive documented in
 * kero_worktree_process_safety_playbook's sibling verification-discipline
 * memory - the real jump table's own byte content, game/sweep_data/
 * sweep_data_8016A5F8.c's `jumptable_8016BBCC`, was independently
 * confirmed correct in an earlier pass and not re-chased here).
 * UPDATED 2026-09-10: found 1 more real branch-duplication bug (same
 * class as the session-2 fixes above, missed by that pass) - the
 * per-frame `pad0 = (playerIndex > 0) ? UpdatePadSystem(0) :
 * g_padStatus;` followed by a single shared `arg0->0x20 = pad0;` store
 * is clean C, but retail's disasm duplicates the store into each branch
 * instead (`stw r3, 0x20(r27)` right after the `bl UpdatePadSystem` in
 * one arm, `stw r0, 0x20(r27)` right after the `g_padStatus` load in the
 * other). Fixed by duplicating the store into both arms. Small fuzzy
 * move (77.00% -> 77.17%, this function is large enough that any single
 * fix this deep into the body barely registers), but a real, confirmed
 * bug - the configure.py entry's own "52.68% -> 58.10%" citation is
 * stale (this file's own comment above already reached 77%+ two
 * sessions ago); fixed there too this pass.
 */
void MaybeUpdateShopMenuGrid(void *arg0, s32 arg1) {
    extern s32 g_gameStateFlags;
    extern s16 g_nextGameStateIndex;
    extern s8 lbl_8029C0C4;
    extern void *g_currentSaveSlot;
    extern PadSlot *g_padStatus;
    /* .bss render-slot-handle array (640 s32 entries, 0xA00 bytes total) -
     * the SAME array ActorEventHandlerCluster_*.c already established as
     * `extern s32 g_renderSlotHandleTable[]` (see e.g. game/ActorEventHandlerCluster_8002DC24.c's
     * own comment: "a real .bss array, 0xA00 bytes = 640 s32 entries").
     * This function's own real disasm confirms it: `&g_renderSlotHandleTable +
     * itemId*4 + 0x28` is just `&g_renderSlotHandleTable[itemId + 10]` (0x28/4 = 10)
     * - a flat index into the SAME array, not a separate "+0x28 field of
     * a per-item struct" as a prior guess in this file assumed. Slot
     * [itemId+10]'s value is itself a render-slot handle/pointer (cast to
     * `void *` below), later dereferenced for ITS OWN +0x3C field - see
     * `anchor` below. */
    extern s32 g_renderSlotHandleTable[];
    extern u8 lbl_8016B738[0x24]; /* .data, 3 x 0xC-byte per-tab camera-target records */

    extern f32 lbl_8029DCD4, lbl_8029DCE0, lbl_8029DCE4, lbl_8029DCE8, lbl_8029DCEC;
    extern f32 lbl_8029DCF0, lbl_8029DCF4, lbl_8029DCF8, lbl_8029DCFC;
    extern f32 lbl_8029DD00, lbl_8029DD04, lbl_8029DD08, lbl_8029DD0C, lbl_8029DD10;
    extern f32 lbl_8029DD14, lbl_8029DD18, lbl_8029DD1C, lbl_8029DD20, lbl_8029DD24;
    extern f32 lbl_8029DD28, lbl_8029DD2C, lbl_8029DD30, lbl_8029DD34, lbl_8029DD38;
    extern f32 lbl_8029DD3C, lbl_8029DD40, lbl_8029DD44, lbl_8029DD48, lbl_8029DD4C;
    extern f32 lbl_8029DD50, lbl_8029DD54, lbl_8029DD58, lbl_8029DD5C, lbl_8029DD60;
    extern f32 lbl_8029DD64, lbl_8029DD68, lbl_8029DD6C, lbl_8029DD70, lbl_8029DD74;
    extern f32 lbl_8029DD78, lbl_8029DD7C, lbl_8029DD80, lbl_8029DD84, lbl_8029DD88;
    extern f32 lbl_8029DD8C, lbl_8029DD90;

    s32 playerIndex;
    void *ctx;
    void *pad;
    PadSlot *pad0;
    s32 inputBits;
    s32 x, y;
    u8 mode;
    s32 i;
    void *item;
    f32 one, easeFactor, wrapDelta;

    /* Local Mtx44/quaternion-ish scratch used only by mode 6's camera-pan
     * animation below - real per-field layout not independently resolved. */
    u8 tmp0[0x40] __attribute__((aligned(16)));
    u8 tmp1[0x40] __attribute__((aligned(16)));
    u8 tmp2[0x40] __attribute__((aligned(16)));
    u8 tmp3[0x40] __attribute__((aligned(16)));

    /* These 3 constants are cached into callee-saved FP registers (f29/
     * f31/f28) ONCE here, before the per-player loop even starts, and
     * reused for the whole function - confirmed via direct disasm of the
     * real prologue (0x80063f84-0x80063fd0): retail loads `one`/
     * `easeFactor`/`wrapDelta` right after the register-save sequence,
     * not at each individual use site. `one` (1.0f) alone is referenced
     * ~20 times throughout this function (every clamp-to-max site), so
     * MWCC's real compile keeps it resident across the entire loop rather
     * than reloading it from .sdata2 at each site - this ALSO explains
     * why this function's real prologue saves 4 FP registers (f28-f31),
     * not the 1 (f31) a compile without this caching produces. */
    one = lbl_8029DCD4;
    easeFactor = lbl_8029DD40;
    wrapDelta = lbl_8029DD90;

    for (playerIndex = 0; playerIndex < arg1; playerIndex++) {
        if (playerIndex > 0) {
            pad0 = UpdatePadSystem(0);
            M2C_FIELD(arg0, void **, 0x20) = pad0;
        } else {
            pad0 = g_padStatus;
            M2C_FIELD(arg0, void **, 0x20) = pad0;
        }
        M2C_FIELD(arg0, void **, 0x24) = UpdatePadSystem(1);
        M2C_FIELD(arg0, void **, 0x28) = UpdatePadSystem(2);
        M2C_FIELD(arg0, void **, 0x2C) = UpdatePadSystem(3);

        pad = M2C_FIELD(arg0, void **, 0x20);
        inputBits = M2C_FIELD(pad, s32 *, 8); /* PadSlot.trg */

        if ((s8) M2C_FIELD(pad, u8 *, 0xE) < -0x1E) { /* prevStickX */
            if (M2C_FIELD(arg0, s32 *, 0x30) == 0) {
                inputBits |= PAD_BUTTON_LEFT;
            }
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) ((s8) M2C_FIELD(pad, u8 *, 0xE) + M2C_FIELD(arg0, s32 *, 0x30) + 0x1E);
        } else if ((s8) M2C_FIELD(pad, u8 *, 0xE) > 0x1E) {
            if (M2C_FIELD(arg0, s32 *, 0x30) == 0) {
                inputBits |= PAD_BUTTON_RIGHT;
            }
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (((s8) M2C_FIELD(pad, u8 *, 0xE) + M2C_FIELD(arg0, s32 *, 0x30)) - 0x1E);
        } else {
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }

        if ((s8) M2C_FIELD(pad, u8 *, 0xF) < -0x1E) { /* prevStickY */
            if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
                inputBits |= PAD_BUTTON_DOWN;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) ((s8) M2C_FIELD(pad, u8 *, 0xF) + M2C_FIELD(arg0, s32 *, 0x34) + 0x1E);
        } else if ((s8) M2C_FIELD(pad, u8 *, 0xF) > 0x1E) {
            if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
                inputBits |= PAD_BUTTON_UP;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (((s8) M2C_FIELD(pad, u8 *, 0xF) + M2C_FIELD(arg0, s32 *, 0x34)) - 0x1E);
        } else {
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }

        x = M2C_FIELD(arg0, s32 *, 0x30);
        if (x < -0x1F4) {
            inputBits |= PAD_BUTTON_LEFT;
            M2C_FIELD(arg0, s32 *, 0x30) = x + 0xC8;
        } else if (x > 0x1F4) {
            inputBits |= PAD_BUTTON_RIGHT;
            M2C_FIELD(arg0, s32 *, 0x30) = x - 0xC8;
        }
        y = M2C_FIELD(arg0, s32 *, 0x34);
        if (y < -0x1F4) {
            inputBits |= PAD_BUTTON_DOWN;
            M2C_FIELD(arg0, s32 *, 0x34) = y + 0xC8;
        } else if (y > 0x1F4) {
            inputBits |= PAD_BUTTON_UP;
            M2C_FIELD(arg0, s32 *, 0x34) = y - 0xC8;
        }

        mode = M2C_FIELD(arg0, u8 *, 0);
        switch (mode) {
        case SHOP_GRID_MODE_IDLE: /* idle - awaiting input */
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x17B);
                g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            } else if (inputBits & PAD_BUTTON_X) {
                MaybePlayUISound(0x187);
                lbl_8029C0C4 = 1;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_PICWICK;
            } else if (inputBits & PAD_BUTTON_A) {
                item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8);
                if (M2C_FIELD(item, u8 *, 9) == 0) {
                    u16 price = M2C_FIELD(item, u16 *, 0xE);
                    M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) = M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) - price;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_2;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCE0;
                    M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                    SwitchAnimChannel(M2C_FIELD(arg0, void **, 0x700), 3);
                } else {
                    MaybePlayUISound(0x17C);
                }
            } else {
                if (inputBits & PAD_BUTTON_UP) {
                    if (M2C_FIELD(arg0, u8 *, 2) != 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 0;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (M2C_FIELD(arg0, u8 *, 2) == 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_LEFT) {
                    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) - 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_RIGHT) {
                    if (M2C_FIELD(arg0, u8 *, 1) < 2) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) + 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_1:
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            } else {
                u32 price = M2C_FIELD(g_currentSaveSlot, u32 *, 0x70);
                if (M2C_FIELD(arg0, u32 *, 4) > price) {
                    MaybePlayUISound(0x42);
                    M2C_FIELD(arg0, u32 *, 4) = M2C_FIELD(arg0, u32 *, 4) - 0x64;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCEC;
                } else {
                    M2C_FIELD(arg0, u32 *, 4) = price;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCE0;
                    M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_IDLE;
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_2: {
            u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
            void *anchor = (void *) g_renderSlotHandleTable[itemId + 10];
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
                if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                    MaybePlayUISound(0x3F);
                }
            } else {
                /* retail loads lbl_8029DCF0 ONCE (for the `< threshold`
                 * test below) and reuses the SAME register in the final
                 * `else` branch's own 2 uses (disasm-confirmed - 1 lfs
                 * total across all of this if/else-if/else, not 3) -
                 * restructured as a nested if/else (instead of else-if)
                 * so `threshold`'s scope/live-range matches retail's real
                 * conditional-load timing (only evaluated when the first
                 * branch above is false, unlike a function-top cache). */
                f32 threshold = lbl_8029DCF0;

                if (M2C_FIELD(arg0, f32 *, 0x310) < threshold) {
                    /* retail loads lbl_8029DCF4 ONCE and reuses the
                     * register for both stores (disasm-confirmed - 1 lfs,
                     * not 2). */
                    f32 delta = lbl_8029DCF4;

                    M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) + delta;
                    M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - delta;
                } else {
                    M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + (threshold - M2C_FIELD(arg0, f32 *, 0x310));
                    M2C_FIELD(arg0, f32 *, 0x310) = threshold;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCF8;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_3;
                    M2C_FIELD(arg0, f32 *, 0x314) = lbl_8029DCE4;
                    M2C_FIELD(arg0, f32 *, 0x2F0) = lbl_8029DCFC;
                    M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD00;
                    M2C_FIELD(arg0, f32 *, 0x2F8) = lbl_8029DD04;
                    M2C_FIELD(arg0, f32 *, 0x2FC) = one;
                    M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD08;
                    M2C_FIELD(arg0, f32 *, 0xB4) = lbl_8029DD0C;
                    M2C_FIELD(arg0, f32 *, 0xB0) = lbl_8029DCE4;
                    M2C_FIELD(arg0, u8 *, 0xA5) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                }
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_3: {
            void *anchor;
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + lbl_8029DD10;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > lbl_8029DD14) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - lbl_8029DD14;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + lbl_8029DD18;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD1C) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD1C;
            }
            {
                u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                anchor = (void *) g_renderSlotHandleTable[itemId + 10];
            }
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            } else if (M2C_FIELD(arg0, f32 *, 0x310) > lbl_8029DCE4) {
                /* retail loads lbl_8029DCF4 ONCE and reuses the register
                 * for both stores (disasm-confirmed - 1 lfs, not 2). */
                f32 delta = lbl_8029DCF4;

                M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - delta;
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + delta;
            } else {
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x310);
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_4;
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                MaybePlayUISound(0x46);
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + lbl_8029DD20;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= lbl_8029DD24) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD24;
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_4:
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + lbl_8029DD10;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > lbl_8029DD14) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - lbl_8029DD14;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + lbl_8029DD18;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD28) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD28;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD2C;
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_5;
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + lbl_8029DD20;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= lbl_8029DD24) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD24;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_5:
            M2C_FIELD(arg0, f32 *, 0xB4) = (lbl_8029DD30 * (lbl_8029DD34 - M2C_FIELD(arg0, f32 *, 0xB4))) + M2C_FIELD(arg0, f32 *, 0xB4);
            M2C_FIELD(arg0, f32 *, 0xB0) = M2C_FIELD(arg0, f32 *, 0xB0) + lbl_8029DD38;
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + M2C_FIELD(arg0, f32 *, 0xB0);
            M2C_FIELD(arg0, f32 *, 0xA8) = -((lbl_8029DD3C * (easeFactor * M2C_FIELD(arg0, f32 *, 0xA8)) * lbl_8029DCE8) - M2C_FIELD(arg0, f32 *, 0xA8));
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD44) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD44;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD48;
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_CAMERA_PAN;
            }
            break;
        case SHOP_GRID_MODE_CAMERA_PAN:
            Mtx33ToMtx44Alt(tmp3, (u8 *) arg0 + 0x38);
            fn_80142330((f32 (*)[4]) tmp2, lbl_8029DD4C, lbl_8029DCE4, lbl_8029DCE4);
            fn_801402A8(tmp1, tmp3, tmp2);
            Mtx44ToMtx33(tmp1, (u8 *) arg0 + 0x38);
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + lbl_8029DD50;
            M2C_FIELD(arg0, f32 *, 0x2F8) = M2C_FIELD(arg0, f32 *, 0x2F8) - lbl_8029DD54;
            M2C_FIELD(arg0, f32 *, 0x2FC) = M2C_FIELD(arg0, f32 *, 0x2FC) + lbl_8029DD58;
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                Mtx44Identity((f32 (*)[4]) tmp0);
                Mtx44ToMtx33(tmp0, (u8 *) arg0 + 0x38);
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD5C;
                M2C_FIELD(arg0, f32 *, 0x2F8) = lbl_8029DD10;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD48;
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_7;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_7:
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD60;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    u8 tab = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 8);
                    s32 counterOff = tab + 0x1E;
                    void *slot = (u8 *) arg0 + tab * 4;
                    if (M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) != 0) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = tab;
                        M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (tab * 0x61 + 0x4C);
                        M2C_FIELD(arg0, f32 *, 0xA0) = lbl_8029DD64;
                    }
                    M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) = M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x61 + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = lbl_8029DD68;
                    M2C_FIELD(slot, f32 *, 0x70) = (f32) (0x1E0 - (tab * 0x61 + 0x4C));
                    M2C_FIELD(slot, f32 *, 0x90) = lbl_8029DD6C;
                } else {
                    s32 tab = -1;
                    if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x19) == 0) {
                        tab = 0;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1A) == 0) {
                        tab = 1;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1B) == 0) {
                        tab = 2;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1C) == 0) {
                        tab = 3;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1D) == 0) {
                        tab = 4;
                    }
                    M2C_FIELD(arg0, s32 *, 0x308) = tab;
                    M2C_FIELD(g_currentSaveSlot, u8 *, tab + 0x19) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x3D + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = lbl_8029DD70;
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x5C) = (f32) (0x1E0 - (tab * 0x3D + 0x42));
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x7C) = lbl_8029DD74;
                }
                if (M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) < 0x32) {
                    M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) = M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) + 1;
                    if (M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) >= 0x32) {
                        fn_80026D7C(0x2F);
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x310) = one;
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_8;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_8:
            M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - lbl_8029DD78;
            M2C_FIELD(arg0, f32 *, 0x2F0) = ((lbl_8029DCFC - M2C_FIELD(arg0, f32 *, 0x300)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x300);
            M2C_FIELD(arg0, f32 *, 0x2F4) = ((lbl_8029DD5C - M2C_FIELD(arg0, f32 *, 0x304)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x304);
            M2C_FIELD(arg0, f32 *, 0x2F8) = (lbl_8029DD80 * M2C_FIELD(arg0, f32 *, 0x310)) + lbl_8029DD7C;
            M2C_FIELD(arg0, f32 *, 0x2FC) = (lbl_8029DD84 * M2C_FIELD(arg0, f32 *, 0x310)) + one;
            if (M2C_FIELD(arg0, f32 *, 0x310) <= lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    s32 off = (M2C_FIELD(arg0, u8 *, 1) * 8) + 8 + 0x31E;
                    M2C_FIELD(arg0, u8 *, off) = M2C_FIELD(arg0, u8 *, off) + 1;
                } else {
                    M2C_FIELD(arg0, u8 *, M2C_FIELD(arg0, s32 *, 0x308) + 0x318) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                    M2C_FIELD(arg0, u8 *, 0x31D) = M2C_FIELD(arg0, u8 *, 0x31D) + 1;
                }
                M2C_FIELD(arg0, s8 *, 8) = 1;
                M2C_FIELD(arg0, s16 *, 0xE) = 0x3E8;
                M2C_FIELD(arg0, u8 *, 0xB) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x1F);
                M2C_FIELD(arg0, s8 *, 0x10) = 0;
                M2C_FIELD(arg0, s16 *, 0x16) = 0x1F4;
                M2C_FIELD(arg0, u8 *, 0x13) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x1E);
                M2C_FIELD(arg0, s8 *, 0x18) = 2;
                M2C_FIELD(arg0, s16 *, 0x1E) = 0x12C;
                M2C_FIELD(arg0, u8 *, 0x1B) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x20);
                M2C_FIELD(arg0, u8 *, 3) = 0;
                if (M2C_FIELD(arg0, u8 *, 0x31D) >= 5) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 1;
                    M2C_FIELD(arg0, u8 *, 2) = 1;
                }
                if (fn_8006E3DC(g_currentSaveSlot, 0) >= 0x63 && fn_8006E3DC(g_currentSaveSlot, 1) >= 0x63 && fn_8006E3DC(g_currentSaveSlot, 2) >= 0x63) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 2;
                    M2C_FIELD(arg0, u8 *, 2) = 0;
                }
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_1;
            }
            break;
        }

        /* Real disasm at 0x80064b64-0x80064c2c: this is NOT a single
         * `if (ctx->3 != 3) { <call> } else { item->1 = 3; }` shape - the
         * real gate is `ctx->3 == 3` for the item->1=3 case, and the
         * "else" side is itself split on `ctx->2` into 2 STATICALLY
         * separate, byte-identical `fn_8006E3DC(g_currentSaveSlot,
         * item->0)`-then-threshold blocks (2 real, distinct `bl
         * fn_8006E3DC` call sites, not 1 - confirmed via
         * find_bl_callers: this function has 5 real call sites total, not
         * 4, the 4th/5th being exactly this duplicated pair). `ctx->2`
         * doesn't change the OUTCOME here (both branches compute the
         * exact same thing) - reproduced verbatim anyway since retail's
         * own compiled code genuinely does this, not simplified away. */
        item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8) + 8;
        if (M2C_FIELD(arg0, u8 *, 3) == 3) {
            M2C_FIELD(item, s8 *, 1) = 3;
        } else if (M2C_FIELD(arg0, u8 *, 2) != 0) {
            if (fn_8006E3DC(g_currentSaveSlot, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        } else {
            if (fn_8006E3DC(g_currentSaveSlot, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        }

        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            u8 *slot = arg0;
            s32 selected = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 9);

            /* CONFIRMED REAL BRANCH-DUPLICATION BUG (see
             * kero_branch_duplication_pattern memory), direct disasm at
             * 0x800648c0-0x80064960: retail inlines the quantize-and-
             * store (`(s8)(lbl_8029DD88 * value)`) INSIDE each branch of
             * the if(i==selected)/else, then branches PAST the other
             * branch - it does NOT share one quantize step after the
             * if/else joins. Same for the selected!=0/else pair below. */
            for (i = 0; i < 4; i++) {
                if (i == selected) {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) + lbl_8029DCE0;
                    if (M2C_FIELD(slot, f32 *, 0xF0) > one) {
                        M2C_FIELD(slot, f32 *, 0xF0) = one;
                    }
                    M2C_FIELD(arg0, s8 *, i + 0xE4) = (s8) (lbl_8029DD88 * M2C_FIELD(slot, f32 *, 0xF0));
                } else {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) - lbl_8029DCE0;
                    if (M2C_FIELD(slot, f32 *, 0xF0) < lbl_8029DCE4) {
                        M2C_FIELD(slot, f32 *, 0xF0) = lbl_8029DCE4;
                    }
                    M2C_FIELD(arg0, s8 *, i + 0xE4) = (s8) (lbl_8029DD88 * M2C_FIELD(slot, f32 *, 0xF0));
                }
                slot += 4;
            }

            if (selected != 0) {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x100) > one) {
                    M2C_FIELD(arg0, f32 *, 0x100) = one;
                }
                M2C_FIELD(arg0, s8 *, 0xE8) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x100));
            } else {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) - lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x100) < lbl_8029DCE4) {
                    M2C_FIELD(arg0, f32 *, 0x100) = lbl_8029DCE4;
                }
                M2C_FIELD(arg0, s8 *, 0xE8) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x100));
            }
        }

        /* 4 pairs of highlight-ease fields (0x104/0x108/0x114/0x118),
         * direction driven by ctx+0x3's real 0-3 sub-mode.
         *
         * CONFIRMED REAL BRANCH-DUPLICATION BUG (see
         * kero_branch_duplication_pattern memory) via direct disasm at
         * 0x80063e3c-0x800648b4 (case 0's own `if(ctx->2)`/else) through
         * 0x800651d8 (end of case 3): retail does NOT compute all 6
         * deltas then defer to one shared post-switch clamp+quantize
         * block - it inlines the clamp-then-quantize-then-store
         * (`(s8)(lbl_8029DD88 * value)`, stored to the field's own
         * 0xE9-0xEE byte) INLINE right after each field's own delta,
         * DUPLICATED once per case (case 0's if/else each get their own
         * copy for 0x104/0x108/0x114/0x118, converging on a shared tail
         * for 0x10C/0x110 only - matching the fact those two are computed
         * identically either way; cases 1/2/3 each inline all 6 fields
         * with zero sharing). A single shared block after the switch
         * (this file's old shape) is semantically equivalent but
         * structurally wrong - real retail duplicates the quantize step
         * 24 times total (4 cases x 6 fields, case 0 counted twice for
         * its if/else), not 6. */
        switch (M2C_FIELD(arg0, u8 *, 3)) {
        case 0:
            if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
                if (M2C_FIELD(arg0, f32 *, 0x104) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x104) = lbl_8029DCE4;
                M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x108) > one) M2C_FIELD(arg0, f32 *, 0x108) = one;
                M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCF8;
                if (M2C_FIELD(arg0, f32 *, 0x114) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x114) = lbl_8029DCE4;
                M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x118) > one) M2C_FIELD(arg0, f32 *, 0x118) = one;
                M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));
            } else {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x104) > one) M2C_FIELD(arg0, f32 *, 0x104) = one;
                M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
                if (M2C_FIELD(arg0, f32 *, 0x108) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x108) = lbl_8029DCE4;
                M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x114) > one) M2C_FIELD(arg0, f32 *, 0x114) = one;
                M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCF8;
                if (M2C_FIELD(arg0, f32 *, 0x118) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x118) = lbl_8029DCE4;
                M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));
            }
            /* shared tail: identical either way, retail converges here */
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x10C) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x10C) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x110) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x110) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x110));
            break;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x104) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x104) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + lbl_8029DD2C;
            if (M2C_FIELD(arg0, f32 *, 0x108) > one) M2C_FIELD(arg0, f32 *, 0x108) = one;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x10C) > one) M2C_FIELD(arg0, f32 *, 0x10C) = one;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x110) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x110) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x114) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x114) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + lbl_8029DD2C;
            if (M2C_FIELD(arg0, f32 *, 0x118) > one) M2C_FIELD(arg0, f32 *, 0x118) = one;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        case 2:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + lbl_8029DD2C;
            if (M2C_FIELD(arg0, f32 *, 0x104) > one) M2C_FIELD(arg0, f32 *, 0x104) = one;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x108) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x108) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x10C) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x10C) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x110) > one) M2C_FIELD(arg0, f32 *, 0x110) = one;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + lbl_8029DD2C;
            if (M2C_FIELD(arg0, f32 *, 0x114) > one) M2C_FIELD(arg0, f32 *, 0x114) = one;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x118) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x118) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        case 3:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x104) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x104) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
            if (M2C_FIELD(arg0, f32 *, 0x108) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x108) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x10C) > one) M2C_FIELD(arg0, f32 *, 0x10C) = one;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + lbl_8029DCE0;
            if (M2C_FIELD(arg0, f32 *, 0x110) > one) M2C_FIELD(arg0, f32 *, 0x110) = one;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCEC;
            if (M2C_FIELD(arg0, f32 *, 0x114) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x114) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCEC;
            if (M2C_FIELD(arg0, f32 *, 0x118) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x118) = lbl_8029DCE4;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        }

        /* 16 near-identical "ease field toward 0" statements, real
         * per-field meaning unconfirmed (likely per-tab icon wobble/
         * settle). CONFIRMED REAL BUG (not just a codegen tie-break) via
         * direct disasm at 0x80064adc-0x80064b74: retail is NOT a real
         * `for` loop over a `static const s32[]` offset table - it's 16
         * fully unrolled statements with no loop/array at all (one
         * `fnmsubs f0, f31, f0, f0` per field, back to back, zero branches
         * between them). A `for`-loop-over-array port compiles into a
         * completely different shape (MWCC hoists the array's element
         * values into extra callee-saved GPRs at function entry - visible
         * as a bogus `offs$267` prologue reference), so the fix is a real
         * structural unroll, not a register-tiebreak. Rewriting the
         * expression as `v - easeFactor * v` (algebraically identical to
         * the loop body's `-((easeFactor * v) - v)`, since
         * -(a*b-c)==c-a*b) also matches retail's single fused
         * `fnmsubs`/negate-multiply-subtract instruction, instead of a
         * separate fmuls+fsubs+fneg sequence. */
        M2C_FIELD(arg0, f32 *, 0x5C) = M2C_FIELD(arg0, f32 *, 0x5C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x5C);
        M2C_FIELD(arg0, f32 *, 0x7C) = M2C_FIELD(arg0, f32 *, 0x7C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x7C);
        M2C_FIELD(arg0, f32 *, 0x60) = M2C_FIELD(arg0, f32 *, 0x60) - easeFactor * M2C_FIELD(arg0, f32 *, 0x60);
        M2C_FIELD(arg0, f32 *, 0x80) = M2C_FIELD(arg0, f32 *, 0x80) - easeFactor * M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x64) = M2C_FIELD(arg0, f32 *, 0x64) - easeFactor * M2C_FIELD(arg0, f32 *, 0x64);
        M2C_FIELD(arg0, f32 *, 0x84) = M2C_FIELD(arg0, f32 *, 0x84) - easeFactor * M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x68) = M2C_FIELD(arg0, f32 *, 0x68) - easeFactor * M2C_FIELD(arg0, f32 *, 0x68);
        M2C_FIELD(arg0, f32 *, 0x88) = M2C_FIELD(arg0, f32 *, 0x88) - easeFactor * M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x6C) = M2C_FIELD(arg0, f32 *, 0x6C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x6C);
        M2C_FIELD(arg0, f32 *, 0x8C) = M2C_FIELD(arg0, f32 *, 0x8C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x8C);
        M2C_FIELD(arg0, f32 *, 0x70) = M2C_FIELD(arg0, f32 *, 0x70) - easeFactor * M2C_FIELD(arg0, f32 *, 0x70);
        M2C_FIELD(arg0, f32 *, 0x90) = M2C_FIELD(arg0, f32 *, 0x90) - easeFactor * M2C_FIELD(arg0, f32 *, 0x90);
        M2C_FIELD(arg0, f32 *, 0x74) = M2C_FIELD(arg0, f32 *, 0x74) - easeFactor * M2C_FIELD(arg0, f32 *, 0x74);
        M2C_FIELD(arg0, f32 *, 0x94) = M2C_FIELD(arg0, f32 *, 0x94) - easeFactor * M2C_FIELD(arg0, f32 *, 0x94);
        M2C_FIELD(arg0, f32 *, 0x78) = M2C_FIELD(arg0, f32 *, 0x78) - easeFactor * M2C_FIELD(arg0, f32 *, 0x78);
        M2C_FIELD(arg0, f32 *, 0x98) = M2C_FIELD(arg0, f32 *, 0x98) - easeFactor * M2C_FIELD(arg0, f32 *, 0x98);

        /* Real inline paired-single position-blend - CONFIRMED via direct
         * disasm at 0x800655A4-0x800655F0 to be genuinely separate,
         * inline code in THIS function, not part of AdvanceAnimTimerAndEvaluate's own
         * body. Real Gekko paired-single (psq_l/ps_sub/ps_muls0/ps_add) -
         * m2c can't decode ps_* math (kero_ps_math_asm_blocks memory) -
         * hand-transcribed directly from disasm below, established
         * convention (game/HubTransitionUpdate.c's own
         * ScaleBoxAboutCenterAndDraw / game/DrawText.c's scale-about-pivot
         * transform). CONFIRMED REAL BUG fixed by this transcription: a
         * prior scalar port here blended a bogus 4TH field
         * (renderCtx+0x44, sourced from target+0xC) that doesn't exist -
         * retail's real disasm only ever touches renderCtx+0x38/+0x3C
         * (one paired-single vec2, `psq_l/psq_st ...(r3), 0, 0`) and
         * +0x40 (a lone scalar loaded/stored via the single-element `, 1,
         * 0` qs form) against target's own real 3-float (0xC-byte)
         * record - `target+0xC` doesn't exist (0xC is the record's own
         * full size), so the removed 4th line was actually reading/
         * writing the FIRST field of the NEXT tab's own record, not a
         * real 4th component of this one. This also matches
         * lbl_8016B738's own already-documented "3 x 0xC-byte per-tab
         * camera-target records" comment (3 f32 = 0xC bytes each, no 4th
         * field). */
        {
            void *renderCtx = M2C_FIELD(arg0, void **, 0x700);
            u8 *target = lbl_8016B738 + M2C_FIELD(arg0, u8 *, 1) * 0xC;

            {
                register u8 *rc = renderCtx;
                register u8 *tgt = target;
                register f32 factor = lbl_8029DD8C;
                register f32 p0, p1, d0, d1;
                asm {
                    psq_l p0, 0x38(rc), 0, 0
                    psq_l p1, 0x40(rc), 1, 0
                    psq_l d0, 0(tgt), 0, 0
                    psq_l d1, 8(tgt), 1, 0
                    ps_sub d0, d0, p0
                    ps_sub d1, d1, p1
                    ps_muls0 d0, d0, factor
                    ps_muls0 d1, d1, factor
                    ps_add p0, p0, d0
                    ps_add p1, p1, d1
                    psq_st p0, 0x38(rc), 0, 0
                    psq_st p1, 0x40(rc), 1, 0
                }
            }

            /* Real disasm shows NO fresh register load right before this
             * `bl` - f1 is still resident from the highlight-quantize
             * block above (last set for the 0xEE/dst+0x118 store), so
             * the real 2nd argument here is confirmed to be
             * `lbl_8029DD88` itself (the same highlight-quantize scale
             * constant), NOT a delta/timestep value as a prior guess
             * assumed - see AdvanceAnimTimerAndEvaluate's own header for what little of
             * its body is confirmed. */
            AdvanceAnimTimerAndEvaluate(renderCtx, lbl_8029DD88);
        }

        M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) + wrapDelta;
        while (M2C_FIELD(arg0, f32 *, 0xB8) > one) {
            M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) - one;
        }

        TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029DCE8);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029DCE8);
    }
}
