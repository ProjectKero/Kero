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
 * fn_800BC6D0 config-build + per-language/per-slot table lookups
 * (same lbl_80169FF8 6x8-byte table as fn_8009BC80/fn_8009B8C4's own
 * case 0), then an fn_800E66A8/fn_800BC10C completion poll identical in
 * shape to those same sibling entries' own case 1 - this poll's "confirm
 * erase" branch clears the selected slot's own "KD" magic bit in
 * lbl_80264280 (the same 4-slot save-data buffer sweep_8009C960.c/
 * sweep_8009C48C.c validate and populate), i.e. this is the literal
 * "erase" action once the player confirms the prompt.
 *
 * KNOWN RESIDUAL (raw_bytes_match confirms real, not a false-positive):
 * everything through the widget's own flag-clear/config-flags setup is
 * BYTE-IDENTICAL to retail. From the `&g_gameSettings` / `language` byte
 * read onward, retail keeps `&g_gameSettings` in r3 and the loaded byte
 * in r29 (single SDA21-relative `addi`+`lbz` pair); this compile picks
 * r4/r30 instead for the exact same values - the same register-number
 * tie-break class documented in sweep_8009B8C4.c and sweep_8009C48C.c
 * for this table, immune to the declaration-order-swap trick that fixed
 * two OTHER register ties earlier in this same investigation (tried
 * here too, no effect). One separate, confirmed real fix WAS found and
 * applied: the widget-flags word (`M2C_FIELD(dest,u16*,0x20)`) must be
 * re-read fresh at fn_800BC6D0's own call site rather than cached in a
 * named local across the intervening field/flag writes - caching it (as
 * a first attempt did) cost a spurious `clrlwi` retail doesn't have,
 * exactly the project's established "don't cache, re-read" pattern.
 * 137 of 160 words differ (mostly the cascading register-role swap); a
 * permuter run targeting the ~4-instruction `&g_gameSettings`/language
 * read is the natural next step, not attempted this pass. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameSettings.h"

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
extern void *lbl_80169B4C[6];
extern s32 lbl_80169FF8[12];
extern u8 lbl_80264280[0x418];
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
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r5;
    u8 temp_r29;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[MaybeGetLanguage()], s32 *, 0x2C));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        M2C_FIELD(temp_r5, u16 *, 0x20) = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~0xE;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x30;
        temp_r29 = g_gameSettings.language;
        if ((temp_r3 = fn_800BC6D0(&g_gameSettings, M2C_FIELD(temp_r5, u16 *, 0x20), temp_r5)) != NULL) {
            temp_r29_2 = temp_r29 * 8;
            fn_800BC53C(NULL, M2C_FIELD(lbl_80169FF8, s32 *, temp_r29_2), 0, 0);
            fn_800BC53C(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r29_2 + 4), 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            fn_800BC59C(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = temp_r3;
        M2C_FIELD(arg0, s8 *, 0x6F) = 1;
        M2C_FIELD(arg0, u8 *, 2) = 1U;
    }
    var_r29 = -1;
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
    if ((var_r3 != 1) && (var_r3 != 0)) {
        var_r29 = 0;
    }
    if ((var_r29 == -1) && (fn_800BC10C(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
        if (sp10 == 0) {
            temp_r4_2 = M2C_FIELD(arg0, u8 *, 3);
            var_r29 = 0xD;
            M2C_FIELD(lbl_80264280, u8 *, 0x11) = M2C_FIELD(lbl_80264280, u8 *, 0x11) & ~(1 << temp_r4_2);
            M2C_FIELD((lbl_80264280 + (temp_r4_2 << 8)), s16 *, 0x18) = 0;
        } else {
            var_r29 = 0;
        }
    }
    if (var_r29 != -1) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        fn_800BC618(M2C_FIELD(arg0, void **, 0x14));
        M2C_FIELD(arg0, void **, 0x14) = NULL;
    }
    return var_r29;
}
