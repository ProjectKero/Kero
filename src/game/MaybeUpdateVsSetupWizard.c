#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/ScreenFadeOverlay.h"
#include "game/UpdateFadeState.h"
#include "game/MaybeUpdateVsSetupWizard.h"
#include "m2c_macros.h"
#include "game/UpdateVsWizardCursorWidgetPos.h"
#include "game/fn_800810F0.h"
#include "game/fn_800811C8.h"
#include "game/fn_80081290.h"
#include "game/fn_80081D48.h"

extern PadSlot *g_padStatus;
#include "game/FadeState.h"

extern s16 g_nextGameStateIndex;
extern s32 g_gameStateFlags;
#include "game/LevelTransitionParams.h"

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/
 * auto_09_8029C8A0_sdata2.s - fade-in/out timer targets/rates for this
 * function's own panel-transition widget array; exact per-constant meaning
 * (which is target vs rate for which of the 8 panels) not yet resolved into
 * named constants pending a future full-cluster pass over this table. */
extern f32 lbl_8029E3C8;
extern f32 lbl_8029E3CC;
extern f32 lbl_8029E3F4;
extern f32 lbl_8029E494;
extern f32 lbl_8029E498;
extern f32 lbl_8029E49C;
extern f32 lbl_8029E4A0;
extern f32 lbl_8029E4A4;
extern f32 lbl_8029E4A8;
extern f32 lbl_8029E4AC;
extern f32 lbl_8029E4B0;
extern f32 lbl_8029E4B4;
extern f32 lbl_8029E4B8;
extern f32 lbl_8029E4BC;

/* Real opaque widget-layout blob (u8[0x5C]) shared with this wizard's own
 * "drawing half" - see game/MaybeDrawVsSetupWizard.c's own comment for the
 * full description of this table and its 2 neighboring tables. */
extern u8 lbl_8016CF90[0x5C];

/* Still-unclaimed sibling functions living in the same auto blob as this one
 * (0x8007E94C) - real confirmed call-site signatures only, not decompiled
 * here per this project's "don't rabbit-hole into the whole dependency tree"
 * scope. Every arg count below was cross-checked directly against ground-
 * truth disasm register state at each call site (not just m2c's own raw
 * printed args) - m2c mis-attributed extra live-but-unused registers as real
 * call arguments at several sites here, the same known bug class already
 * documented in game/MaybeDrawVsSetupWizard.c's own comment for
 * DrawQuadAtCorners/DrawQuadOffsetXY. */
/* per-slot pad-trigger aggregator for one ASSIGN PLAYERS/GET READY controller slot; returns that slot's contribution to the frame's anyInput bits */
/* "VS SETTINGS" ruleset-picker per-frame housekeeping (states 1/2) */
/* clears one g_levelTransitionParams per-player sub-record (state 5, "no controller assigned" case) */
/* seeds a newly-joined player's GET READY item-shop UI (states 5/6 entry) */
/* landed: game/UpdateVsWizardCursorWidgetPos.c */

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 * @note Match: 76.1% (fuzzy)
 *
 * Real per-frame update for the entire VS-mode setup flow reached from
 * GAME_STATE_VS_SETUP (state 13) - see include/game/MaybeUpdateVsSetupWizard.h
 * for the full trace confirming this and the 6 confirmed sub-states this
 * function's own `w->unk30` state byte drives (ruleset picker, ASSIGN
 * PLAYERS, SELECT A CHARACTER AND FROG, a transition tick, and GET READY's
 * per-player item-shop sub-state machine). Runs `b` (the number of active
 * player slots) fixed 1/60s catch-up ticks per call, same structure as the
 * sibling UpdateVsArenaSetupState's own per-hole re-setup.
 *
 * RELATIONSHIP TO UpdateVsArenaSetupState.c (GAME_STATE_VS_ARENA, 0x800C09CC)
 * RESOLVED 2026-09-05 - NOT duplicate/dead code, they are SEQUENTIAL STAGES
 * of one VS Mode session: this function is the ONE-TIME initial ruleset+
 * setup run reached from the main menu's SELECT MODE screen (state 13),
 * while UpdateVsArenaSetupState is the RECURRING PER-HOLE re-setup reached
 * only via GAME_STATE_HOLE_PREVIEW's own dispatch (state 20). See
 * include/game/MaybeUpdateVsSetupWizard.h's own top comment for the full
 * evidence chain (a project-wide scan of every real store to
 * g_nextGameStateIndex, cross-checked with find_bl_callers): this function's
 * own compiled body never stores 19 or 20 into g_nextGameStateIndex (only
 * 14, GAME_STATE_CHARACTER_SELECT), so every real exit from state 13 goes
 * through 14 first; the ONLY store of literal 20 anywhere in the retail
 * binary lives in MaybeUpdateHolePreviewLogic (game/
 * MaybeUpdateHolePreviewLogic.c), confirming the real forward trigger into
 * GAME_STATE_VS_ARENA is GAME_STATE_HOLE_PREVIEW, not this function.
 *
 * NonMatching, ~76.1% fuzzy - honest partial landing given this function's
 * size (0x1BAC bytes, ~1770 instructions) and the amount of still-unnamed
 * wizard-record state it touches (the true struct type is deliberately not
 * modeled here, same call as the sibling draw half in game/
 * MaybeDrawVsSetupWizard.c - see that file's own comment) - every field
 * access below is a raw confirmed byte offset off the wizard record via
 * M2C_FIELD, not yet promoted to named struct fields. Control flow, state
 * transitions, and every helper-function signature are confirmed directly
 * against ground-truth disassembly, including the top-level dispatch's own
 * real 7-entry jumptable_8016D660 (states 0-6, state 0 a no-op fallthrough
 * to the tail) - an explicit `case 0: break;` was needed to make MWCC
 * compile the switch to a real jump table instead of a compare chain,
 * confirmed via diff_symbol.
 *
 * MATCH-QUALITY NOTES (2026-09-06 full re-pass): re-verified via ground-truth
 * `objdiff`/`rawdiff` from scratch (not assuming the earlier light pass had
 * covered everything - it hadn't). Two real, confirmed fixes landed this
 * pass, raw diff count 1748 -> 1724, fuzzy_match_percent 68.53% -> 69.31%:
 *
 * 1) Case 1's `var_r24 & 0x100`, `w->unk33 != 0` branch: retail's real
 *    disasm loads ALL SEVEN distinct .sdata2 float constants referenced in
 *    that block (`lbl_8029E494/98/8029E3F4/49C/4A0/4A4/4A8`) into 7 live
 *    registers up front and reuses them across every store in the block
 *    (both the pre- and post-`unk34=1U` halves, and the following
 *    `unk35>unk34` sub-branch) - this translation was reloading each
 *    constant fresh at every use. Fixed by declaring one local `f32` per
 *    distinct constant (`c494`/`c498`/`c3F4`/`c49C`/`c4A0`/`c4A4`/`c4A8`)
 *    at the top of the block and referencing those instead of the bare
 *    externs. This generalizes the earlier single-constant `rate494_498`
 *    finding - the earlier fix only caught 1 of the 7 real repeats.
 *
 * 2) Case 5's GET-READY-transition setup: `g_levelTransitionParams[0]` and
 *    `[2]` were being written in program order (index 0 first) via the
 *    raw global name while `var_r24_2` (a pointer already aliased to the
 *    same address, used by the loop right after) was assigned but unused
 *    for these first 2 writes - MWCC's optimizer noticed the coincidence
 *    and folded the materialize-address-then-store-at-offset-0 sequence
 *    into a `stbu` (store-byte-with-update) retail's own compile does NOT
 *    use. Fixed by writing both through `var_r24_2[]` AND swapping which
 *    index is written first (`[2]` then `[0]`) - this was the specific
 *    combination that avoided the `stbu` fusion opportunity; writing
 *    through `var_r24_2[]` in the ORIGINAL `[0]` then `[2]` order still
 *    triggered it. The two stores now end up in the opposite order from
 *    retail's own (a small residual byte-order-of-loads difference
 *    remains), but this is a strict net improvement (1727 -> 1724 real
 *    diffs) over both the raw-global version and the unswapped var_r24_2
 *    version - kept as the best of the 3 variants tried, not a perfect fix.
 *
 * ADDRESSING-MODE FINDING (root cause of most of the REMAINING ~1724 diffs):
 * the overwhelming majority of remaining differences are NOT logic bugs -
 * they're one recurring instruction-SELECTION tie-break. For a
 * `M2C_FIELD(w, T*, (dynamic_index_expr + COMPILE_TIME_CONST))` field
 * access, retail's real compile computes `dynamic_index_expr + CONST` as
 * ONE combined value in a GPR first, then does an INDEXED load/store
 * (`lbzx`/`stfsx`/`stbx`) with the wizard pointer as the fixed base. This
 * translation's identical-looking M2C_FIELD nesting instead gets associated
 * the other way by MWCC (`base + dynamic_index_expr` first as a pointer,
 * then a D-form load/store with CONST folded into the displacement) -
 * mathematically identical address, different instruction FORM. Confirmed
 * via isolated compile experiments (see this session's scratch tests) that
 * this is genuinely difficult to force via source restructuring alone: a
 * plain intermediate offset-variable does NOT change it; a separate
 * `u8 *arr = w + CONST;` pointer variable DOES flip a float (`stfsx`) case
 * to match retail's addressing form in isolation, but the same trick does
 * NOT reproduce the indexed form for a plain byte load/store in isolation -
 * the effect is real but not a single mechanical rule, and repeating this
 * experiment for every one of the (very many) affected sites in this
 * function was not attempted at full scale this pass given the effort-to-
 * payoff ratio. This is the concrete next lead for a future pass: either a
 * scoped permuter run (this residual is exactly the class of "logic
 * correct, only register/instruction-form choice differs" tie-break the
 * permuter is built for), or systematically retrying the `u8 *arr = base +
 * CONST;` pointer-variable trick site-by-site with report.json verification
 * after each one, the same way the 2 fixes above were found and verified.
 * A `u8`-narrowed local for `var_r21`/`var_r21_2` (to remove an extra
 * `clrlwi` mask before their `(u8)`-cast call-argument use) was also tried
 * and did NOT help (regressed 1724 -> 1725/1727 in every combination
 * tried) - reverted, kept as `s32`.
 *
 * REAL BUG FOUND AND FIXED (2026-09-06, same pass): switch 2 case 2's 5
 * highlight-widget-navigation branches (temp_r0_15/16/18/19/21/22/23/24/25,
 * 11 call sites total) all compared `lbl_8029E4AC != M2C_FIELD(temp_r23,
 * u8 *, offset)` - reading a SINGLE BYTE and implicitly promoting it to
 * float for the comparison, immediately followed by the true store
 * `M2C_FIELD(temp_r23, f32 *, offset) = ...;` at the SAME offset. Ground-
 * truth disasm confirms retail's real comparison loads a genuine 4-byte
 * float there directly (`lfsx`/`fcmpu`, no conversion) - retail has NO
 * `lis r0, 0x4330`-style magic-constant int-to-float conversion sequence
 * this translation's u8-vs-float compare was forcing MWCC to emit. Fixed
 * by changing all 11 comparison casts from `u8 *` to `f32 *` to match the
 * field's real type (already correctly typed `f32 *` in every store right
 * next to it - only the READ for comparison had the wrong cast). This is
 * a genuine correctness bug, not just a byte-match nicety: the buggy
 * version was comparing 1 essentially-arbitrary byte of a widget's real
 * float coordinate against a threshold instead of the coordinate itself.
 * fuzzy_match_percent 69.31% -> 73.73% (raw diff count 1724 -> 1718 - a
 * much bigger fuzzy-score win than raw-diff-count win, since removing the
 * whole magic-constant conversion sequence collapses a large structural
 * difference the fuzzy scorer weighs heavily).
 *
 * SECOND REAL BUG FOUND AND FIXED (2026-09-06, same pass): the GET READY
 * item-shop panel-highlight table (`lbl_8016CF90+0x5C`, a per-index table
 * of 2 u16 fields at +0x110/+0x112 within each 4-byte record, matching the
 * already-correctly-typed sibling table read in switch 1's own loop_167 a
 * few lines above) was read via `M2C_FIELD(..., f32 *, ...)` at 3 call
 * sites (6 individual field reads: switch 2 case 1's 2 branches at what
 * are now `temp_r6_11`/`temp_r7_3`, and switch 2 case 2's `temp_r4_9`) -
 * a direct 4-byte float load instead of the real 2-byte u16 read + integer-
 * to-float conversion retail's disasm actually performs (`lhz`/`lhzx` +
 * `fsubs` against the `lbl_8029E4C0` magic-double constant). Fixed by
 * changing all 6 to `u16 *`, matching the sibling that was already right.
 * Confirmed via disasm: every remaining `lhz`/`lhzx` mismatch in the whole
 * function is now purely the addressing-mode tie-break described above,
 * not a missing/wrong conversion. fuzzy_match_percent 73.73% -> 74.55%
 * (raw diff count actually rose slightly, 1718 -> 1725 - another confirmed
 * case of fuzzy-score and raw-diff-count moving in opposite directions on
 * a genuine correctness fix; kept because the fix is unambiguously correct
 * per ground-truth disasm, not chosen by score).
 *
 * A separate, NOT-yet-fixed relocation-only residual: the `lbl_8029E4C0`
 * magic-double bias constant these int-to-float conversions need is a REAL
 * named `.sdata2` symbol in retail (confirmed present in symbols.txt) but
 * compiles here as an anonymous MWCC pool label (`@458` etc) since nothing
 * in this file's C source explicitly references it by name - it's entirely
 * synthesized by MWCC's own `(f32)(u16_value)` cast implementation, unlike
 * the ordinary named-vs-anonymous pooled-float cases elsewhere in this
 * project (those involve a literal we write in source that can just be
 * swapped for the named extern). Not attempted this pass - a possible
 * future lead is manually hand-rolling the same bit-trick with an explicit
 * `extern const double lbl_8029E4C0;` reference in place of the implicit
 * cast, but this changes the source shape non-trivially for an uncertain,
 * likely small (a handful of relocation-only diffs) payoff.
 *
 * STRUCTURAL FIX (2026-09-06, same pass): case 3's 3 sibling "scan up to
 * `unk34+1` consecutive slots for the first one whose byte != 4, clearing
 * `unk B1B` and stopping if found" loops, plus case 6's plain "scan a
 * range for the first slot < 4" loop, were each translated as a
 * decrementing manual-counter goto-loop (a spare `var_ctr*` local counted
 * down from `field+1` to 0, separate from the real index variable). Ground
 * truth disasm showed retail compiles these as genuine `mtctr`/`bdnz`
 * counted loops - or in this port, plain `cmpw`/`bne`, an entirely
 * different loop-control mechanism. Rewrote all 4 as real C `for` loops
 * (with an explicit `break` for the 3 early-exit ones) indexed directly by
 * the real loop variable and bounded by the real field value, removing
 * the redundant separate counter local entirely - this reproduced retail's
 * exact `mtctr`/`bdnz` shape in all 4 loops (previously plain compare-
 * and-branch in every one). fuzzy_match_percent 74.55% -> 74.76%; a
 * genuine structural/control-flow correctness fix (this is really how
 * retail's source expressed the loop), not chosen for the score alone.
 *
 * THIRD REAL BUG FOUND AND FIXED (2026-09-06, same pass): `g_screenFadeOverlay`/
 * `g_fadeState` (the shared screen-fade overlay/fade-state struct checked at
 * the very end of every per-frame tick) were declared as bare scalar `extern u8`
 * here, but the sibling file `game/MaybeDrawVsSetupWizard.c` (which
 * already names and comments them the same way) declares them correctly
 * as `u8 g_screenFadeOverlay[0xA0]`/`u8 g_fadeState[0x40]` - confirmed against
 * `symbols.txt` (`size:0xA0`/`size:0x40`). Harmless for THIS file's own
 * runtime behavior (only byte 0 is ever read here), but a real type-
 * declaration bug per this project's extern-correctness convention, and
 * the actual root cause of a real codegen difference: a bare scalar u8
 * global is small enough for MWCC's compact `li rD, sym@sda21` small-data
 * addressing, while a 0x40/0xA0-byte array is not, so retail's real
 * disasm takes their address via a full `lis`+`addi` pair, not sda21 -
 * fixed by correcting both extern declarations to the real array size.
 * Combined with hoisting `lbl_8016CF90`'s own repeated base pointer into
 * one local `cf90` used throughout (matching retail's own persistent-
 * register reuse of it, visible directly in the prologue - a case of the
 * documented "hoist a function's own repeated base-address computation"
 * exception, not the usual "don't cache a field" rule) - together these
 * make the ENTIRE prologue's 4 address materializations (`lbl_8016CF90`,
 * `g_levelTransitionParams`, `g_screenFadeOverlay`, `g_fadeState`) match retail
 * instruction-for-instruction, closing what had been the single biggest
 * remaining structural gap in the whole function. fuzzy_match_percent
 * 74.76% -> 76.07%. (Tried also hoisting `g_levelTransitionParams` and/or
 * `g_screenFadeOverlay`/`g_fadeState` into their own named locals the same way -
 * every combination of that on top of the size fix REGRESSED relative to
 * hoisting `cf90` alone; the register scheduler's independent-instruction
 * reordering doesn't respond to source declaration order the way a
 * dependency chain would, so more hoisting is not automatically better.)
 */
void MaybeUpdateVsSetupWizard(s32 a, s32 b) {
    u8 *w = (u8 *) a;
    u8 *cf90 = lbl_8016CF90;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    s32 temp_r0_11;
    s32 temp_r0_12;
    s32 temp_r0_13;
    s32 temp_r0_15;
    s32 temp_r0_16;
    s32 temp_r0_18;
    s32 temp_r0_19;
    s32 temp_r0_21;
    s32 temp_r0_22;
    s32 temp_r0_23;
    s32 temp_r0_24;
    s32 temp_r0_25;
    u8 *temp_r0_9;
    s32 temp_r10_2;
    u8 *temp_r23;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r3;
    s32 temp_r4_10;
    s32 temp_r5_6;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_9;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r21;
    s32 var_r21_2;
    u8 *var_r21_3;
    u8 *var_r21_4;
    s32 var_r22;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r31;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r5;
    s32 var_r6;
    u16 temp_r0_10;
    u8 *var_r24_2;
    u8 temp_r0;
    u8 temp_r0_14;
    u8 temp_r0_17;
    u8 temp_r0_20;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r11;
    u8 temp_r3_10;
    u8 temp_r3_11;
    u8 temp_r3_12;
    u8 temp_r3_13;
    u8 temp_r3_14;
    u8 temp_r3_16;
    u8 temp_r3_17;
    u8 temp_r3_18;
    u8 temp_r3_19;
    u8 temp_r3_20;
    u8 temp_r3_21;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u8 temp_r3_9;
    u8 temp_r4;
    u8 temp_r4_11;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_7;
    u8 temp_r4_8;
    u8 temp_r5_9;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r6_6;
    u8 temp_r6_7;
    u8 temp_r6_8;
    u8 temp_r7;
    u8 var_r0;
    u8 var_r23;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 *temp_r10;
    u8 *temp_r10_3;
    u8 *temp_r20;
    u8 *temp_r3_15;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_9;
    u8 *temp_r5;
    u8 *temp_r5_10;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_7;
    u8 *temp_r5_8;
    u8 *temp_r6_10;
    u8 *temp_r6_11;
    u8 *temp_r6_12;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *var_r3;
    u8 *var_r9;

    var_r31 = 0;
loop_243:
    if (var_r31 < b) {
        if (var_r31 > 0) {
            M2C_FIELD(w, PadSlot **, 0) = UpdatePadSystem(0);
        } else {
            M2C_FIELD(w, PadSlot **, 0) = (PadSlot *) g_padStatus;
        }
        M2C_FIELD(w, PadSlot **, 4) = UpdatePadSystem(1);
        M2C_FIELD(w, PadSlot **, 8) = UpdatePadSystem(2);
        M2C_FIELD(w, PadSlot **, 0xC) = UpdatePadSystem(3);
        temp_r0 = M2C_FIELD(w, u8 *, 0x30);
        if (temp_r0 == 6) {
            temp_r4 = M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0x37) + 0x3C));
            temp_r5 = M2C_FIELD(w, u8 **, ((temp_r4 * 4) & 0x3FC));
            temp_r24 = M2C_FIELD(temp_r5, s32 *, 8);
            var_r24 = temp_r24 | fn_80081290(w, temp_r4);
        } else if ((temp_r0 == 4) && (temp_r4_2 = M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x3C)), ((temp_r4_2 < 4U) != 0))) {
            temp_r5_2 = M2C_FIELD(w, u8 **, ((temp_r4_2 * 4) & 0x3FC));
            temp_r24_2 = M2C_FIELD(temp_r5_2, s32 *, 8);
            var_r24 = temp_r24_2 | fn_80081290(w, temp_r4_2);
        } else {
            var_r23 = 0;
            var_r24 = M2C_FIELD(w, PadSlot **, 0xC)->trg | (M2C_FIELD(w, PadSlot **, 8)->trg | (M2C_FIELD(w, PadSlot **, 0)->trg | M2C_FIELD(w, PadSlot **, 4)->trg));
            do {
                temp_r3 = fn_80081290(w, var_r23);
                var_r23 += 1;
                var_r24 |= temp_r3;
            } while ((s32) var_r23 < 4);
        }
        M2C_FIELD(w, u8 *, 0xB18) = (u8) (M2C_FIELD(w, u8 *, 0xB18) + 1);
        M2C_FIELD(w, u8 *, 0xB1A) = (u8) (M2C_FIELD(w, u8 *, 0xB1A) + 1);
        temp_r0_2 = M2C_FIELD(w, u8 *, 0x30);
        switch (temp_r0_2) {                        /* switch 1 - real 7-entry jumptable_8016D660 (states 0-6); state 0 is a no-op fallthrough to the tail, matching retail's own entry 0 target */
        case 0:                                     /* switch 1 */
            break;
        case 1:                                     /* switch 1 */
            fn_800810F0(w);
            if (var_r24 & 0x200) {
                MaybePlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                if ((u8) M2C_FIELD(w, u8 *, 0x33) != 0) {
                    f32 c494 = lbl_8029E494;
                    f32 c498 = lbl_8029E498;
                    f32 c3F4 = lbl_8029E3F4;
                    f32 c49C = lbl_8029E49C;
                    f32 c4A0 = lbl_8029E4A0;
                    f32 c4A4 = lbl_8029E4A4;
                    f32 c4A8 = lbl_8029E4A8;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA48)) = c494;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = c498;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = c3F4;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = c498;
                    M2C_FIELD(w, u8 *, 0x34) = 1U;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA48)) = c49C;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = c4A0;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = c4A4;
                    M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = c4A8;
                    temp_r3_2 = M2C_FIELD(w, u8 *, 0x35);
                    if (temp_r3_2 > (u8) M2C_FIELD(w, u8 *, 0x34)) {
                        M2C_FIELD(w, f32 *, (((temp_r3_2 * 0x10) & 0xFF0) + 0xAC8)) = c494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = c498;
                        M2C_FIELD(w, u8 *, 0x35) = (u8) M2C_FIELD(w, u8 *, 0x34);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xAC8)) = c49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = c4A0;
                    }
                    M2C_FIELD(w, u8 *, 0x30) = 3U;
                    M2C_FIELD(w, f32 *, 0x988) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x98C) = (f32) c498;
                    M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x9AC) = (f32) c4A8;
                } else {
                    M2C_FIELD(w, u8 *, 0x30) = 2U;
                    M2C_FIELD(w, f32 *, 0x988) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x98C) = (f32) lbl_8029E498;
                    M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x99C) = (f32) lbl_8029E4A8;
                }
                MaybePlayUISound(0x178);
            } else {
                if (var_r24 & 8) {
                    if ((u8) M2C_FIELD(w, u8 *, 0x33) != 0) {
                        M2C_FIELD(w, u8 *, 0x33) = 0U;
                        M2C_FIELD(w, f32 *, 0xA08) = (f32) lbl_8029E49C;
                        M2C_FIELD(w, f32 *, 0xA0C) = (f32) lbl_8029E4A0;
                        M2C_FIELD(w, f32 *, 0xA18) = (f32) lbl_8029E4A4;
                        M2C_FIELD(w, f32 *, 0xA1C) = (f32) lbl_8029E4A8;
                        M2C_FIELD(w, f32 *, 0xA28) = (f32) lbl_8029E494;
                        M2C_FIELD(w, f32 *, 0xA2C) = (f32) lbl_8029E498;
                        M2C_FIELD(w, f32 *, 0xA38) = (f32) lbl_8029E4AC;
                        M2C_FIELD(w, f32 *, 0xA3C) = (f32) lbl_8029E498;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (var_r24 & 4) {
                    if ((u8) M2C_FIELD(w, u8 *, 0x33) == 0) {
                        M2C_FIELD(w, u8 *, 0x33) = 1U;
                        M2C_FIELD(w, f32 *, 0xA28) = (f32) lbl_8029E49C;
                        M2C_FIELD(w, f32 *, 0xA2C) = (f32) lbl_8029E4A0;
                        M2C_FIELD(w, f32 *, 0xA38) = (f32) lbl_8029E4A4;
                        M2C_FIELD(w, f32 *, 0xA3C) = (f32) lbl_8029E4A8;
                        M2C_FIELD(w, f32 *, 0xA08) = (f32) lbl_8029E494;
                        M2C_FIELD(w, f32 *, 0xA0C) = (f32) lbl_8029E498;
                        M2C_FIELD(w, f32 *, 0xA18) = (f32) lbl_8029E4AC;
                        M2C_FIELD(w, f32 *, 0xA1C) = (f32) lbl_8029E498;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            break;
        case 2:                                     /* switch 1 */
            fn_800810F0(w);
            if (var_r24 & 0x200) {
                M2C_FIELD(w, u8 *, 0x30) = 1U;
                M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E3C8;
                M2C_FIELD(w, f32 *, 0x99C) = (f32) lbl_8029E498;
                M2C_FIELD(w, f32 *, 0x988) = (f32) lbl_8029E4AC;
                M2C_FIELD(w, f32 *, 0x98C) = (f32) lbl_8029E4A8;
                MaybePlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                temp_r0_3 = M2C_FIELD(w, u8 *, 0x34);
                if (temp_r0_3 == 0) {
                    f32 rate4A8 = lbl_8029E4A8;
                    M2C_FIELD(w, u8 *, 0x30) = 4U;
                    M2C_FIELD(w, u8 *, 0x31) = 0U;
                    M2C_FIELD(w, u8 *, 0x36) = 0U;
                    M2C_FIELD(w, u8 *, 0xB19) = 0U;
                    M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x99C) = rate4A8;
                    M2C_FIELD(w, f32 *, 0x9B8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x9BC) = rate4A8;
                } else {
                    temp_r3_3 = M2C_FIELD(w, u8 *, 0x35);
                    if (temp_r3_3 > temp_r0_3) {
                        M2C_FIELD(w, f32 *, (((temp_r3_3 * 0x10) & 0xFF0) + 0xAC8)) = lbl_8029E494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E498;
                        M2C_FIELD(w, u8 *, 0x35) = (u8) M2C_FIELD(w, u8 *, 0x34);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xAC8)) = lbl_8029E49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E4A0;
                    }
                    M2C_FIELD(w, u8 *, 0x30) = 3U;
                    M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x99C) = (f32) lbl_8029E4A8;
                    M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x9AC) = (f32) lbl_8029E4A8;
                }
                MaybePlayUISound(0x178);
            } else {
                if (var_r24 & 8) {
                    temp_r0_4 = M2C_FIELD(w, u8 *, 0x34);
                    if (temp_r0_4 != 0) {
                        M2C_FIELD(w, f32 *, (((temp_r0_4 * 0x10) & 0xFF0) + 0xA48)) = lbl_8029E494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = lbl_8029E498;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = lbl_8029E3F4;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = lbl_8029E498;
                        M2C_FIELD(w, u8 *, 0x34) = (u8) (M2C_FIELD(w, u8 *, 0x34) - 1);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA48)) = lbl_8029E49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = lbl_8029E4A0;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = lbl_8029E4A4;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = lbl_8029E4A8;
                        temp_r3_4 = M2C_FIELD(w, u8 *, 0x35);
                        if (temp_r3_4 > (u8) M2C_FIELD(w, u8 *, 0x34)) {
                            M2C_FIELD(w, f32 *, (((temp_r3_4 * 0x10) & 0xFF0) + 0xAC8)) = lbl_8029E494;
                            M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E498;
                            M2C_FIELD(w, u8 *, 0x35) = (u8) M2C_FIELD(w, u8 *, 0x34);
                            M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xAC8)) = lbl_8029E49C;
                            M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E4A0;
                        }
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (var_r24 & 4) {
                    temp_r0_5 = M2C_FIELD(w, u8 *, 0x34);
                    if (temp_r0_5 < 3U) {
                        M2C_FIELD(w, f32 *, (((temp_r0_5 * 0x10) & 0xFF0) + 0xA48)) = lbl_8029E494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = lbl_8029E498;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = lbl_8029E3F4;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = lbl_8029E498;
                        M2C_FIELD(w, u8 *, 0x34) = (u8) (M2C_FIELD(w, u8 *, 0x34) + 1);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA48)) = lbl_8029E49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA4C)) = lbl_8029E4A0;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA88)) = lbl_8029E4A4;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x34) * 0x10) + 0xA8C)) = lbl_8029E4A8;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            break;
        case 3:                                     /* switch 1 */
            temp_r3_5 = M2C_FIELD(w, u8 *, 0x3C);
            if ((temp_r3_5 != 4) && ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r3_5 * 4) & 0x3FC)), u8 *, 0x22) == -1)) {
                M2C_FIELD(w, u8 *, 0x3C) = 4U;
            }
            temp_r3_6 = M2C_FIELD(w, u8 *, 0x3D);
            if ((temp_r3_6 != 4) && ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r3_6 * 4) & 0x3FC)), u8 *, 0x22) == -1)) {
                M2C_FIELD(w, u8 *, 0x3D) = 4U;
            }
            temp_r3_7 = M2C_FIELD(w, u8 *, 0x3E);
            if ((temp_r3_7 != 4) && ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r3_7 * 4) & 0x3FC)), u8 *, 0x22) == -1)) {
                M2C_FIELD(w, u8 *, 0x3E) = 4U;
            }
            temp_r3_8 = M2C_FIELD(w, u8 *, 0x3F);
            if ((temp_r3_8 != 4) && ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r3_8 * 4) & 0x3FC)), u8 *, 0x22) == -1)) {
                M2C_FIELD(w, u8 *, 0x3F) = 4U;
            }
            M2C_FIELD(w, u8 *, 0xB1B) = 1U;
            temp_r3_9 = M2C_FIELD(w, u8 *, 0x34);
            for (var_r4 = 0; var_r4 <= (s32) temp_r3_9; var_r4++) {
                if ((u8) M2C_FIELD(w, u8 *, (var_r4 + 0x3C)) != 4) {
                    M2C_FIELD(w, u8 *, 0xB1B) = 0U;
                    break;
                }
            }
            if (var_r24 & 0x200) {
                if ((u8) M2C_FIELD(w, u8 *, 0x33) != 0) {
                    M2C_FIELD(w, u8 *, 0x30) = 1U;
                    M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E3C8;
                    M2C_FIELD(w, f32 *, 0x9AC) = (f32) lbl_8029E498;
                    M2C_FIELD(w, f32 *, 0x988) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x98C) = (f32) lbl_8029E4A8;
                } else {
                    M2C_FIELD(w, u8 *, 0x30) = 2U;
                    M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E3C8;
                    M2C_FIELD(w, f32 *, 0x9AC) = (f32) lbl_8029E498;
                    M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x99C) = (f32) lbl_8029E4A8;
                }
                M2C_FIELD(w, u8 *, 0xB1B) = 0U;
                MaybePlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                if ((u8) M2C_FIELD(w, u8 *, 0xB1B) != 0) {
                    MaybePlayUISound(0x17C);
                } else {
                    M2C_FIELD(w, u8 *, 0x30) = 4U;
                    M2C_FIELD(w, u8 *, 0x31) = 0U;
                    M2C_FIELD(w, u8 *, 0x36) = 0U;
                    M2C_FIELD(w, u8 *, 0xB19) = 0U;
                    M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x9AC) = (f32) lbl_8029E4A8;
                    M2C_FIELD(w, f32 *, 0x9B8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(w, f32 *, 0x9BC) = (f32) lbl_8029E4A8;
                    MaybePlayUISound(0x178);
                }
            } else {
                if (var_r24 & 8) {
loop_76:
                    temp_r6 = M2C_FIELD(w, u8 *, 0x35) + 0x3C;
                    M2C_FIELD(w, u8 *, temp_r6) = (M2C_FIELD(w, u8 *, temp_r6) + 4) % 5;
                    temp_r0_6 = M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0x35) + 0x3C));
                    if (temp_r0_6 != 4) {
                        if ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r0_6 * 4) & 0x3FC)), u8 *, 0x22) == -1) {
                            goto loop_76;
                        }
                    }
                    MaybePlayUISound(0x177);
                    M2C_FIELD(w, u8 *, 0xB1B) = 1U;
                    temp_r3_10 = M2C_FIELD(w, u8 *, 0x34);
                    for (var_r4_2 = 0; var_r4_2 <= (s32) temp_r3_10; var_r4_2++) {
                        if ((u8) M2C_FIELD(w, u8 *, (var_r4_2 + 0x3C)) != 4) {
                            M2C_FIELD(w, u8 *, 0xB1B) = 0U;
                            break;
                        }
                    }
                }
                if (var_r24 & 4) {
loop_84:
                    temp_r6_2 = M2C_FIELD(w, u8 *, 0x35) + 0x3C;
                    M2C_FIELD(w, u8 *, temp_r6_2) = (M2C_FIELD(w, u8 *, temp_r6_2) + 1) % 5;
                    temp_r0_7 = M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0x35) + 0x3C));
                    if (temp_r0_7 != 4) {
                        if ((s8) M2C_FIELD(M2C_FIELD(w, u8 **, ((temp_r0_7 * 4) & 0x3FC)), u8 *, 0x22) == -1) {
                            goto loop_84;
                        }
                    }
                    MaybePlayUISound(0x177);
                    M2C_FIELD(w, u8 *, 0xB1B) = 1U;
                    temp_r3_11 = M2C_FIELD(w, u8 *, 0x34);
                    for (var_r4_3 = 0; var_r4_3 <= (s32) temp_r3_11; var_r4_3++) {
                        if ((u8) M2C_FIELD(w, u8 *, (var_r4_3 + 0x3C)) != 4) {
                            M2C_FIELD(w, u8 *, 0xB1B) = 0U;
                            break;
                        }
                    }
                }
                if (var_r24 & 1) {
                    temp_r0_8 = M2C_FIELD(w, u8 *, 0x35);
                    if (temp_r0_8 != 0) {
                        M2C_FIELD(w, f32 *, (((temp_r0_8 * 0x10) & 0xFF0) + 0xAC8)) = lbl_8029E494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E498;
                        M2C_FIELD(w, u8 *, 0x35) = (u8) (M2C_FIELD(w, u8 *, 0x35) - 1);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xAC8)) = lbl_8029E49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E4A0;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (var_r24 & 2) {
                    temp_r3_12 = M2C_FIELD(w, u8 *, 0x35);
                    if (temp_r3_12 < (u8) M2C_FIELD(w, u8 *, 0x34)) {
                        M2C_FIELD(w, f32 *, (((temp_r3_12 * 0x10) & 0xFF0) + 0xAC8)) = lbl_8029E494;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E498;
                        M2C_FIELD(w, u8 *, 0x35) = (u8) (M2C_FIELD(w, u8 *, 0x35) + 1);
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xAC8)) = lbl_8029E49C;
                        M2C_FIELD(w, f32 *, ((M2C_FIELD(w, u8 *, 0x35) * 0x10) + 0xACC)) = lbl_8029E4A0;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            break;
        case 4:                                     /* switch 1 */
            if (var_r24 & 0x200) {
                if ((u8) M2C_FIELD(w, u8 *, 0x31) != 0) {
                    M2C_FIELD(w, s32 *, 0xB1C) = (s32) (M2C_FIELD(w, s32 *, 0xB1C) | (1 << M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40))));
                    M2C_FIELD(w, u8 *, 0x36) = (u8) M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40));
                    M2C_FIELD(w, u8 *, 0x31) = 0U;
                } else {
                    temp_r3_13 = M2C_FIELD(w, u8 *, 0xB19);
                    if (temp_r3_13 != 0) {
                        M2C_FIELD(w, u8 *, 0xB19) = (u8) (temp_r3_13 - 1);
                        M2C_FIELD(w, s32 *, 0xB20) = (s32) (M2C_FIELD(w, s32 *, 0xB20) | (1 << M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44))));
                        M2C_FIELD(w, u8 *, 0x36) = (u8) M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44));
                        M2C_FIELD(w, u8 *, 0x31) = 1U;
                    } else if ((u8) M2C_FIELD(w, u8 *, 0x34) == 0) {
                        M2C_FIELD(w, u8 *, 0x30) = 2U;
                        M2C_FIELD(w, f32 *, 0x9B8) = (f32) lbl_8029E3C8;
                        M2C_FIELD(w, f32 *, 0x9BC) = (f32) lbl_8029E498;
                        M2C_FIELD(w, f32 *, 0x998) = (f32) lbl_8029E4AC;
                        M2C_FIELD(w, f32 *, 0x99C) = (f32) lbl_8029E4A8;
                    } else {
                        M2C_FIELD(w, u8 *, 0x30) = 3U;
                        M2C_FIELD(w, f32 *, 0x9B8) = (f32) lbl_8029E3C8;
                        M2C_FIELD(w, f32 *, 0x9BC) = (f32) lbl_8029E498;
                        M2C_FIELD(w, f32 *, 0x9A8) = (f32) lbl_8029E4AC;
                        M2C_FIELD(w, f32 *, 0x9AC) = (f32) lbl_8029E4A8;
                    }
                }
                MaybePlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                MaybePlayUISound(0x179);
                if ((u8) M2C_FIELD(w, u8 *, 0x31) != 0) {
                    M2C_FIELD(w, s32 *, 0xB20) = (s32) (M2C_FIELD(w, s32 *, 0xB20) & ~(1 << M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44))));
                    M2C_FIELD(w, u8 *, 0xB19) = (u8) (M2C_FIELD(w, u8 *, 0xB19) + 1);
                    temp_r4_3 = M2C_FIELD(w, u8 *, 0xB19);
                    if (temp_r4_3 > (u8) M2C_FIELD(w, u8 *, 0x34)) {
                        M2C_FIELD(w, u8 *, 0x30) = 5U;
                        M2C_FIELD(w, f32 *, 0xB14) = (f32) lbl_8029E494;
                    } else {
                        M2C_FIELD(w, u8 *, 0x36) = (u8) M2C_FIELD(cf90, u8 *, 0x14 + *(w + (temp_r4_3 + 0x3F)));
loop_112:
                        temp_r6_3 = M2C_FIELD(w, u8 *, 0x36);
                        if (!(M2C_FIELD(w, s32 *, 0xB1C) & (1 << temp_r6_3))) {
                            M2C_FIELD(w, u8 *, 0x36) = (u8) ((temp_r6_3 + 1) % 18);
                            goto loop_112;
                        }
                        M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40)) = temp_r6_3;
                        M2C_FIELD(w, u8 *, 0x31) = 0U;
                    }
                } else {
                    M2C_FIELD(w, s32 *, 0xB1C) = (s32) (M2C_FIELD(w, s32 *, 0xB1C) & ~(1 << M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40))));
                    M2C_FIELD(w, u8 *, 0x36) = (u8) M2C_FIELD(cf90, u8 *, *(w + (M2C_FIELD(w, u8 *, 0xB19) + 0x40)));
loop_116:
                    temp_r6_4 = M2C_FIELD(w, u8 *, 0x36);
                    if (!(M2C_FIELD(w, s32 *, 0xB20) & (1 << temp_r6_4))) {
                        M2C_FIELD(w, u8 *, 0x36) = (u8) ((temp_r6_4 + 1) % 11);
                        goto loop_116;
                    }
                    M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44)) = temp_r6_4;
                    M2C_FIELD(w, u8 *, 0x31) = 1U;
                }
            } else {
                if (var_r24 & 1) {
                    MaybePlayUISound(0x177);
                    if ((u8) M2C_FIELD(w, u8 *, 0x31) != 0) {
                        do {
                            M2C_FIELD(w, u8 *, 0x36) = (u8) ((M2C_FIELD(w, u8 *, 0x36) + 0xA) % 11);
                            temp_r6_5 = M2C_FIELD(w, u8 *, 0x36);
                        } while (!(M2C_FIELD(w, s32 *, 0xB20) & (1 << temp_r6_5)));
                        M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44)) = temp_r6_5;
                    } else {
                        do {
                            M2C_FIELD(w, u8 *, 0x36) = (u8) ((M2C_FIELD(w, u8 *, 0x36) + 0x11) % 18);
                            temp_r6_6 = M2C_FIELD(w, u8 *, 0x36);
                        } while (!(M2C_FIELD(w, s32 *, 0xB1C) & (1 << temp_r6_6)));
                        M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40)) = temp_r6_6;
                    }
                }
                if (var_r24 & 2) {
                    MaybePlayUISound(0x177);
                    if ((u8) M2C_FIELD(w, u8 *, 0x31) != 0) {
                        do {
                            M2C_FIELD(w, u8 *, 0x36) = (u8) ((M2C_FIELD(w, u8 *, 0x36) + 1) % 11);
                            temp_r6_7 = M2C_FIELD(w, u8 *, 0x36);
                        } while (!(M2C_FIELD(w, s32 *, 0xB20) & (1 << temp_r6_7)));
                        M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x44)) = temp_r6_7;
                    } else {
                        do {
                            M2C_FIELD(w, u8 *, 0x36) = (u8) ((M2C_FIELD(w, u8 *, 0x36) + 1) % 18);
                            temp_r6_8 = M2C_FIELD(w, u8 *, 0x36);
                        } while (!(M2C_FIELD(w, s32 *, 0xB1C) & (1 << temp_r6_8)));
                        M2C_FIELD(w, u8 *, (M2C_FIELD(w, u8 *, 0xB19) + 0x40)) = temp_r6_8;
                    }
                }
            }
            break;
        case 5:                                     /* switch 1 */
            M2C_FIELD(w, f32 *, 0xB14) = (f32) (M2C_FIELD(w, f32 *, 0xB14) - lbl_8029E4B0);
            if (M2C_FIELD(w, f32 *, 0xB14) < lbl_8029E4AC) {
                var_r22 = 0;
                var_r21 = 0;
                var_r4_4 = 2;
                if ((u8) M2C_FIELD(w, u8 *, 0x33) != 0) {
                    var_r4_4 = 4;
                }
                var_r23_2 = 0;
                var_r24_2 = (u8 *) &g_levelTransitionParams;
                var_r24_2[2] = M2C_FIELD(w, u8 *, 0xB19);
                var_r24_2[0] = var_r4_4;
loop_146:
                if (var_r23_2 < (s32) M2C_FIELD(w, u8 *, 0xB19)) {
                    temp_r20 = w + var_r23_2;
                    if ((u8) M2C_FIELD(temp_r20, u8 *, 0x3C) < 4U) {
                        if (var_r22 == 0) {
                            var_r21 = var_r23_2;
                            var_r22 = 1;
                        }
                    } else {
                        fn_800811C8(&var_r24_2[4]);
                    }
                    var_r0 = -1U;
                    var_r24_2[4] = M2C_FIELD(temp_r20, u8 *, 0x40);
                    var_r24_2[6] = M2C_FIELD(temp_r20, u8 *, 0x44);
                    temp_r3_14 = M2C_FIELD(temp_r20, u8 *, 0x3C);
                    if (temp_r3_14 <= 3U) {
                        var_r0 = temp_r3_14;
                    }
                    var_r24_2[0xC] = var_r0;
                    var_r24_2 += 0x24;
                    var_r23_2 += 1;
                    goto loop_146;
                }
                if (var_r22 != 0) {
                    M2C_FIELD(w, u8 *, 0x30) = 6U;
                    M2C_FIELD(w, u8 *, 0x37) = (u8) var_r21;
                    memcpy(w + 0x48, cf90 + 0x28, 0x11U);
                    M2C_FIELD(w, u8 *, 0x38) = 2U;
                    M2C_FIELD(w, u8 *, 0x3A) = 0U;
                    M2C_FIELD(w, u8 *, 0x39) = 0U;
                    M2C_FIELD(w, u8 *, 0x3B) = 0U;
                    fn_80081D48(w, (u8) var_r21);
                    temp_r5_3 = w + (var_r21 * 0x10);
                    temp_r4_4 = w + (var_r21 * 0x330);
                    M2C_FIELD(temp_r4_4, f32 *, 0xB48) = (f32) lbl_8029E4B4;
                    M2C_FIELD(temp_r4_4, f32 *, 0xB44) = (f32) lbl_8029E4B4;
                    M2C_FIELD(w, f32 *, 0x9B8) = (f32) lbl_8029E3CC;
                    M2C_FIELD(w, f32 *, 0x9BC) = (f32) lbl_8029E498;
                    M2C_FIELD(temp_r5_3, f32 *, 0x9C8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(temp_r5_3, f32 *, 0x9CC) = (f32) lbl_8029E4A8;
                    M2C_FIELD(w, f32 *, 0xB08) = (f32) lbl_8029E4B8;
                    M2C_FIELD(w, f32 *, 0xB04) = (f32) lbl_8029E4B8;
                    M2C_FIELD(w, f32 *, 0x1BC8) = (f32) lbl_8029E494;
                    M2C_FIELD(w, f32 *, 0x1BC4) = (f32) lbl_8029E494;
                    UpdateVsWizardCursorWidgetPos(w);
                } else {
                    M2C_FIELD(w, u8 *, 0x30) = 0U;
                    g_nextGameStateIndex = 0xE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
            break;
        case 6:                                     /* switch 1 */
            temp_r7 = M2C_FIELD(w, u8 *, 0x37);
            temp_r6_9 = temp_r7 * 5;
            temp_r23 = w + ((temp_r7 * 0x330) + 0xB24);
            temp_r0_9 = w + (((temp_r6_9 + 0x44) * 0x30) + 0xB24);
            if (var_r24 & 0x1000) {
                temp_r5_4 = w + (temp_r7 * 0x10);
                M2C_FIELD(temp_r5_4, f32 *, 0x9C8) = (f32) lbl_8029E3CC;
                temp_r3_15 = w + temp_r6_9;
                M2C_FIELD(temp_r5_4, f32 *, 0x9CC) = (f32) lbl_8029E498;
                temp_r4_5 = (u8 *) &g_levelTransitionParams + (temp_r7 * 0x24);
                var_r5 = temp_r7 + 1;
                var_r6 = 0;
                var_r21_2 = 0;
                M2C_FIELD(temp_r4_5, u8 *, 7) = (u8) M2C_FIELD(temp_r3_15, u8 *, 0x59);
                M2C_FIELD(temp_r4_5, u8 *, 8) = (u8) M2C_FIELD(temp_r3_15, u8 *, 0x5A);
                M2C_FIELD(temp_r4_5, u8 *, 9) = (u8) M2C_FIELD(temp_r3_15, u8 *, 0x5B);
                M2C_FIELD(temp_r4_5, u8 *, 0xA) = (u8) M2C_FIELD(temp_r3_15, u8 *, 0x5C);
                M2C_FIELD(temp_r4_5, u8 *, 0xB) = (u8) M2C_FIELD(temp_r3_15, u8 *, 0x5D);
                temp_r3_16 = M2C_FIELD(w, u8 *, 0xB19);
                for (; var_r5 < (s32) temp_r3_16; var_r5++) {
                    if (((u8) M2C_FIELD(w, u8 *, (var_r5 + 0x3C)) < 4U) && (var_r6 == 0)) {
                        var_r21_2 = var_r5;
                        var_r6 = 1;
                    }
                }
                if (var_r6 != 0) {
                    M2C_FIELD(w, u8 *, 0x30) = 6U;
                    M2C_FIELD(w, u8 *, 0x37) = (u8) var_r21_2;
                    memcpy(w + 0x48, cf90 + 0x28, 0x11U);
                    M2C_FIELD(w, u8 *, 0x38) = 2U;
                    M2C_FIELD(w, u8 *, 0x3A) = 0U;
                    M2C_FIELD(w, u8 *, 0x39) = 0U;
                    M2C_FIELD(w, u8 *, 0x3B) = 0U;
                    fn_80081D48(w, (u8) var_r21_2);
                    temp_r5_5 = w + (var_r21_2 * 0x10);
                    temp_r4_6 = w + (var_r21_2 * 0x330);
                    M2C_FIELD(temp_r4_6, f32 *, 0xB48) = (f32) lbl_8029E4B4;
                    M2C_FIELD(temp_r4_6, f32 *, 0xB44) = (f32) lbl_8029E4B4;
                    M2C_FIELD(temp_r5_5, f32 *, 0x9C8) = (f32) lbl_8029E4AC;
                    M2C_FIELD(temp_r5_5, f32 *, 0x9CC) = (f32) lbl_8029E4A8;
                    M2C_FIELD(w, f32 *, 0xB08) = (f32) lbl_8029E4B8;
                    M2C_FIELD(w, f32 *, 0xB04) = (f32) lbl_8029E4B8;
                    UpdateVsWizardCursorWidgetPos(w);
                } else {
                    M2C_FIELD(w, u8 *, 0x30) = 0U;
                    g_nextGameStateIndex = 0xE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                M2C_FIELD(w, s8 *, 0x32) = 1;
                MaybePlayUISound(0x179);
            } else {
                temp_r3_17 = M2C_FIELD(w, u8 *, 0x38);
                switch ((s32) temp_r3_17) {         /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    if (var_r24 & 0x100) {
                        var_r4_5 = M2C_FIELD(w, u8 *, 0x39);
                        var_r3 = cf90 + 0x5C + ((var_r4_5 * 4) & 0x3FC);
                        temp_r5_6 = M2C_FIELD(w, u8 *, (temp_r6_9 + var_r4_5 + 0x59)) - 1;
                        temp_r6_10 = temp_r0_9 + ((M2C_FIELD(w, u8 *, 0x3B) - 1) * 0x30);
                        temp_r7_2 = temp_r23 + (temp_r5_6 * 0x30);
                        var_r9 = temp_r0_9 + (var_r4_5 * 0x30);
loop_167:
                        temp_r11 = M2C_FIELD(w, u8 *, 0x3B);
                        if ((s32) var_r4_5 < (s32) (temp_r11 - 1)) {
                            temp_r10 = w + ((M2C_FIELD(w, u8 *, 0x37) * 5) + var_r4_5);
                            M2C_FIELD(temp_r10, u8 *, 0x59) = (u8) M2C_FIELD(temp_r10, u8 *, 0x5A);
                            temp_r10_2 = (M2C_FIELD(w, u8 *, 0x37) * 5) + var_r4_5;
                            var_r4_5 += 1;
                            temp_r10_3 = w + temp_r10_2;
                            M2C_FIELD(temp_r10_3, u8 *, 0x6D) = (u8) M2C_FIELD(temp_r10_3, u8 *, 0x6E);
                            temp_f0 = (f32) M2C_FIELD(var_r3, u16 *, 0x114);
                            M2C_FIELD(var_r9, f32 *, 4) = temp_f0;
                            M2C_FIELD(var_r9, f32 *, 0) = temp_f0;
                            temp_f0_2 = (f32) M2C_FIELD(var_r3, u16 *, 0x116);
                            M2C_FIELD(var_r9, f32 *, 0x14) = temp_f0_2;
                            M2C_FIELD(var_r9, f32 *, 0x10) = temp_f0_2;
                            M2C_FIELD(var_r9, f32 *, 0x24) = (f32) lbl_8029E494;
                            M2C_FIELD(var_r9, f32 *, 0x20) = (f32) lbl_8029E494;
                            M2C_FIELD(var_r9, f32 *, 4) = (f32) M2C_FIELD(var_r3, u16 *, 0x110);
                            M2C_FIELD(var_r9, f32 *, 8) = (f32) lbl_8029E4A0;
                            temp_r0_10 = M2C_FIELD(var_r3, u16 *, 0x112);
                            var_r3 += 4;
                            M2C_FIELD(var_r9, f32 *, 0x14) = (f32) temp_r0_10;
                            M2C_FIELD(var_r9, f32 *, 0x18) = (f32) lbl_8029E4A0;
                            var_r9 += 0x30;
                            goto loop_167;
                        }
                        temp_r0_11 = temp_r5_6 + 0x48;
                        M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + temp_r11 + 0x58)) = 0;
                        if ((u8) M2C_FIELD(w, u8 *, temp_r0_11) == 0) {
                            temp_r6_11 = cf90 + 0x5C;
                            temp_r5_7 = temp_r6_11 + (temp_r5_6 * 4);
                            M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + M2C_FIELD(w, u8 *, 0x3B) + 0x6C)) = 0;
                            temp_f2 = (f32) M2C_FIELD(temp_r6_11, u16 *, ((M2C_FIELD(w, u8 *, 0x39) * 4) + 0x110));
                            M2C_FIELD(temp_r7_2, f32 *, 4) = temp_f2;
                            M2C_FIELD(temp_r7_2, f32 *, 0) = temp_f2;
                            temp_f2_2 = (f32) M2C_FIELD(temp_r6_11, u16 *, ((M2C_FIELD(w, u8 *, 0x39) * 4) + 0x112));
                            M2C_FIELD(temp_r7_2, f32 *, 0x14) = temp_f2_2;
                            M2C_FIELD(temp_r7_2, f32 *, 0x10) = temp_f2_2;
                            M2C_FIELD(temp_r7_2, f32 *, 0x24) = (f32) lbl_8029E494;
                            M2C_FIELD(temp_r7_2, f32 *, 0x20) = (f32) lbl_8029E494;
                            M2C_FIELD(temp_r7_2, f32 *, 4) = (f32) M2C_FIELD(temp_r5_7, u16 *, 0);
                            M2C_FIELD(temp_r7_2, f32 *, 8) = (f32) lbl_8029E4A0;
                            M2C_FIELD(temp_r7_2, f32 *, 0x14) = (f32) M2C_FIELD(temp_r5_7, u16 *, 2);
                            M2C_FIELD(temp_r7_2, f32 *, 0x18) = (f32) lbl_8029E4A0;
                        } else {
                            temp_r7_3 = cf90 + 0x5C;
                            M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + M2C_FIELD(w, u8 *, 0x3B) + 0x6C)) = temp_r5_6 + 1;
                            temp_r5_8 = temp_r7_3 + (temp_r5_6 * 4);
                            temp_f2_3 = (f32) M2C_FIELD(temp_r7_3, u16 *, ((M2C_FIELD(w, u8 *, 0x39) * 4) + 0x110));
                            M2C_FIELD(temp_r6_10, f32 *, 4) = temp_f2_3;
                            M2C_FIELD(temp_r6_10, f32 *, 0) = temp_f2_3;
                            temp_f2_4 = (f32) M2C_FIELD(temp_r7_3, u16 *, ((M2C_FIELD(w, u8 *, 0x39) * 4) + 0x112));
                            M2C_FIELD(temp_r6_10, f32 *, 0x14) = temp_f2_4;
                            M2C_FIELD(temp_r6_10, f32 *, 0x10) = temp_f2_4;
                            M2C_FIELD(temp_r6_10, f32 *, 0x24) = (f32) lbl_8029E494;
                            M2C_FIELD(temp_r6_10, f32 *, 0x20) = (f32) lbl_8029E494;
                            M2C_FIELD(temp_r6_10, f32 *, 4) = (f32) M2C_FIELD(temp_r5_8, u16 *, 0);
                            M2C_FIELD(temp_r6_10, f32 *, 8) = (f32) lbl_8029E4A0;
                            M2C_FIELD(temp_r6_10, f32 *, 0x14) = (f32) M2C_FIELD(temp_r5_8, u16 *, 2);
                            M2C_FIELD(temp_r6_10, f32 *, 0x18) = (f32) lbl_8029E4A0;
                        }
                        M2C_FIELD(w, u8 *, temp_r0_11) = M2C_FIELD(w, u8 *, temp_r0_11) + 1;
                        temp_r3_18 = M2C_FIELD(w, u8 *, 0x3B) - 1;
                        M2C_FIELD(w, u8 *, 0x3B) = temp_r3_18;
                        if (temp_r3_18 == 0) {
                            M2C_FIELD(w, u8 *, 0x38) = 2U;
                            temp_r0_12 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                            if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_12)) {
                                M2C_FIELD(temp_r23, f32 *, temp_r0_12) = lbl_8029E4B4;
                                M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                            }
                            UpdateVsWizardCursorWidgetPos(w);
                        } else {
                            temp_r3_19 = M2C_FIELD(w, u8 *, 0x3B);
                            if ((u8) M2C_FIELD(w, u8 *, 0x39) >= temp_r3_19) {
                                M2C_FIELD(w, u8 *, 0x39) = (u8) (temp_r3_19 - 1);
                                UpdateVsWizardCursorWidgetPos(w);
                            }
                        }
                        MaybePlayUISound(0x178);
                        M2C_FIELD(w, s8 *, 0x32) = 1;
                    } else if (var_r24 & 8) {
                        MaybePlayUISound(0x17C);
                    } else if (var_r24 & 4) {
                        M2C_FIELD(w, u8 *, 0x38) = 2U;
                        temp_r0_13 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                        if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_13)) {
                            M2C_FIELD(temp_r23, f32 *, temp_r0_13) = lbl_8029E4B4;
                            M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                        }
                        MaybePlayUISound(0x184);
                        UpdateVsWizardCursorWidgetPos(w);
                    } else {
                        if (var_r24 & 1) {
                            temp_r3_20 = M2C_FIELD(w, u8 *, 0x39);
                            if (temp_r3_20 != 0) {
                                M2C_FIELD(w, u8 *, 0x39) = (u8) (temp_r3_20 - 1);
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 2) {
                            temp_r4_7 = M2C_FIELD(w, u8 *, 0x39);
                            if ((s32) temp_r4_7 < (s32) (M2C_FIELD(w, u8 *, 0x3B) - 1)) {
                                M2C_FIELD(w, u8 *, 0x39) = (u8) (temp_r4_7 + 1);
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    if (var_r24 & 0x100) {
                        temp_r5_9 = M2C_FIELD(w, u8 *, 0x3B);
                        if (temp_r5_9 < 5U) {
                            temp_r4_8 = M2C_FIELD(w, u8 *, 0x3A);
                            if ((u8) M2C_FIELD(w, u8 *, (temp_r4_8 + 0x48)) != 0) {
                                temp_r4_9 = cf90 + 0x5C;
                                temp_r6_12 = temp_r23 + (temp_r4_8 * 0x30);
                                temp_f1 = M2C_FIELD(temp_r6_12, f32 *, 0);
                                temp_r5_10 = temp_r0_9 + (temp_r5_9 * 0x30);
                                M2C_FIELD(temp_r5_10, f32 *, 4) = temp_f1;
                                M2C_FIELD(temp_r5_10, f32 *, 0) = temp_f1;
                                temp_f1_2 = M2C_FIELD(temp_r6_12, f32 *, 0x10);
                                M2C_FIELD(temp_r5_10, f32 *, 0x14) = temp_f1_2;
                                M2C_FIELD(temp_r5_10, f32 *, 0x10) = temp_f1_2;
                                temp_f1_3 = M2C_FIELD(temp_r6_12, f32 *, 0x20);
                                M2C_FIELD(temp_r5_10, f32 *, 0x24) = temp_f1_3;
                                M2C_FIELD(temp_r5_10, f32 *, 0x20) = temp_f1_3;
                                M2C_FIELD(temp_r5_10, f32 *, 4) = (f32) M2C_FIELD(temp_r4_9, u16 *, ((M2C_FIELD(w, u8 *, 0x3B) * 4) + 0x110));
                                M2C_FIELD(temp_r5_10, f32 *, 8) = (f32) lbl_8029E4A0;
                                M2C_FIELD(temp_r5_10, f32 *, 0x14) = (f32) M2C_FIELD(temp_r4_9, u16 *, ((M2C_FIELD(w, u8 *, 0x3B) * 4) + 0x112));
                                M2C_FIELD(temp_r5_10, f32 *, 0x18) = (f32) lbl_8029E4A0;
                                M2C_FIELD(temp_r5_10, f32 *, 0x24) = (f32) lbl_8029E494;
                                M2C_FIELD(temp_r5_10, f32 *, 0x28) = (f32) lbl_8029E4A0;
                                temp_r4_10 = M2C_FIELD(w, u8 *, 0x3A) + 0x48;
                                temp_r3_21 = M2C_FIELD(w, u8 *, temp_r4_10) - 1;
                                M2C_FIELD(w, u8 *, temp_r4_10) = temp_r3_21;
                                if (temp_r3_21 == 0) {
                                    M2C_FIELD(temp_r6_12, f32 *, 0x24) = (f32) lbl_8029E4AC;
                                    M2C_FIELD(temp_r6_12, f32 *, 0x20) = (f32) lbl_8029E4AC;
                                }
                                M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + M2C_FIELD(w, u8 *, 0x3B) + 0x59)) = M2C_FIELD(w, u8 *, 0x3A) + 1;
                                M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + M2C_FIELD(w, u8 *, 0x3B) + 0x6D)) = M2C_FIELD(w, u8 *, 0x3A) + 1;
                                M2C_FIELD(w, u8 *, 0x3B) = (u8) (M2C_FIELD(w, u8 *, 0x3B) + 1);
                                M2C_FIELD(w, s8 *, 0x32) = 1;
                                MaybePlayUISound(0x178);
                            }
                        }
                    } else {
                        if (var_r24 & 1) {
                            temp_r0_14 = M2C_FIELD(w, u8 *, 0x3A);
                            if (temp_r0_14 != 0) {
                                temp_r0_15 = (temp_r0_14 * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_15)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_15) = lbl_8029E494;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                M2C_FIELD(w, u8 *, 0x3A) = (u8) (M2C_FIELD(w, u8 *, 0x3A) - 1);
                                temp_r0_16 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_16)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_16) = lbl_8029E4B4;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                                }
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 2) {
                            temp_r0_17 = M2C_FIELD(w, u8 *, 0x3A);
                            if (temp_r0_17 < 0x10U) {
                                temp_r0_18 = (temp_r0_17 * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_18)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_18) = lbl_8029E494;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                M2C_FIELD(w, u8 *, 0x3A) = (u8) (M2C_FIELD(w, u8 *, 0x3A) + 1);
                                temp_r0_19 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_19)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_19) = lbl_8029E4B4;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                                }
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 4) {
                            temp_r0_20 = M2C_FIELD(w, u8 *, 0x3A);
                            if (temp_r0_20 < 0xCU) {
                                temp_r0_21 = (temp_r0_20 * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_21)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_21) = lbl_8029E494;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                M2C_FIELD(w, u8 *, 0x3A) = (u8) (M2C_FIELD(w, u8 *, 0x3A) + 5);
                                temp_r0_22 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_22)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_22) = lbl_8029E4B4;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                                }
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 8) {
                            temp_r4_11 = M2C_FIELD(w, u8 *, 0x3A);
                            if (temp_r4_11 < 5U) {
                                if ((u8) M2C_FIELD(w, u8 *, ((M2C_FIELD(w, u8 *, 0x37) * 5) + 0x59)) != 0) {
                                    temp_r0_23 = (temp_r4_11 * 0x30) + 0x24;
                                    if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_23)) {
                                        M2C_FIELD(temp_r23, f32 *, temp_r0_23) = lbl_8029E494;
                                        M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4A0;
                                    }
                                    M2C_FIELD(w, u8 *, 0x38) = 1U;
                                    M2C_FIELD(w, u8 *, 0x39) = (u8) (M2C_FIELD(w, u8 *, 0x3B) - 1);
                                    MaybePlayUISound(0x184);
                                    UpdateVsWizardCursorWidgetPos(w);
                                } else {
                                    MaybePlayUISound(0x17C);
                                }
                            } else {
                                temp_r0_24 = (temp_r4_11 * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_24)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_24) = lbl_8029E494;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                M2C_FIELD(w, u8 *, 0x3A) = (u8) (M2C_FIELD(w, u8 *, 0x3A) - 5);
                                temp_r0_25 = (M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x24;
                                if (lbl_8029E4AC != M2C_FIELD(temp_r23, f32 *, temp_r0_25)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_25) = lbl_8029E4B4;
                                    M2C_FIELD(temp_r23, f32 *, ((M2C_FIELD(w, u8 *, 0x3A) * 0x30) + 0x28)) = lbl_8029E4BC;
                                }
                                MaybePlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(w);
                            }
                        }
                    }
                    break;
                }
            }
            break;
        }
        var_r20 = 0;
        var_r21_3 = w + 0xB24;
        do {
            TickApproachIntegratorWidget(var_r21_3);
            TickApproachIntegratorWidget(var_r21_3 + 0x10);
            TickApproachIntegratorWidget(var_r21_3 + 0x20);
            var_r20 += 1;
            var_r21_3 += 0x30;
        } while (var_r20 < 0x59);
        var_r20_2 = 0;
        var_r21_4 = w + 0x984;
        do {
            TickApproachIntegratorWidget(var_r21_4);
            var_r20_2 += 1;
            var_r21_4 += 0x10;
        } while (var_r20_2 < 0x19);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E4B0);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, lbl_8029E4B0);
        }
        var_r31 += 1;
        goto loop_243;
    }
}
