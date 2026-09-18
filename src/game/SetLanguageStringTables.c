#include <dolphin/types.h>
#include "game/LanguageMenu.h"

/* The 4 per-language table-family selector globals this function writes.
 * Each is a raw pointer to one of 6 real per-language struct instances
 * (already landed data, see below), already extern'd elsewhere in the
 * project as the "currently active language" pointer for that family. */
extern void *g_activeBottleCapTable; /* Bottle-Cap family, see game/MaybeDrawBottleCapGalleryPanel.c/game/MaybeUpdateBottleCapGallery.c's own extern comments */
extern void *g_activeStockedItemTable; /* STOCKED-item name+desc family, see game/ShopStateUpdate.c/game/DrawVsArenaItemShop.c's own extern comments */
extern void *g_activeFrogRosterTable; /* 15-frog name/bio family, see game/MaybeDrawPicwickFrogsTab.c/game/DrawAttractModeThrowMarkerBoard.c's own extern comments */
extern void *g_activeVsSetupStringTable; /* VS-setup UI string family, see game/DrawHolePreviewModeSelector.c/game/ScorecardStateUpdate.c's own extern comments */

/* The 6 real per-language instances of each family (Japanese, then
 * English/Spanish/French/German/Italian), already landed data - see
 * game/sweep_data/sweep_data_8024B138.c (Bottle-Cap/STOCKED-item/frog
 * families) and game/sweep_data/sweep_data_801696EC.c (VS-setup UI
 * family) for their own real struct definitions. Declared here as raw
 * byte arrays purely to take their base address, matching this project's
 * established convention for referencing an opaque already-typed global
 * from an unrelated translation unit. */
extern u8 g_bottleCapTableJapanese[], g_bottleCapTableEnglish[], g_bottleCapTableSpanish[], g_bottleCapTableFrench[], g_bottleCapTableGerman[], g_bottleCapTableItalian[]; /* Bottle-Cap family: JP, English, Spanish, French, German, Italian */
extern u8 g_stockedItemTableJapanese[], g_stockedItemTableEnglish[], g_stockedItemTableSpanish[], g_stockedItemTableFrench[], g_stockedItemTableGerman[], g_stockedItemTableItalian[]; /* STOCKED-item family: JP, English, Spanish, French, German, Italian */
extern u8 g_frogRosterTableJapanese[], g_frogRosterTableEnglish[], g_frogRosterTableSpanish[], g_frogRosterTableFrench[], g_frogRosterTableGerman[], g_frogRosterTableItalian[]; /* frog family: JP, English, Spanish, French, German, Italian */
extern u8 g_vsSetupStringTableJapanese[], g_vsSetupStringTableEnglish[], g_vsSetupStringTableSpanish[], g_vsSetupStringTableFrench[], g_vsSetupStringTableGerman[], g_vsSetupStringTableItalian[]; /* VS-setup UI family: JP, English, Spanish, French, German, Italian */

/**
 * @note Address: 0x800CE0F0
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * Points all 4 per-language table-family selector globals (g_activeBottleCapTable/
 * g_activeStockedItemTable/g_activeFrogRosterTable/g_activeVsSetupStringTable) at the `language`-th real
 * instance of each family. `language` values: 0=Japanese, 1=English,
 * 2=Spanish, 3=French, 4=German, 5=Italian (confirmed via direct
 * string-content reads at each target address); any other value is a
 * no-op (leaves all 4 selectors unchanged). Leaf function, no callees.
 *
 * Real callers pass either `g_gameSettings.language` (game/SetGameLanguage.c,
 * game/OptionsLanguageSetting.c) or the literal `1` (English) as a hard
 * fallback (game/GetLanguage.c, game/HubTransition.c) - see those files'
 * own comments.
 *
 * TRUE 100% (raw_bytes_match-confirmed IDENTICAL, 0/91 instructions
 * differ) - a plain `switch` reproduces retail's real compare-cascade
 * dispatch exactly, including its case-block layout order (0, 1, 2, 3, 4,
 * 5) and the specific forward/fallthrough branch shape for cases 3 and
 * 5 vs the rest; no rewrite needed.
 */
void SetLanguageStringTables(s32 language) {
    switch (language) {
    case 0:
        g_activeBottleCapTable = g_bottleCapTableJapanese;
        g_activeStockedItemTable = g_stockedItemTableJapanese;
        g_activeFrogRosterTable = g_frogRosterTableJapanese;
        g_activeVsSetupStringTable = g_vsSetupStringTableJapanese;
        break;
    case 1:
        g_activeBottleCapTable = g_bottleCapTableEnglish;
        g_activeStockedItemTable = g_stockedItemTableEnglish;
        g_activeFrogRosterTable = g_frogRosterTableEnglish;
        g_activeVsSetupStringTable = g_vsSetupStringTableEnglish;
        break;
    case 2:
        g_activeBottleCapTable = g_bottleCapTableSpanish;
        g_activeStockedItemTable = g_stockedItemTableSpanish;
        g_activeFrogRosterTable = g_frogRosterTableSpanish;
        g_activeVsSetupStringTable = g_vsSetupStringTableSpanish;
        break;
    case 3:
        g_activeBottleCapTable = g_bottleCapTableFrench;
        g_activeStockedItemTable = g_stockedItemTableFrench;
        g_activeFrogRosterTable = g_frogRosterTableFrench;
        g_activeVsSetupStringTable = g_vsSetupStringTableFrench;
        break;
    case 4:
        g_activeBottleCapTable = g_bottleCapTableGerman;
        g_activeStockedItemTable = g_stockedItemTableGerman;
        g_activeFrogRosterTable = g_frogRosterTableGerman;
        g_activeVsSetupStringTable = g_vsSetupStringTableGerman;
        break;
    case 5:
        g_activeBottleCapTable = g_bottleCapTableItalian;
        g_activeStockedItemTable = g_stockedItemTableItalian;
        g_activeFrogRosterTable = g_frogRosterTableItalian;
        g_activeVsSetupStringTable = g_vsSetupStringTableItalian;
        break;
    }
}
