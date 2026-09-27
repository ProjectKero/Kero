#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeUpdateSuddenDeathThrowResult.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/ResetThrowResultLayoutPhase2.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/fn_80006414.h"
#include "game/fn_80006AA4.h"

extern const f32 lbl_8029DE88, lbl_8029DE8C, lbl_8029DE90, lbl_8029DE94, lbl_8029DE98;
extern const f32 lbl_8029DE9C, lbl_8029DEA0, lbl_8029DEA4, lbl_8029DEA8, lbl_8029DEAC;
extern const f32 lbl_8029DEB0, lbl_8029DEB4, lbl_8029DEB8, lbl_8029DEBC, lbl_8029DEC0;
extern const f32 lbl_8029DEC4, lbl_8029DEC8, lbl_8029DECC, lbl_8029DED0, lbl_8029DED4;
extern const f32 lbl_8029DED8, lbl_8029DEDC, lbl_8029DEE0, lbl_8029DEE4, lbl_8029DEE8;
extern const f32 lbl_8029DEEC, lbl_8029DEF0, lbl_8029DEF4, lbl_8029DEF8, lbl_8029DEFC;

/**
 * @note Address: 0x80069BE0
 * @note Size: 0x1494
 * @note Match: 82.52% (fuzzy)
 *
 * Attract Mode's slot-7 per-"kind" sub-state handler (see
 * game/sweep_data/sweep_data_8016A5F8.c's own `lbl_8016E77C` table
 * comment) - by far the largest of the 10 entries. Runs while the active
 * player's throw-result caption/board is on screen (see
 * game/LevelStateUpdateAttractMode.c's own top comment): first
 * accumulates the active pad's own analog-stick tilt into a persistent
 * X/Y "flick" counter (`sub->unk0`/`sub->unk4`, wrapping every 0x1E units
 * into `sub->unk808`/`+4`'s own -0x1F4..0x1F4 range) and OR's the real
 * D-pad-shaped bits 1/2/4/8 (PAD_BUTTON_LEFT/RIGHT/DOWN/UP) into a local
 * event mask alongside the pad's own real `trg` bits (so a stick flick is
 * treated exactly like a D-pad press) - then dispatches on
 * `sub->unk9` (the "throw-result board" sub-state: 0 = idle/waiting,
 * 1/2 = 2 different board layouts, each installed by ResetThrowResultLayoutPhase1/
 * ResetThrowResultLayoutPhase2 respectively, 3 = "board dismissed", default = -1 "no
 * change").
 *
 * The core "which sound/caption to show" mechanism: whenever the event
 * mask's PAD_BUTTON_A bit is set (sub-state 1's own "advance a throw"
 * path), the active player's own 5-entry throw-outcome-code array
 * (`g_levelData + activePlayer*0xA0 + 0x14 + slot + 0x71`, values 4-17)
 * is read for the CURRENT throw slot and fed through an identical
 * 4-way grouping switch TWICE (once for "advance" and once for "undo"):
 * codes {7,9,12,13,16} -> `MaybePlayUISound(0x155)`, {5,10,11,14,17} ->
 * `0x156`, {4,6,8} -> `0x157`, {15} -> `0x158` - i.e. the 14 possible
 * per-throw outcome codes collapse to only 4 shared sound effects,
 * grouped by (as far as could be determined from this function's own
 * control flow) throw-distance/quality tier, NOT by character identity:
 * the array is indexed by the ACTIVE PLAYER's own current-throw-slot
 * counter (`sub->unkC`/`unkD`, incremented/decremented like a small
 * deque, capped at 4-5 entries) rather than by any per-character
 * selector, and is a completely different array (different base, index
 * source, and value domain) than the per-character
 * voice-bank tables `lbl_8016E728`/`g_sfxBanks` (game/LevelStateAttractMode.c) -
 * those are indexed by `g_levelTransitionParams` at level-SETUP time,
 * not by anything derived from this per-throw slot counter. No pointer
 * table referencing the project's trophy/name string blob
 * (game/sweep_data/sweep_data_80143640.c's own `"#1 Scooter"`-style
 * entries) was found anywhere in this function or its 5 callees either.
 *
 * The actual on-screen CAPTION text is not composed here: `fn_80006AA4`
 * (called with the same +0x71 outcome code) is what re-points the live
 * caption Actor (`g_levelData+0x298`) at one of 14 pre-existing,
 * pre-composed per-outcome caption Actors (`g_renderSlotHandleTable[code+0x12A]`,
 * i.e. slots 302-315) - see that function's own top comment for the full
 * mechanism and why the literal caption strings could not be
 * independently recovered from static analysis alone.
 *
 * Real struct shape of the `sub` working record (`g_levelData+0x808`)
 * and the active player's own throw-record array are NOT independently
 * confirmed - kept as raw offset casts, same convention as
 * game/LevelStateUpdateAttractMode.c's own top comment. Confirmed via
 * m2c (build/GKREB2/asm/auto_01_80069BE0_text.s) + ground-truth disasm
 * of both internal jump tables (`jumptable_8016C2D8`/`jumptable_8016C310`,
 * game/sweep_data/sweep_data_8016A5F8.c); NonMatching, first cut - not
 * chased to byte-exact given the size of this function.
 *
 * INVESTIGATED 2026-09-05/06 (relocation-SET comparison of retail's real
 * disasm vs this compile's own object): `jumptable_8016C2D8`/
 * `jumptable_8016C310` show as "missing" from this compile's own
 * relocations, but they are NOT actually missing - this file's own switch
 * statements for the 2 identical 4-way sound-group dispatches (grouping
 * confirmed correct: {7,9,12,13,16}/{5,10,11,14,17}/{4,6,8}/{15}, matching
 * both real tables' own 14-entry contents index-for-index) DO compile to
 * real jump tables, just MWCC's own per-object anonymous pool labels
 * instead of the specific named symbols dtk assigns retail's already-
 * linked copy - the accepted "static/compiler-synthesized data with no
 * symbols.txt entry" residual class (see kero_raw_bytes_match_two_bugs_fixed
 * memory), not a real bug.
 *
 * REINVESTIGATED 2026-09-06 with a real `rawdiff` cross-check (not just
 * the fuzzy score): the earlier claim that 5 blocks were "individually
 * byte-correct at their own address range" did NOT hold up - a genuine
 * `tools/elfutil.py rawdiff` showed this compile's very first prologue
 * instruction already differed (frame 0xE0 vs retail's real 0xA0), because
 * those 5 blocks' fix had over-corrected: EVERY reused `.sdata2` constant
 * in a block got promoted to a persistent local, even ones only read in
 * that block's own pre-loop/pre-call straight-line setup section with no
 * loop or call afterward to actually require a callee-saved register.
 * Fixed by narrowing each such constant's C scope to a nested `{ }` block
 * that closes before the next loop/call, so it only ever needs a plain
 * volatile scratch FP register (matching retail's real choice) - applied
 * to case 0's if-branch, case 1's if-branch, and case 2's B-button reset
 * block (kDE94/kDE9C/kDEAC/kDEC4 in each, verified individually via
 * `rawdiff` after each edit). Case 0's else-branch and case 1's
 * else-branch already had no loop/call spanning their locals and needed
 * no change.
 *
 * A second, more fundamental structural bug found the same way: the
 * function-scope `u8 *c = (u8*)ctx;` local (used for `c[0xE]`-style active-
 * player-index lookups in 9 separate spots throughout the function,
 * including 3 spots reached only after multiple intervening
 * `MaybePlayUISound`/`fn_80006AA4`/`MTRandom` calls) forced MWCC to keep it
 * alive in a callee-saved GPR for the ENTIRE function just for those late
 * reuses. Retail instead re-reads `g_levelData` (the real global backing
 * this data, per this file's own top comment) FRESH at each of those
 * sites - the same "don't cache across a scope boundary" default already
 * used elsewhere in this cluster (see ResetThrowResultLayoutPhase1.c's own top comment,
 * point 2). Replacing every `c[...]`/`c + ...` use with a fresh
 * `(u8*)g_levelData + ...` re-read (dropping the `c` local; `ctx` itself
 * is still used once, directly, for `sub = (u8*)ctx + 0x808`) freed 2 GPRs
 * and 3 FPRs. Combined with the scope-narrowing fix above, this compile's
 * prologue is now BYTE-IDENTICAL to retail's (same 0xA0 frame, same 4
 * GPRs r28-r31, same 5 FPRs f27-f31, same save order) - confirmed via
 * direct `rawdiff`, not just a fuzzy-percent guess. fuzzy_match_percent
 * moved 70.82% -> 74.23% as a direct, verified result (raw word-diff count
 * 1256 -> 1210).
 *
 * Remaining gap is real but NOT chased further this pass: past the
 * prologue, several locals (e.g. `sub`/`player`/`mask` in the very first
 * few statements) land in a correct SET of callee-saved registers but a
 * different specific NUMBER than retail assigns them - a genuine register-
 * rotation/tie-break residual (see kero_register_tiebreak_playbook
 * memory), not a logic bug; every field/global/branch touched by this
 * pass was independently verified correct via disasm. `tools/permuter_run.py`
 * (PERM_LINESWAP-style search) is the recommended next tool for this
 * specific residual class rather than further hand-tracing, given this
 * function's size (0x1494 bytes). `lbl_8029DF00`/`lbl_8029DF08` (real
 * `double`s, exactly 2^52 and 2^52+2^31 - the classic "magic-double
 * integer-to-float" bias constants) are used by retail's own
 * `MTRandom() & 0x7FFF` -> float conversions inside the per-slot init
 * loops and the `sub[0xB]*0x35`/`sub[0xC]*...`-style signed int-to-float
 * conversions - a plain `(f32)(...)` cast already reaches for this same
 * mechanism automatically once the surrounding block's other register
 * pressure matches retail's own (confirmed: these now resolve to their
 * real named symbols in the 3 fixed blocks above instead of anonymous
 * pool labels).
 *
 * NOTE: this pass could not run a full `ninja build/GKREB2/main.dol` to
 * sanity-check the complete link - the shared `orig/GKREB2` checkout (the
 * extracted retail disc image every worktree's dtk split depends on) was
 * found wiped empty on the shared main checkout partway through the prior
 * session, from a cause outside this worktree's own actions; this was
 * fixed for this pass by the coordinator re-junctioning `orig`/
 * `tools/m2c`/`tools/permuter` to the main checkout's shared copies. Every
 * fix in this file was verified via a real per-function `ninja` build
 * (`build/GKREB2/src/game/MaybeUpdateSuddenDeathThrowResult.o`) diffed
 * against this worktree's own `build/GKREB2/obj/*.o` retail passthrough
 * object via `tools/elfutil.py rawdiff`/`diff`, plus a full
 * `ninja build/GKREB2/report.json` to confirm the real aggregate
 * `fuzzy_match_percent` moved as expected.
 */
s32 MaybeUpdateSuddenDeathThrowResult(void *ctx, PadSlot *pad, f32 dt) {
    u8 *sub = (u8 *) ctx + 0x808;
    u8 *player = (u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0) + 0x14;
    u32 mask = pad->trg;
    s8 stickX = pad->prevStickX;
    s8 stickY = pad->prevStickY;

    if (stickX < -0x1E) {
        if (*(s32 *) (sub + 0) == 0) {
            mask |= PAD_BUTTON_LEFT;
        }
        *(s32 *) (sub + 0) = stickX + *(s32 *) (sub + 0) + 0x1E;
    } else if (stickX > 0x1E) {
        if (*(s32 *) (sub + 0) == 0) {
            mask |= PAD_BUTTON_RIGHT;
        }
        *(s32 *) (sub + 0) = (stickX + *(s32 *) (sub + 0)) - 0x1E;
    } else {
        *(s32 *) (sub + 0) = 0;
    }

    if (stickY < -0x1E) {
        if (*(s32 *) (sub + 4) == 0) {
            mask |= PAD_BUTTON_DOWN;
        }
        *(s32 *) (sub + 4) = stickY + *(s32 *) (sub + 4) + 0x1E;
    } else if (stickY > 0x1E) {
        if (*(s32 *) (sub + 4) == 0) {
            mask |= PAD_BUTTON_UP;
        }
        *(s32 *) (sub + 4) = (stickY + *(s32 *) (sub + 4)) - 0x1E;
    } else {
        *(s32 *) (sub + 4) = 0;
    }

    if (*(s32 *) (sub + 0) < -0x1F4) {
        mask |= PAD_BUTTON_LEFT;
        *(s32 *) (sub + 0) += 0xC8;
    } else if (*(s32 *) (sub + 0) > 0x1F4) {
        mask |= PAD_BUTTON_RIGHT;
        *(s32 *) (sub + 0) -= 0xC8;
    }
    if (*(s32 *) (sub + 4) < -0x1F4) {
        mask |= PAD_BUTTON_DOWN;
        *(s32 *) (sub + 4) += 0xC8;
    } else if (*(s32 *) (sub + 4) > 0x1F4) {
        mask |= PAD_BUTTON_UP;
        *(s32 *) (sub + 4) -= 0xC8;
    }

    switch (sub[9]) {
    default:
        return -1;
    case 3:
        return (*(u8 *) (sub + 0x928) == 0) ? 0 : -1;

    case 0:
        if (mask & PAD_BUTTON_B) {
            u8 *rec = (u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0);
            s32 i;
            u8 *e;

            if ((rec[0x14] != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                /* Retail caches each 2+-use constant here into a local
                 * (5 of them - kDE90/kDEB0/kDEB4/kDEB8, plus the
                 * implicit MTRandom-conversion magic-double bias - stay
                 * resident in real callee-saved FP registers across the
                 * loop's own MTRandom() calls) instead of re-reading
                 * every global fresh at every use, confirmed via
                 * ground-truth disasm - same pattern already fixed on
                 * the sibling ResetThrowResultLayoutPhase1.c. */
                f32 kDE90;
                f32 kDEB0;
                f32 kDEB4;
                f32 kDEB8;

                e = sub + 0x558;
                *(f32 *) (sub + 0x82C) = lbl_8029DE88;
                *(f32 *) (sub + 0x83C) = lbl_8029DE8C;
                kDE90 = lbl_8029DE90;
                *(f32 *) (sub + 0x840) = kDE90;
                *(f32 *) (sub + 0x830) = kDE90;
                /* kDE94/kDE9C/kDEAC are only referenced in this pre-loop
                 * setup section (never inside the loop below) - scoping
                 * them to their own nested block that closes before the
                 * loop begins matches retail's real register choice: they
                 * stay in plain volatile scratch FP registers instead of
                 * being promoted to callee-saved ones like the 4 constants
                 * above/below that must actually survive the loop's own
                 * MTRandom() calls. */
                {
                    f32 kDE94 = lbl_8029DE94;
                    f32 kDE9C = lbl_8029DE9C;
                    f32 kDEAC = lbl_8029DEAC;

                    *(f32 *) (sub + 0x84C) = kDE94;
                    *(f32 *) (sub + 0x85C) = lbl_8029DE98;
                    *(f32 *) (sub + 0x860) = kDE9C;
                    *(f32 *) (sub + 0x850) = kDE9C;
                    *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                    *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                    *(f32 *) (sub + 0x8A0) = kDE9C;
                    *(f32 *) (sub + 0x890) = kDE9C;
                    *(f32 *) (sub + 0x8EC) = kDE94;
                    *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                    *(f32 *) (sub + 0x900) = kDEAC;
                    *(f32 *) (sub + 0x8F0) = kDEAC;
                }
                kDEB0 = lbl_8029DEB0;
                kDEB4 = lbl_8029DEB4;
                kDEB8 = lbl_8029DEB8;
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = kDEB0;
                    *(f32 *) (e + 0x24) = kDEB4;
                    *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x44) = kDEB4;
                    e += 0x50;
                }
                /* Retail re-reads these 2 fresh after the loop instead
                 * of reusing the still-live kDEB4/kDE9C values above -
                 * matching the project's usual "don't cache across a
                 * scope boundary" default. */
                *(f32 *) (sub + 0x7FC) = lbl_8029DEB4;
                *(f32 *) (sub + 0x800) = lbl_8029DE9C;
                *(f32 *) (sub + 0x81C) = lbl_8029DEB4;
            } else {
                /* Same constant-caching pattern - here retail keeps
                 * ALL 5 reused constants (kDE9C/kDEC4/kDEC8/kDECC/
                 * kDEB4) live in scratch FP registers straight through
                 * to the very last store, since this whole block is a
                 * single straight-line run with no intervening call. */
                f32 kDE9C = lbl_8029DE9C;
                f32 kDEC4 = lbl_8029DEC4;
                f32 kDEC8 = lbl_8029DEC8;
                f32 kDECC = lbl_8029DECC;
                f32 kDEB4 = lbl_8029DEB4;

                *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
                *(f32 *) (sub + 0x83C) = lbl_8029DEC0;
                *(f32 *) (sub + 0x840) = kDE9C;
                *(f32 *) (sub + 0x830) = kDE9C;
                *(f32 *) (sub + 0x84C) = kDEC4;
                *(f32 *) (sub + 0x85C) = kDEC8;
                *(f32 *) (sub + 0x860) = kDECC;
                *(f32 *) (sub + 0x850) = kDECC;
                *(f32 *) (sub + 0x86C) = kDEC4;
                *(f32 *) (sub + 0x87C) = kDEC8;
                *(f32 *) (sub + 0x880) = kDECC;
                *(f32 *) (sub + 0x870) = kDECC;
                *(f32 *) (sub + 0x7FC) = kDEB4;
                *(f32 *) (sub + 0x800) = kDE9C;
                *(f32 *) (sub + 0x81C) = kDEB4;
            }
            sub[9] = 3;
            ClearPadSlotFlags(1);
            sub[8] = 0;
            *(f32 *) (sub + 0x930) = lbl_8029DEB4;
            *(f32 *) (sub + 0x934) = lbl_8029DED0;
            MaybePlayUISound(0x188);
        } else if (mask & PAD_BUTTON_A) {
            MaybePlayUISound(0x178);
            if (sub[0xB] != 0) {
                ResetThrowResultLayoutPhase2(sub);
            } else {
                ResetThrowResultLayoutPhase1(sub);
            }
        } else {
            if (mask & PAD_BUTTON_UP) {
                if (sub[0xB] != 0) {
                    MaybePlayUISound(0x184);
                    sub[0xB] = 0;
                    *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_DOWN) {
                if (sub[0xB] == 0) {
                    MaybePlayUISound(0x184);
                    sub[0xB] = 1;
                    *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 1:
        if (mask & PAD_BUTTON_B) {
            u8 *rec = (u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0);

            if ((rec[0x14] != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                /* Byte-identical block to case 0's own B-button
                 * if-branch above - same constant-caching fix applies
                 * (confirmed via ground-truth disasm, identical
                 * instruction sequence at a different address). */
                u8 *e = sub + 0x558;
                s32 i;
                f32 kDE90 = lbl_8029DE90;
                f32 kDEB0 = lbl_8029DEB0;
                f32 kDEB4 = lbl_8029DEB4;
                f32 kDEB8 = lbl_8029DEB8;

                *(f32 *) (sub + 0x82C) = lbl_8029DE88;
                *(f32 *) (sub + 0x83C) = lbl_8029DE8C;
                *(f32 *) (sub + 0x840) = kDE90;
                *(f32 *) (sub + 0x830) = kDE90;
                /* kDE94/kDE9C/kDEAC are only referenced in this pre-loop
                 * setup section, same real gap (and same fix) as case 0's
                 * own if-branch above. */
                {
                    f32 kDE94 = lbl_8029DE94;
                    f32 kDE9C = lbl_8029DE9C;
                    f32 kDEAC = lbl_8029DEAC;

                    *(f32 *) (sub + 0x84C) = kDE94;
                    *(f32 *) (sub + 0x85C) = lbl_8029DE98;
                    *(f32 *) (sub + 0x860) = kDE9C;
                    *(f32 *) (sub + 0x850) = kDE9C;
                    *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                    *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                    *(f32 *) (sub + 0x8A0) = kDE9C;
                    *(f32 *) (sub + 0x890) = kDE9C;
                    *(f32 *) (sub + 0x8EC) = kDE94;
                    *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                    *(f32 *) (sub + 0x900) = kDEAC;
                    *(f32 *) (sub + 0x8F0) = kDEAC;
                }
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = kDEB0;
                    *(f32 *) (e + 0x24) = kDEB4;
                    *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x44) = kDEB4;
                    e += 0x50;
                }
                *(f32 *) (sub + 0x7FC) = lbl_8029DEB4;
                *(f32 *) (sub + 0x800) = lbl_8029DE9C;
                *(f32 *) (sub + 0x81C) = lbl_8029DEB4;
                sub[9] = 3;
                ClearPadSlotFlags(1);
                sub[8] = 0;
                *(f32 *) (sub + 0x930) = lbl_8029DEB4;
                *(f32 *) (sub + 0x934) = lbl_8029DED0;
                MaybePlayUISound(0x188);
            } else {
                u8 *e = sub + 0x558;
                s32 i;

                /* Same constant-caching pattern as the if-branch above,
                 * confirmed via ground-truth disasm - but same real gap
                 * as case 0's if-branch had before its own fix: kDE9C/
                 * kDEC4/kDEAC are only ever read in this pre-loop setup
                 * section (never inside the loop), so they get their own
                 * nested scope that closes before the loop begins,
                 * matching retail's real choice of plain volatile scratch
                 * FP registers for them - only kDE90/kDEB0/kDEB4/kDEB8
                 * (which the loop's own MTRandom() calls require to
                 * survive) stay resident in real callee-saved registers. */
                f32 kDE90 = lbl_8029DE90;
                f32 kDEB0 = lbl_8029DEB0;
                f32 kDEB4 = lbl_8029DEB4;
                f32 kDEB8 = lbl_8029DEB8;

                MaybePlayUISound(0x17B);
                sub[9] = 0;
                *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
                *(f32 *) (sub + 0x83C) = lbl_8029DED8;
                *(f32 *) (sub + 0x840) = kDE90;
                *(f32 *) (sub + 0x830) = kDE90;
                {
                    f32 kDE9C = lbl_8029DE9C;
                    f32 kDEC4 = lbl_8029DEC4;
                    f32 kDEAC = lbl_8029DEAC;

                    *(f32 *) (sub + 0x84C) = kDEC4;
                    *(f32 *) (sub + 0x85C) = lbl_8029DEDC;
                    *(f32 *) (sub + 0x860) = kDE9C;
                    *(f32 *) (sub + 0x850) = kDE9C;
                    *(f32 *) (sub + 0x86C) = kDEC4;
                    *(f32 *) (sub + 0x87C) = lbl_8029DEE0;
                    *(f32 *) (sub + 0x880) = kDEAC;
                    *(f32 *) (sub + 0x870) = kDEAC;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEE4;
                    *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                    *(f32 *) (sub + 0x81C) = lbl_8029DEE8;
                    *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                    *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                    *(f32 *) (sub + 0x8A0) = kDE9C;
                    *(f32 *) (sub + 0x890) = kDE9C;
                    *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
                    *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                    *(f32 *) (sub + 0x900) = kDEAC;
                    *(f32 *) (sub + 0x8F0) = kDEAC;
                }
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = kDEB0;
                    *(f32 *) (e + 0x24) = kDEB4;
                    *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x44) = kDEB4;
                    e += 0x50;
                }
            }
        } else if (mask & PAD_BUTTON_A) {
            u8 slot = sub[0xC];
            u8 *rec = (u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0);
            s32 remaining = ((PlayerRecord *) rec)->thrownCount - 1;
            s32 thisOne = (rec + slot)[0x85] - 1;
            s32 kind;

            if (thisOne < 0) {
                kind = 4;
            } else if (thisOne < 3) {
                kind = 0;
            } else if (remaining < 0) {
                kind = 1;
            } else if (remaining == (s32) slot) {
                kind = 2;
            } else {
                kind = 3;
            }

            switch (kind) {
            case 0: {
                u8 idx = sub[0xC];
                s32 pos;
                u8 *e;
                s32 i;

                MaybePlayUISound(0x131);
                fn_80006AA4(player[idx + 0x71]);
                if (player[0x77] > idx) {
                    player[0x77] -= 1;
                    *(f32 *) (sub + 0x90C) = (f32) (((player[0x77] - 1) * 0x43) + 9);
                    *(f32 *) (sub + 0x910) = lbl_8029DED0;
                }

                /* pos/e are only read/written inside the loop below - not
                 * across the 2 calls above - so they're computed here
                 * (matching retail's real choice of plain volatile
                 * scratch registers for them) instead of upfront before
                 * the calls, which would otherwise force them into
                 * callee-saved registers for no reason. */
                pos = (idx * 0x43) + 0xB4;
                e = sub + (idx * 0x50);
                for (i = idx; i < 4; i++) {
                    player[i + 0x71] = player[i + 0x72];
                    *(f32 *) (e + 0x55C) = (f32) pos;
                    *(f32 *) (e + 0x558) = (f32) (((i + 1) * 0x43) + 0xB4);
                    *(f32 *) (e + 0x560) = lbl_8029DED0;
                    pos += 0x43;
                    e += 0x50;
                }

                player[0x75] = 0;
                if (((u8 *) player)[sub[0xC] + 0x71] == 0) {
                    u8 curSlot;
                    s32 kind2;
                    u8 *slotRec = sub + (sub[0xC] * 0x50);

                    *(f32 *) (slotRec + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (slotRec + 0x580) = lbl_8029DE9C;
                    if (sub[0xC] != 0) {
                        sub[0xC] -= 1;
                    }
                    slotRec = sub + (sub[0xC] * 0x50);
                    *(f32 *) (slotRec + 0x580) = lbl_8029DE9C;

                    curSlot = sub[0xC];
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->thrownCount - 1;
                    thisOne = ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0) + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind2 = 4;
                    } else if (thisOne < 3) {
                        kind2 = 0;
                    } else if (remaining < 0) {
                        kind2 = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind2 = 2;
                    } else {
                        kind2 = 3;
                    }
                    if (kind2 == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);
                }
                break;
            }
            case 1: {
                f32 pos;

                fn_80006AA4(player[slot + 0x71]);
                player[0x77] = sub[0xC] + 1;
                pos = (f32) ((sub[0xC] * 0x43) + 9);
                *(f32 *) (sub + 0x90C) = pos;
                *(f32 *) (sub + 0x908) = pos;
                *(f32 *) (sub + 0x940) = lbl_8029DEEC;
                *(f32 *) (sub + 0x944) = lbl_8029DE9C;

                switch (((u8 *) player)[sub[0xC] + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    MaybePlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    MaybePlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    MaybePlayUISound(0x157);
                    break;
                case 15:
                    MaybePlayUISound(0x158);
                    break;
                }
                break;
            }
            case 2:
                MaybePlayUISound(0x178);
                fn_80006AA4(0);
                player[0x77] = 0;
                *(f32 *) (sub + 0x940) = lbl_8029DEB4;
                *(f32 *) (sub + 0x944) = lbl_8029DED0;
                break;
            case 3:
                MaybePlayUISound(0x178);
                fn_80006AA4(0);
                fn_80006AA4(((u8 *) player)[sub[0xC] + 0x71]);
                player[0x77] = sub[0xC] + 1;
                *(f32 *) (sub + 0x90C) = (f32) ((sub[0xC] * 0x43) + 9);
                *(f32 *) (sub + 0x910) = lbl_8029DED0;

                switch (((u8 *) player)[sub[0xC] + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    MaybePlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    MaybePlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    MaybePlayUISound(0x157);
                    break;
                case 15:
                    MaybePlayUISound(0x158);
                    break;
                }
                break;
            default:
                MaybePlayUISound(0x17C);
                break;
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (sub[0xC] != 0) {
                    s32 kind;
                    u8 curSlot;
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (sub[0xC] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    sub[0xC] -= 1;
                    e0 = sub + (sub[0xC] * 0x50);
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);

                    curSlot = sub[0xC];
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->thrownCount - 1;
                    thisOne = ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0) + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = sub[0xC];
                if ((curIdx < 4U) && (player[curIdx + 0x72] != 0)) {
                    s32 kind;
                    u8 curSlot;
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (sub[0xC] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    sub[0xC] += 1;
                    e0 = sub + (sub[0xC] * 0x50);
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);

                    curSlot = sub[0xC];
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->thrownCount - 1;
                    thisOne = ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0) + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 2:
        if (mask & PAD_BUTTON_B) {
            u8 *e = sub + 0x558;
            s32 i;
            u32 r;
            f32 f2, f4;

            /* Same constant-caching pattern established above. Only
             * kDE90/kDEB4/kDEB8/kDEF8 truly need to survive across this
             * block's own repeated MTRandom() calls below and so stay in
             * real callee-saved registers; kDE9C/kDEC4/kDEAC are only
             * referenced in the pre-MTRandom() setup section, so (same
             * fix as case 0/case 1 above) they get their own nested scope
             * that closes before the first MTRandom() call. */
            f32 kDE90;
            f32 kDEB4;
            f32 kDEB8;
            f32 kDEF8;

            MaybePlayUISound(0x17B);
            sub[9] = 0;
            *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
            *(f32 *) (sub + 0x83C) = lbl_8029DED8;
            kDE90 = lbl_8029DE90;
            *(f32 *) (sub + 0x840) = kDE90;
            *(f32 *) (sub + 0x830) = kDE90;
            {
                f32 kDE9C = lbl_8029DE9C;
                f32 kDEC4 = lbl_8029DEC4;
                f32 kDEAC = lbl_8029DEAC;

                *(f32 *) (sub + 0x84C) = kDEC4;
                *(f32 *) (sub + 0x85C) = lbl_8029DEDC;
                *(f32 *) (sub + 0x860) = kDE9C;
                *(f32 *) (sub + 0x850) = kDE9C;
                *(f32 *) (sub + 0x86C) = kDEC4;
                *(f32 *) (sub + 0x87C) = lbl_8029DEE0;
                *(f32 *) (sub + 0x880) = kDEAC;
                *(f32 *) (sub + 0x870) = kDEAC;
                *(f32 *) (sub + 0x7DC) = lbl_8029DEE4;
                *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                *(f32 *) (sub + 0x81C) = lbl_8029DEE8;
                *(f32 *) (sub + 0x8AC) = lbl_8029DEF4;
                *(f32 *) (sub + 0x8BC) = lbl_8029DEA4;
                *(f32 *) (sub + 0x8C0) = kDE9C;
                *(f32 *) (sub + 0x8B0) = kDE9C;
                *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
                *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                *(f32 *) (sub + 0x900) = kDEAC;
                *(f32 *) (sub + 0x8F0) = kDEAC;
            }
            kDEB4 = lbl_8029DEB4;
            kDEB8 = lbl_8029DEB8;
            kDEF8 = lbl_8029DEF8;
            *(f32 *) (sub + 0x6FC) = kDEF8;
            *(f32 *) (sub + 0x70C) = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x700) = (kDEB8 * f2) + kDE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (kDEB8 * f4) + kDE90;
            *(f32 *) (sub + 0x710) = f2;
            *(f32 *) (sub + 0x72C) = kDEB4;
            *(f32 *) (sub + 0x74C) = kDEF8;
            *(f32 *) (sub + 0x75C) = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x750) = (kDEB8 * f2) + kDE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (kDEB8 * f4) + kDE90;
            *(f32 *) (sub + 0x760) = f2;
            *(f32 *) (sub + 0x77C) = kDEB4;
            *(f32 *) (sub + 0x79C) = kDEF8;
            *(f32 *) (sub + 0x7AC) = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x7A0) = (kDEB8 * f2) + kDE90;
            *(f32 *) (sub + 0x7B0) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
            *(f32 *) (sub + 0x7CC) = kDEB4;

            (void) e;
            (void) i;
        } else if (mask & PAD_BUTTON_A) {
            u8 *rec = (u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0);
            u8 slot = sub[0xD];

            if (slot != rec[0x7C]) {
                u8 field78;

                MaybePlayUISound(0x178);
                rec[0x7C] = slot;
                field78 = (rec + slot)[0x78];
                fn_80006414(field78 - 1, *(void **) (rec + (slot * 4) + 0x18));
                *(f32 *) (sub + 0x8CC) = (f32) ((slot * 0x43) + 9);
                *(f32 *) (sub + 0x8D0) = lbl_8029DED0;
                if (slot == ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->highlightedThrowSlot) {
                    *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                    *(f32 *) (sub + 0x954) = lbl_8029DED0;
                } else {
                    *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                    *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                }
            } else {
                MaybePlayUISound(0x17C);
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (sub[0xD] != 0) {
                    u8 *e0 = sub + (sub[0xD] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    sub[0xD] -= 1;
                    e0 = sub + (sub[0xD] * 0x50);
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEFC + (f32) (sub[0xD] * 0x43);
                    if (sub[0xD] == ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->highlightedThrowSlot) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = sub[0xD];
                if ((curIdx < 2U) && (player[curIdx + 0x79] != 0)) {
                    u8 *e0 = sub + (sub[0xD] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    sub[0xD] += 1;
                    e0 = sub + (sub[0xD] * 0x50);
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEFC + (f32) (sub[0xD] * 0x43);
                    if (sub[0xD] == ((PlayerRecord *) ((u8 *) g_levelData + (((u8 *) g_levelData)[0xE] * 0xA0)))->highlightedThrowSlot) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;
    }
    return -1;
}
