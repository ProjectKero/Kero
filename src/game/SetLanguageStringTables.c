#include <dolphin/types.h>
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"
#include "game/SetLanguageStringTables.h"

VsSetupStringTable *g_activeVsSetupStringTable = &g_vsSetupStringTableJapanese;

/**
 * @note Address: 0x800CE0F0
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Points all 4 per-language table-family selector globals
 * (g_activeBottleCapTable/g_activeStockedItemTable/g_activeFrogRosterTable/g_activeVsSetupStringTable)
 * at the `language`-th real instance of each family. `language` values:
 * 0=Japanese, 1=English, 2=Spanish, 3=French, 4=German, 5=Italian (confirmed
 * via direct string-content reads at each target address); any other value is
 * a no-op (leaves all 4 selectors unchanged). Leaf function, no callees.
 *
 * Real callers pass either `g_gameSettings.language` (game/SetGameLanguage.c,
 * game/OptionsLanguageSetting.c) or the literal `1` (English) as a hard
 * fallback (game/GetLanguage.c, game/FrontEndPhases.c) - see those files' own
 * comments.
 *
 * A plain `switch` reproduces retail's real compare-cascade dispatch,
 * including its case-block layout order (0, 1, 2, 3, 4, 5) and the specific
 * forward/fallthrough branch shape for cases 3 and 5 vs the rest.
 */
void SetLanguageStringTables(s32 language) {
    switch (language) {
    case 0:
        g_activeBottleCapTable = g_bottleCapTableJapanese;
        g_activeStockedItemTable = g_stockedItemTableJapanese;
        g_activeFrogRosterTable = g_frogRosterTableJapanese;
        g_activeVsSetupStringTable = &g_vsSetupStringTableJapanese;
        break;
    case 1:
        g_activeBottleCapTable = g_bottleCapTableEnglish;
        g_activeStockedItemTable = g_stockedItemTableEnglish;
        g_activeFrogRosterTable = g_frogRosterTableEnglish;
        g_activeVsSetupStringTable = &g_vsSetupStringTableEnglish;
        break;
    case 2:
        g_activeBottleCapTable = g_bottleCapTableSpanish;
        g_activeStockedItemTable = g_stockedItemTableSpanish;
        g_activeFrogRosterTable = g_frogRosterTableSpanish;
        g_activeVsSetupStringTable = &g_vsSetupStringTableSpanish;
        break;
    case 3:
        g_activeBottleCapTable = g_bottleCapTableFrench;
        g_activeStockedItemTable = g_stockedItemTableFrench;
        g_activeFrogRosterTable = g_frogRosterTableFrench;
        g_activeVsSetupStringTable = &g_vsSetupStringTableFrench;
        break;
    case 4:
        g_activeBottleCapTable = g_bottleCapTableGerman;
        g_activeStockedItemTable = g_stockedItemTableGerman;
        g_activeFrogRosterTable = g_frogRosterTableGerman;
        g_activeVsSetupStringTable = &g_vsSetupStringTableGerman;
        break;
    case 5:
        g_activeBottleCapTable = g_bottleCapTableItalian;
        g_activeStockedItemTable = g_stockedItemTableItalian;
        g_activeFrogRosterTable = g_frogRosterTableItalian;
        g_activeVsSetupStringTable = &g_vsSetupStringTableItalian;
        break;
    }
}
