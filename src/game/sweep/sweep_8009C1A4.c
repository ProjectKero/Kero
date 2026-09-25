/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real, larger residual gap remains (see below),
 * documented here rather than chased further this pass. This is table
 * entry index 10 (0-based) of the 13-entry function-pointer table at
 * .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's comment -
 * the other of the two "near-identical language menu setup handlers"
 * that comment calls out (its sibling is table entry 11,
 * sweep_8009BF64.c). Same Memory Card Manager widget-setup body as that
 * sibling, but reads lbl_80169B4C[language]+0x24 (a third field of the
 * same per-language struct - entry 5/sweep_8009BC80.c reads +4, entry
 * 11/sweep_8009BF64.c reads +0x20), swaps the two AppendWidgetEntry() 3rd/4th
 * arguments relative to its sibling, and its post-poll logic is a real
 * 2-switch cascade (not sweep_8009BF64.c's single comparison) plus an
 * extra `arg0->+4 & 0x1F0000` flag check in the completion branch not
 * present in any other entry decompiled so far.
 *
 * 2026-09 follow-up: applied the same 2 real bug fixes from sibling
 * sweep_8009BC80.c/sweep_8009BF64.c (temp_r4/temp_r28 retyped `s32`
 * instead of `u16`/`u8`; the first `AppendWidgetEntry(...)` call's literal
 * `NULL` corrected to `temp_r3`, confirmed by ground-truth disasm that
 * r3 is left holding AllocPadTriggerPopupRecord's just-returned value there too).
 * This is a genuine, ground-truth-confirmed fix and DOES clean up that
 * ~8-instruction window exactly like its siblings (no more spurious
 * `clrlwi`/extra `li` there) - but this function has an entirely
 * separate, much bigger residual dominating its overall size that
 * neither fix touches: MWCC allocates arg0 to r31 here (retail: r30)
 * and never gives `var_r31` its own dedicated register at all (retail
 * hoists `li r31,-1` right in the prologue; this compile only ever
 * materializes -1/derived values through whatever register is free at
 * each point, `r30` included at one point despite `r30` also being
 * reused for the byte-field temp elsewhere). This is very likely
 * downstream of the real structural difference from both siblings:
 * this entry has a genuine 2-switch post-poll cascade (not a single
 * comparison) plus an extra flag check, changing the whole function's
 * live-range shape. Logic/control-flow is otherwise confirmed faithful
 * to ground-truth disasm (every case, mask, and offset traced by hand).
 * Net byte count is now 576 vs retail's 616 (a 40-byte gap, up from the
 * pre-fix 32-byte gap - the two small fixes are correct and shrink the
 * function, but the dominant structural register-allocation gap is
 * untouched and unrelated). Not chased further this pass; a permuter
 * run targeting the whole prologue+dispatch shape is the natural next
 * step, distinct from the smaller single-window permuter runs that
 * plateaued on the sibling entries. */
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

s32 fn_8009C1A4(void *arg0) {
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
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x24));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = AllocPadTriggerPopupRecord(gameSettings, temp_r4, temp_r5)) != NULL) {
            temp_r28_2 = temp_r28 * 8;
            AppendWidgetEntry(temp_r3, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2), 8, 0);
            AppendWidgetEntry(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2 + 4), 0);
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
    switch (var_r3) {
    case 3:
        M2C_FIELD(arg0, s16 *, 0x72) = 1;
        /* fallthrough */
    default:
    case 2:
        var_r31 = 0;
        break;
    }
    if ((var_r31 == -1) && (AccessBitfieldFlagRecord(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 0xD;
        } else if (M2C_FIELD(arg0, s32 *, 4) & 0x1F0000) {
            var_r31 = 0xF;
        } else {
            var_r31 = 2;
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
