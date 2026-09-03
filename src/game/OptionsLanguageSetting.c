#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameSettings.h"
#include "game/LanguageMenu.h"

extern void fn_800B9B84(void);
extern void fn_800BB788(s32 a);
extern void fn_800BCA38(s32 a);
extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d); /* real signature confirmed via disasm to be 4 params (r3-r6 only) - m2c's own decompile of this file's caller over-inferred a spurious 5th param */
extern void fn_80140098(void *widget, s32 a);
extern void fn_801400A0(void *widget, s32 kind, s32 *thresholdsA, s32 *thresholdsB, s32 a, s32 b, s32 c, void *d, f32 e, f32 f); /* real 8th arg (`d`) is a pointer at this call site, but MaybeInitLoadingScreenState's own call to the same function passes a plain s32 value there instead - a real signature inconsistency not resolved */

extern f32 g_menuCursorScaleMin;
extern u16 g_optionsLanguageCodes;
extern u8 lbl_80262520[0xC];
/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitMovieState.c's
 * own identical-call-site comment for the full byte dump/analysis: {0,0,0,0}. */
extern u32 lbl_801436A0[4];
/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitMovieState.c's
 * own comment: {0, 0, 0, 1.0f, 5.0f, 5.0f, 5.0f, 0.0f} (first 3 as the s32
 * args read here, rest as f32 - likely read internally by fn_801400A0
 * through the `d` pointer both call sites pass this same array as). */
extern u32 lbl_801436B0[8];
extern f32 lbl_8029CBE4;
extern f32 lbl_8029CC04;

/* Phase 8: the Options-menu-reachable "change language" screen - confirmed
 * via disasm to embed ANOTHER instance of the exact same
 * UpdateLanguageSelectMenu widget the one-time boot prompt uses (see
 * game/LanguageSelectMenu.c), proving that widget is genuinely a shared,
 * reusable component, not boot-only. On confirm, maps the widget's 0/1
 * cursor through `g_optionsLanguageCodes` (a SEPARATE 2-byte table from
 * `g_languageSelectCodes`, the boot-prompt's own) into the real active-
 * language byte `g_gameSettings.language` - falling back to 1 if the mapped value
 * isn't 1 or 2 (a real sanity check, not a guess: both branches confirmed
 * via disasm) - applies it via the already-confirmed
 * MaybeSetLanguageStringTables, starts a brief "applying" progress-widget
 * transition (phase 2), then waits for it to finish before returning to
 * phase 7 (the shared idle/entry phase). */
s32 MaybeUpdateLanguageSettingScreen(void *item, s32 pad, f32 elapsedSeconds) {
    u16 codes = g_optionsLanguageCodes;

    if (M2C_FIELD(item, u8 *, 2) == 0) {
        M2C_FIELD(item, f32 *, 4) = g_menuCursorScaleMin;
        M2C_FIELD(item, s8 *, 0x24) = 0;
        M2C_FIELD(item, u8 *, 2) = 1;
        fn_8012ED64(1, 0xF, 0x14, 0xF);
    }

    switch (M2C_FIELD(item, u8 *, 2)) {
    case 1:
        if (UpdateLanguageSelectMenu((PadSlot *) pad, (LanguageMenuState *) ((u8 *) item + 0x4D8), elapsedSeconds) != 0) {
            u8 mapped = ((u8 *) &codes)[M2C_FIELD(item, s8 *, 0x4D9)];
            if (mapped == 1 || mapped == 2) {
                g_gameSettings.language = mapped;
            } else {
                g_gameSettings.language = 1;
            }
            MaybeSetLanguageStringTables(g_gameSettings.language);
            fn_800B9B84();
            fn_800BB788(4);
            fn_800BCA38(8);
            fn_801400A0(lbl_80262520, 2, (s32 *) lbl_801436A0, (s32 *) lbl_801436B0,
                        lbl_801436B0[2], lbl_801436B0[1], lbl_801436B0[0], lbl_801436B0,
                        lbl_8029CBE4, lbl_8029CC04); /* arg7 = &lbl_801436B0 itself (a pointer) per this exact call site's real disasm */
            fn_80140098(lbl_80262520, 1);
            M2C_FIELD(item, u8 *, 2) += 1;
        }
        return -1;
    case 2:
        fn_8012ED64(1, 0xF, 0xA, 5);
        if (*(f32 *) (lbl_80262520 + 4) >= *(f32 *) (lbl_80262520 + 8)) {
            return 7;
        }
        return -1;
    default:
        return -1;
    }
}
