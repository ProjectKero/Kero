#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_800AD458.h"
#include "game/SetVec3.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/FadeState.h"

/**
 * @note Address: 0x8005F1A0
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Exit handler for game state 4, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun"
 * (English localization: Picwick, whose avatar appears in the screen's
 * own corner), confirmed via a real screenshot of the menu.
 */
void MaybeExitPicwickState(void) {
    M2C_UNK fn_8013FC14(s32, s32);                      /* extern */

    extern s32 lbl_8029C068;


    extern void *lbl_8029C0C0;

    M2C_FIELD(g_currentSaveSlot, s8 *, 4) = (s8) (M2C_FIELD(g_currentSaveSlot, u8 *, 6) - 1);

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    fn_8013FC14(lbl_8029C068, ((u16) M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) >> 2U) & 1);

    GameHeapFree(lbl_8029C0C0);

    lbl_8029C0C0 = 0;

}

/**
 * @note Address: 0x8005F200
 * @note Size: 0x9EC
 * @note Match: 74.29%
 *
 * Real init handler for game state 4 (see MaybeExitPicwickState above and
 * GAME_STATE_PICWICK in include/game/GameState.h) - allocates and
 * zero-fills a 0x7F4-byte UI/gameplay-parameter block (stashed in
 * lbl_8029C0C0, freed by MaybeExitPicwickState), derives two small
 * course/save-data-driven selector values from g_currentSaveSlot's own
 * save-data flag bytes (+0x19..+0x1D picks 0-5, +6..+8 picks 0-3 - real
 * meaning of either selector not independently confirmed) and stores them
 * at +0x7E6/+0x7E7, then fills a large run of 4-float (likely Vec4)
 * records at +0xCC..+0x7DC with 2 shared constants (probably a default
 * scale/identity pair - real semantics unconfirmed), before layering
 * per-slot float values pulled from a real course/item table
 * (lbl_8016A868, a real 0xC4-byte .data object - exact field layout not
 * independently confirmed) on top of parts of that same block. Finishes
 * by resetting the actor manager/font atlases, switching to the async
 * DVD-read+disc-error-polling mode for its own asset load (via
 * SetDvdReadMode(1)/SetSyncDvdRead - see game/DvdReadMode.c's own extern
 * comment for the confirmed polarity: this is NOT "force sync", the old
 * function names had it backwards), priming the first actor's
 * (`g_actorManager`'s own `+0xC` sub-object) render/sound parameters, and
 * driving the shared screen-fade overlay (g_screenFadeOverlay, see
 * game/SetScreenFadeOverlayEasingType.c) through SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType into
 * its "Picwick loading" state.
 *
 * Real logic + control flow confirmed via disasm cross-check
 * (build/GKREB2/asm/auto_01_8005F200_text.s) and tools/m2c first-cut; 2
 * real m2c argument-count bugs fixed by hand: memset's dropped
 * destination-pointer argument, and FadeUpPicwickOverlay's spurious 2nd pointer
 * argument (real disasm shows r4 dead - holding an unrelated
 * magic-double conversion constant, not a real argument - at every one of
 * its 3 call sites here; same class of m2c misattribution already
 * confirmed for ConfigurePadRepeatState's spurious 5th argument in
 * game/OptionsLanguageSetting.c, so the 4-arg-only call below matches
 * that established real signature too).
 *
 * NonMatching: the repeating-record fill loops' exact MWCC -O4 unroll
 * shape (7x16 + remainder for the first array, 2x6 + remainder for the
 * third) was not reproduced instruction-for-instruction this pass -
 * logic and addressing confirmed correct via disasm, not the codegen
 * shape. UPDATE 2026-09-05: the first array's mtctr-count claim above was
 * WRONG - re-verified via a real side-by-side disasm (tools/elfutil.py's
 * diff_symbol/raw_bytes_match, not fuzzy_match_percent), both real retail
 * AND this file's own prior compile already used the SAME mtctr(7)/
 * 16-unrolled-body/1-record-tail shape (the earlier "0xE-count ctr loop"
 * note was a misread, not a real measurement). The 2 real remaining gaps
 * closed this pass, found by comparing raw instruction addresses word-
 * for-word: (1) the loop's own body stored `rec[-1]` before `rec[0]`
 * (matching this file's source statement order) where retail stores
 * `rec[0]` first - reordering the 4 per-record assignments so the "main"
 * slot (`rec[0]`) is written before the `-1`/`+1`/`+2` neighbors, AND
 * swapping which of the 2 cached constants (`k1`/`k2`) is declared first
 * (`k2` before `k1`), now reproduces retail's exact per-record store
 * order AND its f0/f1 register roles simultaneously - both were coupled
 * to the same 2 source-order choices, not independent tie-breaks.
 * (2) A more consequential structural bug: this loop's index (`i`, `s32`)
 * being SIGNED made MWCC emit an extra, unnecessary `cmpwi`/`bge` guard
 * before the main 7x16 loop that real retail does NOT have (retail's
 * mtctr(7) main loop runs unconditionally - only its 1-record tail loop
 * is runtime-guarded, since the tail's remaining count is a real
 * register value, not a compile-time constant, even though the main
 * loop's own trip count IS one). Declaring the loop index `u32` (a
 * loop-local `j`, since the shared function-top `i` is still `s32` and
 * reused by 2 unrelated loops below) removes that extra guard entirely -
 * MWCC can prove an unsigned literal-bounded loop's main-unrolled portion
 * always runs without a runtime check, the same way it already could for
 * retail's own (evidently also `u32`-indexed) real loop. Combined,
 * raw_bytes_match went from 455 to 388 real word-diffs (fuzzy_match_percent
 * 60.5%->62.2%, no display-artifact discrepancy this time - both metrics
 * agree). The loop's own compiled bytes (mtctr setup through the 1-record
 * tail) are now BYTE-IDENTICAL to retail; the remaining diffs are 2 small,
 * separate, pre-existing residuals - a `subVariant` register tie-break
 * (retail keeps it in r4, this compile reuses r3 right after
 * `courseVariant`'s own r3 lifetime ends; tried `u32`-typing and
 * reordering its declaration relative to `courseVariant`, neither moved
 * it - a genuine tie-break, not chased further) and everything from the
 * table-driven-overrides section onward (the "2x6 + remainder for the
 * third [array]" 13-slot loop below still fully unrolls regardless of
 * `u32`-typing its own index - tried, zero byte change, reverted to keep
 * the source minimal). A future pass should try the SAME "unsigned
 * literal-bounded loop index" lever on that 13-slot loop's real blocker
 * once its own guard/shape is disassembled the same way this one was.
 *
 * UPDATE 2026-09-06: found and fixed a real redundant-constant-reload
 * class (the same one landed in game/PicwickMenuGrid.c the same
 * session) throughout the table-driven-overrides section this comment
 * flagged above as unchased: `lbl_8029DBA8` (the shared "reset to
 * origin" constant) was being re-read via its own `lfs` inside BOTH the
 * 3-iteration and 13-iteration record-fill loops, and independently for
 * each of the 9 `player`-record field writes below - real disasm shows
 * retail loads each shared constant ONCE per loop/block and reuses the
 * same FPR throughout. Hoisting `f32 origin = lbl_8029DBA8;` (and, where
 * paired, `f32 scale = lbl_8029DBB0;`) to just above each loop/block
 * closed `lbl_8029DBA8` from 21 references (retail: 8) down to an exact
 * 8-for-8 (well, 7-for-8, one remaining single-instance tie-break) match,
 * and similarly for `lbl_8029DBB0`/`lbl_8029DBD8`/`lbl_8029DBDC`. Also
 * tried the SAME "unsigned literal-bounded loop index" lever the prior
 * pass flagged as a future TODO for the 3-iteration table-row loop above
 * (declaring its own local `u32 j` instead of the shared `s32 i`) - this
 * one was a genuine NO-OP: raw diff count and total function length were
 * BYTE-IDENTICAL before and after (388 diffs, 2048 bytes both times,
 * confirmed via a real before/after diff-of-diffs), just a lateral
 * register shuffle with zero net improvement - reverted, and the 13-slot
 * loop's own real blocker (already known not to respond to the same
 * lever) was not re-tried. fuzzy_match_percent 63.61% -> 65.86% this
 * pass (388 -> 367 real word diffs) from the redundant-constant fix
 * alone. All function calls (GameHeapAlloc/memset/FadeUpPicwickOverlay x3/
 * MaybeResetActorManager/ResetFontAtlases/SetDvdReadMode/fn_800AD458/
 * SetSyncDvdRead/SetVec3/SetupActorFogCurveParams/ConfigurePadRepeatState/SetScreenFadeOverlayThresholds/
 * SetScreenFadeOverlayEasingType/MaybeSetAmbientSoundChannel) cross-checked call-count-exact
 * against retail - no missing/extra/duplicated calls. Same still-unexplained
 * `lbl_8029DBB8`/`lbl_8029DBC0` magic-double-bias-constant naming gap as
 * PicwickMenuGrid.c (retail: 1 and 4 references respectively; this file's
 * own compiled output: 0 of either) - not chased here either, see that
 * file's own doc comment for the fuller writeup of what's been ruled out
 * so far.
 *
 * CORRECTED 2026-09-10: the prior "genuinely register-tiebreak-dominated"
 * characterization above was never checked against the actual compiled
 * SIZE gap and is wrong - a pure register tie-break cannot change
 * instruction count. Real numbers (elfutil.py diff --full against
 * build/GKREB2/obj/game/PicwickState.o): compiled size 1964 bytes vs
 * retail's real 2540 (576 bytes / 144 instructions short), 457 mismatches
 * of 660 instructions. Two concrete, address-verified structural gaps
 * found this pass (neither fixed - see below for what was tried and
 * reverted):
 * (1) The `k1`/`k2` main+tail unroll pair (0x71-record loop, item covered
 * above): retail's compiled tail (the 1-record remainder after the main
 * mtctr(7)/16-wide loop) RE-LOADS both `lbl_8029DBB0`/`lbl_8029DBD4` fresh
 * (2 extra `lfs` before the tail's own `mtctr 1`/`cmpwi`/`bge`) where this
 * compile reuses the already-live registers from the main loop - a real,
 * address-confirmed 8-byte gap right at the main/tail boundary. Tried:
 * splitting the loop into an exact 0x70-count main loop (no compiler-
 * generated tail at all, since 0x70 is evenly divisible by 16) plus a
 * separate explicit 1-record block with its own fresh `lbl_8029DBB0`/
 * `lbl_8029DBD4` locals - this REGRESSED both metrics (467 mismatches,
 * 1932 bytes) instead of reproducing retail's reload, so reverted. (That
 * regression was from the explicit main/tail SPLIT, unrelated to
 * const-qualification - see 2026-09-17 update below.)
 * (2) The 13-slot loop (`for (i=0;i<13;i++)` over `lbl_8016A868+0x74`):
 * retail's real disasm has a `cmpwi r5,0xd`/`bge` guard immediately before
 * the loop's own `mtctr`/body (build/GKREB2/asm/game/PicwickState.s
 * :0x8005F950-0x8005F954) that this compile's output does NOT have at all
 * (confirmed via direct raw disasm of this file's own compiled .o, not
 * just the diff tool's LCS-aligned display, which was misaligning this
 * whole section and made it look like retail had extra unrelated stores).
 * A guard implies retail's real trip count for this loop is NOT simply a
 * compile-time literal `13` the way this source models it - possibly a
 * runtime-derived count reusing the SAME register/variable as the
 * preceding 3-row loop's own index (the disasm shows this loop's guard
 * register, r5, is not freshly zeroed here) - not yet resolved; a fresh
 * disasm-only re-read of this loop's real prologue (ignoring the earlier
 * m2c-derived model entirely) is the concrete next step, not a source-
 * level type/declaration tweak (already tried per the note above, zero
 * effect).
 *
 * UPDATE 2026-09-10 (2nd pass, same day): found and fixed a REAL missing
 * block, not a tie-break - a whole 5-slot table-driven override section
 * (`lbl_8016A868`+0x48..+0x5A, 10 u16 values) that this file never
 * generated at all, writing flat/sequential (no loop) into
 * `state`+0x230..+0x270 and +0x4A0..+0x4E0 (each value stored twice, at
 * offset 0 and -4, same convention as the row loop above; unlike that
 * loop there is no paired 3rd/origin write). Found by disassembling
 * retail's own object directly (raw_symbol_bytes + disasm(), bypassing
 * objdiff-cli's LCS-aligned display entirely, which was hiding this whole
 * block by mis-pairing it against unrelated instructions) and noticing 5
 * `lhz`+`fsubs`+`stfs`x2 groups at retail offset 0x458-0x590, positioned
 * right after the 3-row loop ends (which itself consumes table bytes
 * [0,0x48) - 3 rows * 0x18 bytes/row - so table offset 0x48 is exactly
 * where this new block picks up) and right before the 13-slot loop's own
 * setup (`li r5,0` priming that loop's guard register happens BEFORE this
 * block, at retail offset 0x474, confirming the two are adjacent but
 * distinct). Landed as 20 explicit `M2C_FIELD` statement pairs (one cached
 * local `w` per table read, reused for both the main and -4 duplicate
 * store, matching retail's real single-`lhz`-per-entry shape confirmed via
 * direct disasm - an initial attempt using 2 independent M2C_FIELD reads
 * per entry compiled to double the real `lhz`/`fsubs` count and was
 * rejected in favor of this cached-local version). Improved compiled size
 * 1964 -> 2244 bytes (576 -> 296 bytes short of retail's 2540); this new
 * block's own span is 296 bytes vs retail's 312 for the equivalent
 * address range (a small residual register tie-break within the block
 * itself - `f0`/`f1` naming - not chased further).
 *
 * The remaining ~296-byte gap is now understood to be ENTIRELY the 13-slot
 * loop's own unroll shape (residual (2) above), now further diagnosed: a
 * direct disasm read (not the LCS display) shows retail's real 13-slot
 * section is NOT one 13-iteration loop at all - it is `mtctr(2)` real
 * loop each iteration doing 6 slots (table-relative +0x0..+0x16, dst
 * stride 0x60, IDENTICAL shape/style to the 3-row loop above just with a
 * different table/dst base), i.e. the exact same "MWCC auto-splits an
 * unrolled main loop + guarded remainder tail" mechanism already
 * confirmed for the 0x71-record loop, just with unroll factor 6 instead
 * of 16 (a smaller factor for a 6-store-per-slot body vs that loop's
 * 4-store-per-slot body - consistent with a per-unrolled-group
 * instruction-budget heuristic). 2 more things tried this pass to
 * reproduce it, both dead ends:
 * (a) Broadened the already-documented "u32 loop index" lever - tried the
 * shared function-top `i` itself as `u32` (affecting BOTH the row loop and
 * this loop simultaneously, not just a local shadow as tried previously) -
 * zero byte change, confirming this is not a signedness question at all
 * for this loop (unlike the ORIGINAL k1/k2-loop fix, which really was
 * signedness-gated).
 * (b) Hand-restructured the source into a real `for (j=0;j<2;j++)` loop
 * with the SAME 6-store-per-iteration body shape as the row loop (table
 * base `+0x74+j*0x18`, dst base `+0x280+j*0x60`), plus a separate explicit
 * 13th-slot block for the remainder - this does NOT reproduce retail's
 * `mtctr(2)`/`bdnz` real loop; MWCC instead fully unrolls the 2-iteration
 * loop into 2 duplicated copies of the body (since trip-count 2 is a
 * prime small-loop-unroll target), overshooting to 2620 bytes (80 OVER
 * retail's 2540) with MORE mismatches (510 vs 437) - reverted. The
 * takeaway: getting MWCC to keep this as a genuine runtime loop (not fully
 * unroll it) requires whatever makes retail's compiler treat it as "part
 * of one 13-count loop that gets auto-split by the unroller", not a
 * hand-written 2-count loop - i.e. the fix, if there is one, is a lever on
 * the EXISTING flat `for (i=0;i<13;i++)` single-slot-per-iteration loop
 * (reverted back to, and kept, this pass) that makes MWCC's own unroller
 * apply factor-6 splitting to it, not a manual pre-split. What that lever
 * is remains unresolved - the concrete next step for a future pass.
 *
 * UPDATE 2026-09-17: every pooled `.sdata2` float constant this function
 * references (`lbl_8029DBA8`/`lbl_8029DBB0`/`lbl_8029DBD4`/`lbl_8029DBD8`/
 * `lbl_8029DBDC`/`lbl_8029DBE0`/`lbl_8029DBE4`/`lbl_8029DBE8`) was declared
 * as a bare (non-`const`) `extern`; per kero_register_tiebreak_playbook's
 * "always fix" rule, re-declared `extern const` - real improvement, 439 ->
 * 432 raw diffs, no regression on this or the sibling MaybeExitPicwickState
 * (still IDENTICAL). Residual gap is unrelated to const-qualification -
 * see the structural loop/tail-reload findings above.
 */
void MaybeInitPicwickState(void) {

    extern u16 lbl_8016A868[0x62]; /* .data, size 0xC4 - real table layout unconfirmed */
    extern s32 lbl_80149EE0[4];    /* .rodata, size 0x10 */
    extern s32 lbl_80149EF0[4];    /* .rodata, size 0x10 */
    extern u8 g_stateAssetTable[0xD0];  /* .data */
    extern void *lbl_8029C0C0;
    /* Real type disagrees with every other g_screenFadeOverlay consumer in
     * the project - ground-truth disasm here loads the global's own STORED
     * VALUE and passes/reads it as a pointer, rather than taking its
     * address (see game/SetScreenFadeOverlayEasingType.c, game/UpdatePicwickScreenFrame.c,
     * game/DrawPicwickScreenFrame.c's own comments on this exact mismatch). Kept
     * exactly as ground truth requires - NOT reconciled onto the shared
     * ScreenFadeOverlay struct type (game/ScreenFadeOverlay.h) used
     * everywhere else, and this function's own SetScreenFadeOverlayThresholds/
     * SetScreenFadeOverlayEasingType calls below are declared with their own
     * matching void*-shaped local prototype for the same reason. */
    extern void *g_screenFadeOverlay;
    extern void SetScreenFadeOverlayThresholds(void *overlay, s32 kind, s32 *colorStart, s32 *colorEnd, s32 a, s32 b, s32 c, void *d, f32 e, f32 f);
    extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType);
    extern const f32 lbl_8029DBA8;
    extern const f32 lbl_8029DBB0;
    extern const f32 lbl_8029DBD4;
    extern const f32 lbl_8029DBD8;
    extern const f32 lbl_8029DBDC;
    extern const f32 lbl_8029DBE0;
    extern const f32 lbl_8029DBE4;
    extern const f32 lbl_8029DBE8;

    ActorManager *actorManager;
    void *state;
    void *saveSlot;
    void *player;
    s32 courseVariant;
    s32 subVariant;
    s32 i;
    f32 *rec;
    u8 *dstA;
    u8 *dstB;
    u8 *dstC;
    u8 *row;
    f32 v;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    actorManager = g_actorManager;
    saveSlot = g_currentSaveSlot;

    state = GameHeapAlloc(0x7F4);
    lbl_8029C0C0 = state;
    memset(state, 0, 0x7F4);

    M2C_FIELD(state, s8 *, 0x7DD) = 1;
    M2C_FIELD(state, s8 *, 0x7DE) = 1;
    M2C_FIELD(state, s8 *, 0x7DF) = 1;

    courseVariant = 0;
    if (M2C_FIELD(saveSlot, u8 *, 0x19) != 0) {
        courseVariant = 1;
        if (M2C_FIELD(saveSlot, u8 *, 0x1A) != 0) {
            courseVariant = 2;
            if (M2C_FIELD(saveSlot, u8 *, 0x1B) != 0) {
                courseVariant = 3;
                if (M2C_FIELD(saveSlot, u8 *, 0x1C) != 0) {
                    courseVariant = 4;
                    if (M2C_FIELD(saveSlot, u8 *, 0x1D) != 0) {
                        courseVariant = 5;
                    }
                }
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E6) = courseVariant;

    subVariant = 0;
    if (M2C_FIELD(saveSlot, u8 *, 6) != 0) {
        subVariant = 1;
        if (M2C_FIELD(saveSlot, u8 *, 7) != 0) {
            subVariant = 2;
            if (M2C_FIELD(saveSlot, u8 *, 8) != 0) {
                subVariant = 3;
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E7) = subVariant;

    /* 0x71 (113) repeating 4-float records at +0xCC..+0x7DC: {K1, K1, K1, K2}. */
    {
        f32 k2 = lbl_8029DBD4;
        f32 k1 = lbl_8029DBB0;
        u32 j;

        for (j = 0; j < 0x71; j++) {
            rec = (f32 *) ((u8 *) state + 0xD0 + j * 0x10);
            rec[0] = k1;
            rec[-1] = k1;
            rec[1] = k1;
            rec[2] = k2;
        }
    }

    /* Table-driven overrides on top of the first 2 records above. */
    M2C_FIELD(state, f32 *, 0xD0) = (f32) (lbl_8016A868[0x30] + 0x1A); /* table u16 @ 0x60 */
    M2C_FIELD(state, f32 *, 0xCC) = (f32) (lbl_8016A868[0x30] + 0x1A);
    M2C_FIELD(state, f32 *, 0xE0) = (f32) (lbl_8016A868[0x31] + 0x10); /* table u16 @ 0x62 */
    M2C_FIELD(state, f32 *, 0xDC) = (f32) (lbl_8016A868[0x31] + 0x10);
    {
    f32 override1 = lbl_8029DBD8;
    f32 override2 = lbl_8029DBDC;
    M2C_FIELD(state, f32 *, 0xF0) = override1;
    M2C_FIELD(state, f32 *, 0xEC) = override1;
    M2C_FIELD(state, f32 *, 0x100) = override2;
    M2C_FIELD(state, f32 *, 0xFC) = override2;
    }

    /* 3 table rows (0x18 bytes/row, 6 u16 pairs each) drive 3 parallel
     * record arrays at +0x110/+0x380/+0x5F0 (6 slots/row, 0x60 stride
     * between rows). */
    {
    f32 origin = lbl_8029DBA8;
    for (i = 0; i < 3; i++) {
        row = (u8 *) lbl_8016A868 + i * 0x18;
        dstA = (u8 *) state + 0x110 + i * 0x60;
        dstB = (u8 *) state + 0x380 + i * 0x60;
        dstC = (u8 *) state + 0x5F0 + i * 0x60;

        v = (f32) M2C_FIELD(row, u16 *, 0x0);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x2);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = origin;
        M2C_FIELD(dstC, f32 *, -4) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x4);
        M2C_FIELD(dstA, f32 *, 0x10) = v;
        M2C_FIELD(dstA, f32 *, 0xC) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x6);
        M2C_FIELD(dstB, f32 *, 0x10) = v;
        M2C_FIELD(dstB, f32 *, 0xC) = v;
        M2C_FIELD(dstC, f32 *, 0x10) = origin;
        M2C_FIELD(dstC, f32 *, 0xC) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x8);
        M2C_FIELD(dstA, f32 *, 0x20) = v;
        M2C_FIELD(dstA, f32 *, 0x1C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xA);
        M2C_FIELD(dstB, f32 *, 0x20) = v;
        M2C_FIELD(dstB, f32 *, 0x1C) = v;
        M2C_FIELD(dstC, f32 *, 0x20) = origin;
        M2C_FIELD(dstC, f32 *, 0x1C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0xC);
        M2C_FIELD(dstA, f32 *, 0x30) = v;
        M2C_FIELD(dstA, f32 *, 0x2C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xE);
        M2C_FIELD(dstB, f32 *, 0x30) = v;
        M2C_FIELD(dstB, f32 *, 0x2C) = v;
        M2C_FIELD(dstC, f32 *, 0x30) = origin;
        M2C_FIELD(dstC, f32 *, 0x2C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x10);
        M2C_FIELD(dstA, f32 *, 0x40) = v;
        M2C_FIELD(dstA, f32 *, 0x3C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x12);
        M2C_FIELD(dstB, f32 *, 0x40) = v;
        M2C_FIELD(dstB, f32 *, 0x3C) = v;
        M2C_FIELD(dstC, f32 *, 0x40) = origin;
        M2C_FIELD(dstC, f32 *, 0x3C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x14);
        M2C_FIELD(dstA, f32 *, 0x50) = v;
        M2C_FIELD(dstA, f32 *, 0x4C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x16);
        M2C_FIELD(dstB, f32 *, 0x50) = v;
        M2C_FIELD(dstB, f32 *, 0x4C) = v;
        M2C_FIELD(dstC, f32 *, 0x50) = origin;
        M2C_FIELD(dstC, f32 *, 0x4C) = origin;
    }
    }

    /* 5 more slots continuing the row loop's own table range (which ends
     * at +0x48 after 3 rows of 0x18 bytes each) into the +0x230/+0x4A0
     * addresses immediately preceding the 13-slot arrays below - flat
     * sequential stores, no loop, and unlike the row loop above there is
     * no 3rd/origin write paired with these. */
    {
    f32 w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x48);
    M2C_FIELD(state, f32 *, 0x230) = w;
    M2C_FIELD(state, f32 *, 0x22C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x4A);
    M2C_FIELD(state, f32 *, 0x4A0) = w;
    M2C_FIELD(state, f32 *, 0x49C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x4C);
    M2C_FIELD(state, f32 *, 0x240) = w;
    M2C_FIELD(state, f32 *, 0x23C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x4E);
    M2C_FIELD(state, f32 *, 0x4B0) = w;
    M2C_FIELD(state, f32 *, 0x4AC) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x50);
    M2C_FIELD(state, f32 *, 0x250) = w;
    M2C_FIELD(state, f32 *, 0x24C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x52);
    M2C_FIELD(state, f32 *, 0x4C0) = w;
    M2C_FIELD(state, f32 *, 0x4BC) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x54);
    M2C_FIELD(state, f32 *, 0x260) = w;
    M2C_FIELD(state, f32 *, 0x25C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x56);
    M2C_FIELD(state, f32 *, 0x4D0) = w;
    M2C_FIELD(state, f32 *, 0x4CC) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x58);
    M2C_FIELD(state, f32 *, 0x270) = w;
    M2C_FIELD(state, f32 *, 0x26C) = w;
    w = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x5A);
    M2C_FIELD(state, f32 *, 0x4E0) = w;
    M2C_FIELD(state, f32 *, 0x4DC) = w;
    }

    /* 13 slots (0xD) driven by table bytes starting at row-relative +0x74,
     * same row/stride shape as the loop above, into a 2nd pair of
     * parallel arrays at +0x280/+0x4F0 (+0x710 gets the shared constant
     * again). */
    {
    f32 origin = lbl_8029DBA8;
    for (i = 0; i < 13; i++) {
        dstA = (u8 *) state + 0x280 + i * 0x10;
        dstB = (u8 *) state + 0x4F0 + i * 0x10;
        dstC = (u8 *) state + 0x710 + i * 0x10;

        v = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x74 + i * 4);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x76 + i * 4);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = origin;
        M2C_FIELD(dstC, f32 *, -4) = origin;
    }
    }

    /* 3 more slots continuing the same +0x280/+0x710 arrays (but not
     * +0x4F0) from a separate, fixed table region (+0x68..+0x72) - real
     * retail code does this as flat sequential stores, not a loop. */
    M2C_FIELD(state, f32 *, 0x350) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x34C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x5C0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x5BC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x360) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x35C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x5D0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x5CC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x370) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x36C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x5E0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x72);
    M2C_FIELD(state, f32 *, 0x5DC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x72);

    FadeUpPicwickOverlay((u8 *) state + 0x24, lbl_8029DBA8);
    FadeUpPicwickOverlay((u8 *) state + 0x3C, lbl_8029DBA8);
    FadeUpPicwickOverlay((u8 *) state + 0x4C, lbl_8029DBA8);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 4, 0, 0);
    SetSyncDvdRead();

    player = actorManager->primaryWidget;
    M2C_FIELD(player, s8 *, 0x2F0) = 0;
    SetVec3(player, lbl_8029DBB0, lbl_8029DBE0, lbl_8029DBE4);
    M2C_FIELD(player, f32 *, 0x164) = lbl_8029DBE8;
    SetupActorFogCurveParams(player);
    {
    f32 origin = lbl_8029DBA8;
    f32 scale = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0xC) = origin;
    M2C_FIELD(player, f32 *, 0x10) = scale;
    M2C_FIELD(player, f32 *, 0x14) = scale;
    M2C_FIELD(player, f32 *, 0x18) = scale;
    M2C_FIELD(player, f32 *, 0x1C) = origin;
    M2C_FIELD(player, f32 *, 0x20) = scale;
    M2C_FIELD(player, f32 *, 0x24) = scale;
    M2C_FIELD(player, f32 *, 0x28) = scale;
    M2C_FIELD(player, f32 *, 0x2C) = origin;
    }
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    colorStart[0] = lbl_80149EE0[0];
    colorStart[1] = lbl_80149EE0[1];
    colorStart[2] = lbl_80149EE0[2];
    colorStart[3] = lbl_80149EE0[3];
    colorEnd[0] = lbl_80149EF0[0];
    colorEnd[1] = lbl_80149EF0[1];
    colorEnd[2] = lbl_80149EF0[2];
    colorEnd[3] = lbl_80149EF0[3];
    SetScreenFadeOverlayThresholds(g_screenFadeOverlay, 1, colorStart, colorEnd, lbl_80149EF0[2], lbl_80149EF0[1], lbl_80149EF0[0],
                lbl_80149EF0, lbl_8029DBA8, lbl_8029DBE0);
    M2C_FIELD(g_screenFadeOverlay, u8 *, 3) = (u8) (M2C_FIELD(g_screenFadeOverlay, u8 *, 3) | 1);
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
    MaybeSetAmbientSoundChannel(0, 6);
}
