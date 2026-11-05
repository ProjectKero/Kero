#ifndef _GAME_LANGUAGESTRINGTABLES
#define _GAME_LANGUAGESTRINGTABLES

#include <dolphin/types.h>
#include "game/FrogKind.h"

/* The 3 per-language string-table families SetLanguageStringTables
 * selects, each an array of a shared entry struct. */
/* Indexed by item id (UpdateShopState, DrawVsArenaItemShop,
 * DrawLevelPicwickMenu). 20 entries: the 18 stocked items
 * (#1 Frog-Fuel .. #18 Big 10 Bang) followed by 2 frog-character bios
 * (Sebastian/Slugger). */
typedef struct {
    char *name;
    char *desc;
} StockedItemEntry;

/* Indexed by frog id 0-14 (DrawLevelPicwickMenu). 15 entries:
 * the "select a frog" roster, each a name and a bio. */
typedef struct {
    char *name;
    char *bio;
} FrogRosterEntry;

/* The Bottle Cap gallery's 50 entries (UpdateBottleCapGallery,
 * DrawBottleCapGalleryPanel): name, locked-state tagline, unlocked
 * description. */
typedef struct {
    char *name;
    char *tagline;
    char *desc;
} BottleCapEntry;

/* The 4th family SetLanguageStringTables selects, 24 strings per
 * language. Unlike the 3 families above it is not a repeating record but
 * 24 mostly unrelated UI strings (Options-menu descriptions, VS-mode
 * ruleset blurbs, inventory messages), read at fixed slots by
 * DrawHolePreviewModeSelector, DrawBottleCapGalleryPanel,
 * UpdateHolePreviewState, UpdateScorecardState and
 * DrawLevelPicwickMenu. It also holds 2 small runs (a 5-entry
 * item action-kind prompt selected by `kind` 0-4, and a 2-entry frog
 * action prompt selected by a direction/equality test) and a 3-entry
 * game-mode description block selected by `state->mode`. Field names
 * follow each slot's text. */
typedef struct {
    const char *shopPrompt;                /* [0] "Select/Add-Remove/Return" */
    const char *optionsStereoMonoDesc;     /* [1] "Switch between Stereo and Mono" */
    const char *optionsBgmVolumeDesc;      /* [2] "Adjust BGM Volume" */
    const char *optionsSfxVolumeDesc;      /* [3] "Adjust Sound Effects Volume" */
    const char *optionsRumbleDesc;         /* [4] "Rumble On/Off" */
    const char *changeReturnPrompt;        /* [5] "Change/Return" */
    const char *vsRuleStrokePlayDesc;      /* [6] 4-hole total-score ruleset blurb */
    const char *vsRuleMatchPlayDesc;       /* [7] most-holes-won ruleset blurb (2 players) */
    const char *selectOkReturnPrompt;      /* [8] "Select/OK/Return" */
    const char *selectAddRemoveDonePrompt; /* [9] "Select/Add-Remove/Done!" */
    const char *needMoreCoinsMsg;          /* [10] "Need more C's" */
    const char *inventoryFullMsg;          /* [11] "You have 99 of these items and can't hold anymore." */
    const char *itemGalleryHeaderPrompt;   /* [12] "Select/OK/Return" - its own slot, same text as [8] (DrawBottleCapGalleryPanel) */
    const char *actionPrompt[7];           /* [13-19] the in-level Picwick menu's prompts: item kinds 0-4
                                            * ("Feed frogs"/"Use items"/"Remove from list"/"Swap items"/
                                            * "No item"), then the frog prompts "In use"/"Swap frogs" */
    const char *modeDescription[3];        /* [20-22] Champion/VS-Arena/Sudden-Death blurbs, indexed by `state->mode` - see DrawHolePreviewModeSelector */
    const char *holePreviewPrompt;         /* [23] "Select/OK/Return" - its own slot, same text as [8]/[12] */
} VsSetupStringTable;

/* The currently selected language's table of each family, set by
 * SetLanguageStringTables. */
extern BottleCapEntry *g_activeBottleCapTable;

extern StockedItemEntry *g_activeStockedItemTable;

extern FrogRosterEntry *g_activeFrogRosterTable;

extern VsSetupStringTable *g_activeVsSetupStringTable;

/* Per-language instances, in language-slot order JP, EN, ES, FR, DE, IT. */
extern BottleCapEntry g_bottleCapTableJapanese[50], g_bottleCapTableEnglish[50], g_bottleCapTableSpanish[50],
    g_bottleCapTableFrench[50], g_bottleCapTableGerman[50], g_bottleCapTableItalian[50];

extern StockedItemEntry g_stockedItemTableJapanese[20], g_stockedItemTableEnglish[20], g_stockedItemTableSpanish[20],
    g_stockedItemTableFrench[20], g_stockedItemTableGerman[20], g_stockedItemTableItalian[20];

extern FrogRosterEntry g_frogRosterTableJapanese[FROG_KIND_COUNT], g_frogRosterTableEnglish[FROG_KIND_COUNT], g_frogRosterTableSpanish[FROG_KIND_COUNT],
    g_frogRosterTableFrench[FROG_KIND_COUNT], g_frogRosterTableGerman[FROG_KIND_COUNT], g_frogRosterTableItalian[FROG_KIND_COUNT];

extern VsSetupStringTable g_vsSetupStringTableJapanese, g_vsSetupStringTableEnglish, g_vsSetupStringTableSpanish,
    g_vsSetupStringTableFrench, g_vsSetupStringTableGerman, g_vsSetupStringTableItalian;

#endif
