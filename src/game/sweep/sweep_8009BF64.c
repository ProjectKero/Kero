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
 * KNOWN RESIDUAL (raw_bytes_match confirms real, not a false-positive),
 * same family of MWCC register/codegen quirks as sweep_8009BC80.c's own
 * documented gap, isolated to the same ~8-byte window around the
 * fn_800BC6D0 one-time-init call:
 *   1. retail keeps the g_gameSettings+5 byte field in r28 and the
 *      call's pointer result in r29; this compile picks the opposite
 *      register for each, regardless of which C type (u8 or s32) the
 *      byte field local is declared as.
 *   2. with the byte-field local declared `u8`, `field * 8` compiles to
 *      `clrlslwi` here instead of retail's plain `slwi` (matches
 *      sweep_8009BC80.c's finding); declaring it `s32` instead fixes
 *      that specific instruction (confirmed via a minimal standalone
 *      repro) but then reintroduces a *different* extra instruction
 *      (`clrlwi r4, r4, 16` truncating the u16 mask result computed a
 *      few lines earlier, for reasons not identified - sweep_8009BC80.c
 *      does NOT need this truncation with the exact same surrounding
 *      statements, so the difference is sensitive to the function's
 *      OUTER shape, e.g. the presence of sweep_8009BC80.c's enclosing
 *      4-case switch, not just this inner block). Kept the `s32`
 *      variant below since it's the one that fixes the shift idiom;
 *      net byte count is the same either way (584 vs retail's 576).
 * A permuter run is the natural next step for closing this, not
 * attempted this pass. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 MaybeGetLanguage(void);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 fn_800BC10C(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK fn_800BC53C(void *, s32, s32, s32);
M2C_UNK fn_800BC59C(void *, void *, s32, s32);
M2C_UNK fn_800BC618(void *);
void *fn_800BC6D0(void *, u16, void *);
s32 fn_800E66A8(s32, s32 *, s32 *);
extern void fn_8009A02C(void);
extern u8 g_gameSettings;
extern void *lbl_80169B4C[6];
extern s32 lbl_80169FF8[12];
extern f32 lbl_8029EAF0;

s32 fn_8009BF64(void *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    u16 temp_r4;
    void *temp_r3;
    s32 temp_r28;
    void *gameSettings;
    void *temp_r3_3;
    void *temp_r5;

    var_r31 = -1;
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[MaybeGetLanguage()], s32 *, 0x20));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = fn_800BC6D0(gameSettings, temp_r4, temp_r5)) != NULL) {
            temp_r28_2 = temp_r28 * 8;
            fn_800BC53C(NULL, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2), 0, 0);
            fn_800BC53C(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2 + 4), 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            fn_800BC59C(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = temp_r3;
        M2C_FIELD(arg0, u8 *, 2) = 1;
    }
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
    if ((var_r3 != 0) && (M2C_FIELD(arg0, u8 *, 0x68) != var_r3)) {
        var_r31 = 0;
    }
    if ((var_r31 == -1) && (fn_800BC10C(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 2;
        } else {
            var_r31 = 0;
        }
    }
    if (var_r31 != -1) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        fn_800BC618(M2C_FIELD(arg0, void **, 0x14));
        M2C_FIELD(arg0, void **, 0x14) = NULL;
    }
    return var_r31;
}
