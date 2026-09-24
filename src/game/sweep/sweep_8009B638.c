/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented below rather
 * than chased further this pass. This is table entry index 8 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment - CONFIRMED by
 * include/game/MainMenuState.h's own writeup to be the Memory Card
 * Manager widget's real phase-12 init, the one that loads and displays
 * the literal "Erase Ribbit King save data?" prompt string (via the same
 * per-language lbl_80169B4C table this table's other entries use, here
 * at its own +0x2C sub-offset). Structurally the simplest of the widget
 * setup entries (no state sub-machine, no search loop) - straight-line
 * AllocPadTriggerPopupRecord config-build + per-language/per-slot table lookups
 * (same lbl_80169FF8 6x8-byte table as fn_8009BC80/fn_8009B8C4's own
 * case 0), then a CARDProbeEx (2026-09-10: real name, was fn_800E66A8)
 * /AccessBitfieldFlagRecord completion poll identical in
 * shape to those same sibling entries' own case 1 - this poll's "confirm
 * erase" branch clears the selected slot's own "KD" magic bit in
 * g_saveDataBuffer (the same 4-slot save-data buffer sweep_8009C960.c/
 * sweep_8009C48C.c validate and populate), i.e. this is the literal
 * "erase" action once the player confirms the prompt.
 *
 * 2026-09 follow-up: the earlier "re-read fresh, don't cache" claim
 * below turned out to be a red herring caused by a SEPARATE bug: the
 * original code computed `&g_gameSettings` twice independently (once
 * implicit in `g_gameSettings.language`, once again at the
 * `AllocPadTriggerPopupRecord(&g_gameSettings, ...)` call site), so MWCC materialized
 * the same sda21 address into two different registers where retail
 * computes it once into r3 and reuses that same register for both the
 * byte-field read AND the call argument. Introducing a single
 * `gameSettings = &g_gameSettings;` local (matching the pattern already
 * used by every sibling entry in this table) fixed that duplication -
 * and once it was fixed, caching the widget-flags word in a named
 * `s32 temp_r4` local (typed `s32`, not `u16`, per this table's other
 * established fix) turned out to be exactly right after all: retail
 * really does reuse the same register across the intervening field
 * writes without re-reading, the opposite of what this comment
 * previously concluded from before the gameSettings bug was found.
 * Combined with typing `temp_r29` as `s32` instead of `u8` (removes a
 * `clrlslwi`), the function went from 640 vs retail's 628 bytes (52/160
 * mismatches) down to an EXACT 628/628 byte-length match with only
 * 22/157 instructions differing.
 *
 * 2026-09 second follow-up: found and fixed the SAME real argument-order
 * bug documented in sibling sweep_8009BC80.c's own comment - the first
 * `AppendWidgetEntry(temp_r3, ...)` call had its 2nd/3rd arguments swapped
 * (real call is `AppendWidgetEntry(temp_r3, 0, lbl_80169FF8[...], 0)`, not
 * `AppendWidgetEntry(temp_r3, lbl_80169FF8[...], 0, 0)`), confirmed the same
 * way via the ABI-fixed r4/r5 assignment in ground-truth disasm. Fixed,
 * closing 2 of the previous 22 instruction mismatches.
 *
 * 2026-09-06: closed the register-role-swap residual above (was 20/157
 * instructions) down to 1 raw byte, via the new opt-in decomp-permuter
 * population/generation search mode (tools/patches/permuter/0002-*.patch):
 * the case-0 `AllocPadTriggerPopupRecord(...)` result (was standalone `void *temp_r3`)
 * and the `arg0+0x10` re-fetch just before it (was standalone `void
 * *temp_r5`) needed to be modeled as ONE real 2-element array (`void
 * *new_var[2]`, entries [1]/[0] respectively) instead of two independent
 * scalar locals - same technique as sweep_8009BC80.c's own fix; MWCC's
 * stack-slot allocator only overlaps their disjoint live ranges into the
 * same 8-byte region when declared as a single array. Verified via a real
 * rebuild + rawdiff, not the permuter's own score alone.
 *
 * 2026-09-10: CONFIRMED PLATEAU on the remaining 1-byte residual, not a
 * short-run false negative. The diff is a single commutative-add
 * operand-order tie: retail's `add r5, r0, r29` (base-then-index) at
 * +0xc4 vs our `add r5, r29, r0` (index-then-base), inside the SECOND
 * `AppendWidgetEntry(new_var[1], 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r29_2
 * + 4), 8)` call's address computation (r0 = lbl_80169FF8's rematerialized
 * sda base right after the preceding call clobbers r4; r29 = temp_r29_2,
 * already live from earlier). decomp-permuter genetic/population mode ran
 * 37,661 iterations (-j 18, --best-only --stop-on-zero, 480s stall
 * timeout, isolated single-function base.c cross-checked against the real
 * ninja compile flags) without ever beating or tying the base score. Also
 * tried 3 manual restructurings of the same field access (a shared `void
 * *entryPtr` covering both calls' fields, a textually-reversed pointer-
 * arithmetic expression, and a named `tableBase` local matching this
 * file's own `gameSettings` pattern) - the first two both silently
 * collapsed the two-step address computation into retail's cheaper
 * single-`lwzx` shape used by the FIRST call, regressing to a real
 * 8-byte-shorter/116-instruction mismatch; the third compiled byte-
 * identical to the current form (MWCC still rematerializes the sda base
 * inline, ignoring the named local). Looks like a genuine MWCC internal
 * canonicalization for "pointer + already-live-register" addition right
 * after a call-induced register clobber, not reachable through source-
 * level restructuring without breaking the rest of the match. Same
 * residual shape confirmed on sibling sweep_8009BC80.c/sweep_8009BF64.c.
 * Not chased further this pass. */
#include <dolphin/types.h>
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/GameSettings.h"
#include "game/fn_8009A02C.h"
#include "game/InitPadTriggerPopupRecord.h"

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
extern u8 g_saveDataBuffer[0x418];
extern f32 lbl_8029EAF0;

s32 fn_8009B638(void *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r3;
    u8 temp_r4_2;
    void *new_var[2];
    void *temp_r3_3;
    s32 temp_r29;
    void *gameSettings;
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x2C));
        new_var[0] = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(new_var[0], u16 *, 0x20) & ~4;
        M2C_FIELD(new_var[0], u16 *, 0x20) = (u16) temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~0xE;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x30;
        gameSettings = &g_gameSettings;
        temp_r29 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((new_var[1] = AllocPadTriggerPopupRecord(gameSettings, temp_r4, new_var[0])) != NULL) {
            temp_r29_2 = temp_r29 * 8;
            AppendWidgetEntry(new_var[1], 0, M2C_FIELD(lbl_80169FF8, s32 *, temp_r29_2), 0);
            AppendWidgetEntry(new_var[1], 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r29_2 + 4), 8);
            fn_800BC158(new_var[1], 0x1B3, 0x154, 1);
            fn_800BC148(new_var[1], 0x1B3, 0x154, 1);
            M2C_FIELD(new_var[1], u16 *, 0x28) = M2C_FIELD(new_var[1], u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(new_var[1], &fn_8009A02C, 0x10, 0);
            M2C_FIELD(new_var[1], f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = new_var[1];
        M2C_FIELD(arg0, s8 *, 0x6F) = 1;
        M2C_FIELD(arg0, u8 *, 2) = 1U;
    }
    var_r29 = -1;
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
    if ((var_r3 != 1) && (var_r3 != 0)) {
        var_r29 = 0;
    }
    if ((var_r29 == -1) && (AccessBitfieldFlagRecord(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
        if (sp10 == 0) {
            temp_r4_2 = M2C_FIELD(arg0, u8 *, 3);
            var_r29 = 0xD;
            M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) = M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & ~(1 << temp_r4_2);
            M2C_FIELD((g_saveDataBuffer + (temp_r4_2 << 8)), s16 *, 0x18) = 0;
        } else {
            var_r29 = 0;
        }
    }
    if (var_r29 != -1) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        ReleasePadTriggerPopupRecord(M2C_FIELD(arg0, void **, 0x14));
        M2C_FIELD(arg0, void **, 0x14) = NULL;
    }
    return var_r29;
}
