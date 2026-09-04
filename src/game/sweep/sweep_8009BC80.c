/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented here rather
 * than chased further this pass. This is table entry index 5 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment, and it's the biggest/most
 * involved entry decompiled so far: a 4-state (case 0-3) sub-machine
 * (own state byte at +2, distinct from the outer table's own dispatch)
 * that sets up a Memory Card Manager "erase save data?" widget page -
 * confirms sweep_8009AA3C.c's circumstantial link between this table
 * and that widget. case 0 builds the widget's config via
 * fn_800BC6D0(&g_gameSettings, ...), indexes a 6-entry per-language
 * pointer table (lbl_80169B4C, 0x18 bytes = 6 x 4-byte pointers) via
 * MaybeGetLanguage(), and a 6-entry x 8-byte-stride table
 * (lbl_80169FF8, 0x30 bytes) via g_gameSettings+5 (a save-slot/mode
 * byte) * 8; case 1 polls fn_800E66A8 (an async-status-style 3-value
 * out-param call reused elsewhere in this table's siblings) and
 * fn_800BC10C for the widget's own completion state; case 2/3 are
 * trivial state advances.
 *
 * 2026-09 follow-up: closed most of the previously-documented gap.
 * Two real bugs, not register tie-breaks:
 *   1. The `temp_r4` u16 field-update local was forcing MWCC to emit a
 *      defensive `clrlwi r4,r4,16` before passing it to fn_800BC6D0
 *      (which retail never does - the value is already provably
 *      16-bit-clean coming out of the preceding `rlwinm`). Declaring
 *      `temp_r4` (and fn_800BC6D0's own 2nd parameter) as plain `s32`
 *      instead of `u16` removed the defensive truncation entirely and
 *      incidentally also fixed the same-shaped `temp_r28 * 8` issue
 *      (retail's plain `slwi r28,r28,3` vs our `clrlslwi`) once
 *      `temp_r28` was given the same `s32` treatment instead of `u8`.
 *   2. The FIRST `fn_800BC53C(...)` call in case 0 was decompiled with
 *      a literal `NULL` first argument - but ground-truth disasm shows
 *      retail never re-materializes r3 before that call at all; r3 is
 *      simply left holding whatever `fn_800BC6D0`'s call just returned
 *      (the same value cached in `temp_r3`). The real first argument is
 *      `temp_r3`, not `NULL` - a genuine m2c misread this session
 *      caught and fixed, not a codegen quirk.
 * Together these took the function from a 748-vs-740-byte length
 * mismatch (which shifted every downstream branch target) down to an
 * exact 740/740 byte length match.
 *
 * 2026-09 second follow-up: found and fixed a THIRD real bug, shared with
 * siblings sweep_8009BF64.c/sweep_8009B638.c/sweep_8009B8C4.c - the FIRST
 * `fn_800BC53C(temp_r3, ...)` call in case 0 had its 2nd and 3rd arguments
 * swapped. Ground-truth disasm shows retail's call sequence ends with
 * r4=0 (`li r4,0x0`) and r5=the `lbl_80169FF8[temp_r28*8]` table lookup
 * (`lwzx r5,r5,r28`) - i.e. the real call is
 * `fn_800BC53C(temp_r3, 0, lbl_80169FF8[...], 0)`, not
 * `fn_800BC53C(temp_r3, lbl_80169FF8[...], 0, 0)` as originally
 * decompiled (an m2c misread of the ABI register mapping, not a codegen
 * quirk - argument position is fixed by the calling convention regardless
 * of instruction scheduling, so a swapped final r4/r5 assignment can only
 * mean the source-level argument order itself was wrong). Fixing this
 * closed 2 of the 15 instruction mismatches (the two `li`s that carried
 * the swapped literal/lookup value).
 *
 * KNOWN RESIDUAL (13/185 instructions, raw_bytes_match-confirmed real):
 * one remaining register-role swap, identical in every sibling that
 * shares this fn_800BC6D0/fn_800BC53C setup: retail keeps `temp_r28`
 * (the byte field, live across the fn_800BC6D0 call) in r28 and
 * `temp_r3` (the call's own result) in r29; this compile picks the
 * opposite for both. Tried: every local declaration-order permutation
 * available (re-confirmed again this pass on sibling sweep_8009BF64.c -
 * no effect), folding the call into the `if` condition, and a fresh
 * ~8600-iteration decomp-permuter run (tools/permuter_work) - base score
 * never improved, genuine register-allocator plateau, not chased further
 * this pass. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8009A02C.h"

s32 MaybeGetConfigField0x30(void);
s32 MaybeGetLanguage(void);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800AEF3C(s32);
M2C_UNK fn_800BA768(void *);
s32 fn_800BC10C(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK fn_800BC53C(void *, s32, s32, s32);
M2C_UNK fn_800BC59C(void *, void *, s32, s32);
M2C_UNK fn_800BC618(void *);
void *fn_800BC6D0(void *, s32, void *);
s32 fn_800E66A8(s32, s32 *, s32 *);
extern u8 g_gameSettings;
extern void *lbl_80169B4C[6];
extern s32 lbl_80169FF8[12];
extern f32 lbl_8029EAF0;

s32 fn_8009BC80(void *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    u8 temp_r0;
    void *temp_r3;
    s32 temp_r28;
    void *gameSettings;
    void *temp_r3_3;
    void *temp_r5;

    var_r31 = -1;
    temp_r0 = M2C_FIELD(arg0, u8 *, 2);
    switch ((s32) temp_r0) {
    case 0:
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[MaybeGetLanguage()], s32 *, 4));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = fn_800BC6D0(gameSettings, temp_r4, temp_r5)) != NULL) {
            temp_r28_2 = temp_r28 * 8;
            fn_800BC53C(temp_r3, 0, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2), 0);
            fn_800BC53C(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2 + 4), 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            fn_800BC59C(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = temp_r3;
        M2C_FIELD(arg0, u8 *, 2) = 1;
        break;
    case 1:
        temp_r3_2 = fn_800E66A8(0, &sp8, &spC);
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
        if ((var_r3 >= 2) || (var_r3 < 0)) {
            var_r31 = 0;
        }
        if ((var_r31 == -1) && (fn_800BC10C(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
            if (sp10 == 0) {
                M2C_FIELD(arg0, u8 *, 2) = M2C_FIELD(arg0, u8 *, 2) + 1;
            } else {
                var_r31 = 7;
                M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x20000;
            }
        }
        if ((var_r31 != -1) || (M2C_FIELD(arg0, u8 *, 2) != 1)) {
            temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
            M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
            fn_800BC618(M2C_FIELD(arg0, void **, 0x14));
            M2C_FIELD(arg0, void **, 0x14) = NULL;
        }
        break;
    case 2:
        fn_800AEF3C(0);
        M2C_FIELD(arg0, s16 *, 0x72) = 8;
        M2C_FIELD(arg0, u8 *, 2) = M2C_FIELD(arg0, u8 *, 2) + 1;
        break;
    case 3:
        temp_r3_4 = MaybeGetConfigField0x30();
        switch (temp_r3_4) {
        case -1:
            break;
        case 0:
        case -3:
            var_r31 = 0;
            M2C_FIELD(arg0, s16 *, 0x72) = 0;
            break;
        default:
            var_r31 = 0xA;
            M2C_FIELD(arg0, s16 *, 0x72) = 0xE;
            break;
        }
        break;
    }
    return var_r31;
}
