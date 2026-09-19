#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/GameSystem.h"
#include "game/LanguageMenu.h"
#include "game/HubItem.h"
#include "game/HubTransition.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/InitResourceSlotTable.h"
#include "game/ResetResourceRecordManager.h"
#include "game/ResetPadTriggerRecordManager.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"

extern f32 g_menuCursorScaleMin;
extern u16 g_optionsLanguageCodes;
/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's
 * own identical-call-site comment for the full byte dump/analysis: {0,0,0,0}. */
/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's
 * own comment: {0, 0, 0, 1.0f, 5.0f, 5.0f, 5.0f, 0.0f} (first 3 as the s32
 * args read here, rest as f32 - likely read internally by SetScreenFadeOverlayThresholds
 * through the `d` pointer both call sites pass this same array as). */
extern f32 kHalf2;
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x8002420C
 * @note Size: 0x1E0
 * @note Match: 96.38% (fuzzy)
 *
 * Phase 8: the Options-menu-reachable "change language" screen - confirmed
 * via disasm to embed ANOTHER instance of the exact same
 * UpdateLanguageSelectMenu widget the one-time boot prompt uses (see
 * game/LanguageSelectMenu.c), proving that widget is genuinely a shared,
 * reusable component, not boot-only. On confirm, maps the widget's 0/1
 * cursor through `g_optionsLanguageCodes` (a SEPARATE 2-byte table from
 * `g_languageSelectCodes`, the boot-prompt's own) into the real active-
 * language byte `g_gameSettings.language` - falling back to 1 if the mapped value
 * isn't 1 or 2 (a real sanity check, not a guess: both branches confirmed
 * via disasm) - applies it via the already-confirmed
 * SetLanguageStringTables, starts a brief "applying" screen-fade overlay
 * transition (phase 2), then waits for it to finish before returning to
 * phase 7 (the shared idle/entry phase). The `initialized` field doubles as
 * the phase-8-local sub-state (0=first entry, 1=selecting, 2=applying);
 * dispatch on it is a 2-way `if (initialized==1) {...} if (initialized==2)
 * {...}`, not a `switch` - retail's own compiled form uses a single
 * `cmplwi`+`bne` to fall through into the hot case-1 body rather than a
 * 3-way branch chain.
 *
 * Remaining gap: the `mapped == GAME_LANGUAGE_ENGLISH || mapped ==
 * GAME_LANGUAGE_SPANISH` check and the phase tests compile with signed
 * `cmpwi` in retail vs unsigned `cmplwi` here (`s8 mapped` made it worse),
 * with matching differences in branch layout. */
s32 MaybeUpdateLanguageSettingScreen(HubItem *item, PadSlot *pad, f32 elapsedSeconds) {
    u16 codes = g_optionsLanguageCodes;

    if (item->initialized == 0) {
        item->promptScale = g_menuCursorScaleMin;
        item->xHeld = 0;
        item->initialized = 1;
        ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    }

    if (item->initialized == 1) {
        if (UpdateLanguageSelectMenu(pad, &item->languageMenu, elapsedSeconds) != 0) {
            u8 mapped = ((u8 *) &codes)[item->languageMenu.cursor];
            if (mapped == GAME_LANGUAGE_ENGLISH || mapped == GAME_LANGUAGE_SPANISH) {
                g_gameSettings.language = mapped;
            } else {
                g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
            }
            SetLanguageStringTables(g_gameSettings.language);
            InitResourceSlotTable();
            ResetResourceRecordManager(4);
            ResetPadTriggerRecordManager(8);
            {
                /* Real stack-local copies (same technique as game/LevelState.c's
                 * own colorStart/colorEnd and game/HubTransitionAwaitSaveSlotSelectLoad.c's
                 * own identical call site), NOT the raw globals passed by
                 * pointer. */
                Color4f colorEnd;
                Color4f colorStart;

                colorStart = lbl_801436A0;
                colorEnd = lbl_801436B0.color;

                SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart, &colorEnd, kHalf2, lbl_8029CC04);
            }
            SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
            item->initialized += 1;
        }
        return -1;
    }
    if (item->initialized == 2) {
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            return HUB_PHASE_ENTRY;
        }
        return -1;
    }
    return -1;
}
