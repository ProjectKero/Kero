#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameSettings.h"
#include "game/GameSystem.h"
#include "game/LanguageMenu.h"

extern u16 g_languageSelectCodes;
extern u8 lbl_8029CBCA; /* immediately follows g_languageSelectCodes in .sdata2 (0x8029CBC8+2) - read into a local here but never used again, confirmed via disasm (a real, if not fully understood, dead local - not a guess). Declaring it as a plain scalar local lets MWCC dead-store-eliminate it (unlike retail, which keeps the store) - tried modeling it as one struct-copy with `codes` instead, which changed codegen a different way without fully matching either; not resolved. */
extern f32 g_menuCursorScaleMax;   /* shared "highlighted" animation target, also used by UpdateMainMenuState */
extern f32 g_menuCursorScaleMin;   /* shared "dimmed" animation target */
extern f32 g_languageMenuAnimSpeed;   /* shared highlight-animation speed */

/**
 * @note Address: 0x800243EC
 * @note Size: 0x1D8
 * @note Match: 63.67% (fuzzy)
 *
 * Real interactive language-select menu - see this function's own
 * extern declaration comment in game/GameBoot.c for the full context
 * (found via user recollection of a real menu right after the boot
 * splash). A 2-way D-pad toggle between the 2 packed byte codes in
 * `g_languageSelectCodes`, with wraparound navigation, a confirm button,
 * and a smooth highlight-scale animation between the 2 choices. See
 * LanguageMenuState (game/LanguageMenu.h) for the persistent per-call
 * struct layout. Returns 0 while still running, 1 once confirmed.
 *
 * Re-derived from fresh disasm during a later pass through this project
 * (a `void*`/M2C_FIELD placeholder version of this file had regressed to
 * ~59% at some point without a git history to pin down when/why) - this
 * version recovers 2 real structural facts the placeholder had lost: a
 * local `u16 codes = g_languageSelectCodes;` copy (used instead of
 * indexing the global directly) and a genuinely-dead
 * `u8 unused = lbl_8029CBCA;` local read from the very next .sdata2 byte,
 * both read unconditionally at the top regardless of menu state. Getting
 * MWCC to keep the dead read+store (retail does, plain scalar locals get
 * eliminated) needed `volatile`; the remaining gap is mostly a stack-slot
 * ordering swap between `codes`/`unused` plus the usual -O4 register-
 * preference tail (kero_mwcc_typedef_register_alloc memory class) - not
 * fully closed.
 *
 * IMPORTANT, confirmed via real retail string content: this SHIPPED
 * BUILD's menu really is a strict 2-way toggle (the wraparound math above
 * uses hardcoded immediates 1/2, not a loaded "language count" - checked
 * directly in disasm since this looked suspicious at first). But the
 * game's own asset data has a full 5-language preview-sentence table
 * (`g_languagePreviewStrings`, .data:0x8016A340, real strings: "Text
 * Displayed in English." / "Texto mostrado en espa\xf1ol." / "Texte
 * affich\xe9 en fran\xe7ais." / "Text wird in Deutsch angezeigt" / "Testo
 * visualizzato in italiano.") - a classic EFIGS set. Since this menu's
 * `cursor` (0 or 1) is used DIRECTLY as the index into that 5-slot table
 * by whichever screen shows the live preview (see game/DrawText.c's own
 * caller in the boot sequence), this build's interactive selector can only
 * ever preview slots 0/1 (English/Spanish) - French/German/Italian are
 * real, present, unused-by-this-selector data, most likely shared across
 * multiple regional PAL master-disc SKUs that each only expose their own
 * 2 relevant languages via `g_languageSelectCodes`. Not chased further:
 * whether a DIFFERENT, not-yet-found code path selects a non-English/
 * Spanish pair for other regions. */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds) {
    u16 codes = g_languageSelectCodes;
    volatile u8 unused = lbl_8029CBCA;
    s8 cursor = menuState->cursor;

    if (menuState->state == 0) {
        u8 initialCursor = ((u8 *) &codes)[g_gameSettings.language];
        menuState->cursor = (s8) initialCursor;
        cursor = (s8) initialCursor;
        menuState->highlightScale = g_menuCursorScaleMax;
        menuState->unk_02 = 0;
        menuState->scale0 = g_menuCursorScaleMin;
        menuState->scale1 = g_menuCursorScaleMin;
        menuState->state += 1;
    }

    switch (menuState->state) {
    case 1: {
        f32 step = g_languageMenuAnimSpeed * elapsedSeconds;
        u32 trg;

        if (cursor == 0) {
            menuState->scale0 += step;
        } else {
            menuState->scale0 -= step;
        }
        if (menuState->scale0 > g_menuCursorScaleMax) {
            menuState->scale0 = g_menuCursorScaleMax;
        }
        if (menuState->scale0 < g_menuCursorScaleMin) {
            menuState->scale0 = g_menuCursorScaleMin;
        }

        if (cursor == 1) {
            menuState->scale1 += step;
        } else {
            menuState->scale1 -= step;
        }
        if (menuState->scale1 > g_menuCursorScaleMax) {
            menuState->scale1 = g_menuCursorScaleMax;
        }
        if (menuState->scale1 < g_menuCursorScaleMin) {
            menuState->scale1 = g_menuCursorScaleMin;
        }

        trg = pad->trg;
        if (trg & PAD_BUTTON_A) {
            menuState->cursor = cursor;
            menuState->state += 1;
        } else {
            /* Either the D-pad or the stick moves the cursor - see
             * PadSynthDirBits (game/GameSystem.h). */
            if (trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
                cursor -= 1;
            }
            if (trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
                cursor += 1;
            }
            cursor &= 1;
            menuState->cursor = cursor;
        }
        return 0;
    }
    case 2:
        return 1;
    default:
        return 0;
    }
}
