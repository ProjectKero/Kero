/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented here rather
 * than chased further this pass. This is table entry index 11 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment - one of the two
 * "near-identical language menu setup handlers" that comment calls out
 * (its sibling is table entry 10, sweep_8009C1A4.c - not yet attempted).
 * Structurally this is the SAME Memory Card Manager widget-setup body as
 * table entry 5 (sweep_8009BC80.c's case 0) merged with its case-1 poll,
 * minus the outer 4-state machine - a single-shot init-then-poll instead
 * of a persistent sub-state. lbl_80169B4C[language] field read here is
 * +0x20 (vs +4 for entry 5/sweep_8009BC80.c and +0x2C for entry 8/
 * sweep_8009B638.c, not yet decompiled) - three different fields of
 * the same per-language struct used by three different table entries.
 *
 * 2026-09 follow-up: applying sweep_8009BC80.c's own fix (retype BOTH
 * the byte field local and the u16 mask-update local as plain `s32`,
 * not just one or the other) turns out to resolve the "which extra
 * instruction reappears" puzzle noted below - with both retyped
 * together, neither the `clrlslwi` nor the `clrlwi r4,r4,16` shows up,
 * and the function's byte length now matches retail exactly (576/576).
 * 2026-09 second follow-up: found and fixed the SAME real argument-order
 * bug documented in sibling sweep_8009BC80.c's own comment - the first
 * `AppendWidgetEntry(temp_r3, ...)` call had its 2nd/3rd arguments swapped
 * (real call is `AppendWidgetEntry(temp_r3, 0, lbl_80169FF8[...], 0)`, not
 * `AppendWidgetEntry(temp_r3, lbl_80169FF8[...], 0, 0)`) - confirmed via the
 * ABI-fixed r4/r5 assignment at the call site in ground-truth disasm.
 * Fixed, closing 2 of the previous 15 instruction mismatches.
 *
 * 2026-09-06: closed the register-role-swap residual above (was 13/144
 * instructions, base score 95) down to 2/144 via decomp-permuter: routing
 * the AllocPadTriggerPopupRecord(...) call through a same-signature `static inline`
 * wrapper (fn_800BC6D0_wrapper, forwards its 3 args unchanged) nudges
 * MWCC's register allocator into retail's own r28/r29 role assignment for
 * the surrounding code - found at iteration 651 of a ~16,600-iteration
 * run, score 95 -> 10, verified via a real rebuild (99.48% -> 99.93%
 * fuzzy) not the permuter's own score alone.
 *
 * 2026-09-10: CONFIRMED PLATEAU, not a short-run false negative. The
 * remaining gap is actually a single 1-raw-byte commutative-add
 * operand-order tie (rawdiff shows one real difference, at +0xc0), same
 * shape as sibling sweep_8009B638.c/sweep_8009BC80.c: retail's `add r5,
 * r0, r28` (base-then-index) vs our `add r5, r28, r0` (index-then-base),
 * inside the SECOND `AppendWidgetEntry(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32
 * *, temp_r28_2 + 4), 8)` call's address computation. decomp-permuter
 * genetic/population mode ran 20,387 iterations this pass (-j 18,
 * --best-only --stop-on-zero, 480s stall timeout, isolated
 * single-function base.c cross-checked against the real ninja compile
 * flags) without ever beating or tying the base score. The same 3 manual
 * restructurings tried on sweep_8009B638.c's identical residual (shared
 * entry pointer, reversed pointer-arithmetic operand order, named
 * base-pointer local) either regressed the function or compiled
 * byte-identical to the current form - not reapplied here individually
 * since the mechanism is confirmed identical across all 3 sibling
 * functions. Looks like a genuine MWCC internal canonicalization for
 * "pointer + already-live-register" addition right after a call-induced
 * register clobber, not reachable through source-level restructuring
 * without breaking the rest of the match. Not chased further this
 * pass. */
#include <dolphin/types.h>
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/fn_8009A02C.h"
#include "game/InitPadTriggerPopupRecord.h"
#include "game/GameSettings.h"

s32 GetLanguage(void);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK AppendWidgetEntry(void *, s32, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
extern void *lbl_80169B4C[6];
extern s32 lbl_80169FF8[12];
extern f32 lbl_8029EAF0;

static inline void *fn_800BC6D0_wrapper(void *arg0, s32 arg1, void *arg2) {
    return AllocPadTriggerPopupRecord(arg0, arg1, arg2);
}

s32 fn_8009BF64(void *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    void *temp_r3;
    s32 temp_r28;
    void *gameSettings;
    void *temp_r3_3;
    void *temp_r5;

    var_r31 = -1;
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x20));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = fn_800BC6D0_wrapper(gameSettings, temp_r4, temp_r5)) != NULL) {
            temp_r28_2 = temp_r28 * 8;
            AppendWidgetEntry(temp_r3, 0, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2), 0);
            AppendWidgetEntry(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2 + 4), 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = temp_r3;
        M2C_FIELD(arg0, u8 *, 2) = 1;
    }
    temp_r3_2 = CARDProbeEx(0, &sp8, &spC);
    switch (temp_r3_2) {
    case -1:
        var_r3 = 0;
        break;
    case -128:
    case -3:
        var_r3 = 3;
        break;
    case -2:
        var_r3 = 2;
        break;
    case 0:
        var_r3 = 1;
        M2C_FIELD(arg0, s32 *, 0x7C) = sp8;
        M2C_FIELD(arg0, s32 *, 0x84) = spC;
        break;
    default:
        var_r3 = 0;
        break;
    }
    if ((var_r3 != 0) && (M2C_FIELD(arg0, u8 *, 0x68) != var_r3)) {
        var_r31 = 0;
    }
    if ((var_r31 == -1) && (AccessBitfieldFlagRecord(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 2;
        } else {
            var_r31 = 0;
        }
    }
    if (var_r31 != -1) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        ReleasePadTriggerPopupRecord(M2C_FIELD(arg0, void **, 0x14));
        M2C_FIELD(arg0, void **, 0x14) = NULL;
    }
    return var_r31;
}
