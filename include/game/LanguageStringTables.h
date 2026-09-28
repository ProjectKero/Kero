#ifndef _GAME_LANGUAGESTRINGTABLES
#define _GAME_LANGUAGESTRINGTABLES

#include <dolphin/types.h>

/* The 3 real per-language string-table families SetLanguageStringTables
 * (0x800CE0F0) selects, each declared as a real array of a shared entry
 * struct - confirmed via every real consumer's own fixed-stride indexed
 * access (see each typedef's own comment for the evidence), not assumed. */

/* Stride 8 bytes (2 pointers) - confirmed via game/ShopStateUpdate.c's own
 * `g_activeStockedItemTable + itemTabByte*8` and game/DrawVsArenaItemShop.c's/game/DrawAttractModeThrowMarkerBoard.c's
 * own `+ itemId*8` accesses. 20 real entries: the 18 real STOCKED items
 * (#1 Frog-Fuel .. #18 Big 10 Bang) followed by 2 frog-character bios
 * (Sebastian/Slugger) - see game/sweep_data/sweep_data_8024B138.c's own
 * top comment for the full identity list. */
typedef struct {
    const char *name;
    const char *desc;
} StockedItemEntry;

/* Stride 8 bytes (2 pointers) - confirmed via game/DrawAttractModeThrowMarkerBoard.c's own
 * `g_activeFrogRosterTable + frogId*8` access, frogId bounds-checked 0-14. 15 real
 * entries: the "select a frog" roster - see [[kero_frog_roster]] memory /
 * game/sweep_data/sweep_data_8024B138.c's own top comment for the full
 * name+bio list. */
typedef struct {
    const char *name;
    const char *bio;
} FrogRosterEntry;

/* Stride 0xC bytes (3 pointers) - confirmed via the real Bottle Cap
 * gallery draw code (UpdateBottleCapGallery/DrawBottleCapGalleryPanel)
 * indexing this table with a 0xC-byte stride and a 50-iteration loop. 50
 * real entries: name, locked-state tagline, unlocked description - see
 * game/sweep_data/sweep_data_8024B138.c's own top comment for the full
 * #1-50 identity list. */
typedef struct {
    const char *name;
    const char *tagline;
    const char *desc;
} BottleCapEntry;

/* The 4th family SetLanguageStringTables selects, 24 pointers/96
 * bytes per language - UNLIKE the 3 families above, this is NOT a
 * repeating per-entry record: every real consumer's own fixed byte
 * offset (confirmed via game/DrawHolePreviewModeSelector.c,
 * game/DrawBottleCapGalleryPanel.c, game/UpdateHolePreviewState.c,
 * game/ScorecardStateUpdate.c, game/DrawAttractModeThrowMarkerBoard.c) and each slot's own
 * real string content (read directly from the retail DOL, 2026-09-11 -
 * dtk's own generic `void*` guess undersold it, every one of the 24 is a
 * genuine string) show 24 mostly-unrelated UI strings sharing one
 * language-selected table for compactness - Options-menu descriptions,
 * VS-mode ruleset blurbs, inventory messages - alongside 2 small real
 * runs (a 5-entry item action-kind prompt selected by `kind` 0-4, and a
 * 2-entry frog action prompt selected by a direction/equality test) and
 * a 3-entry game-mode description block selected by `state->mode`.
 * Field names below are drawn directly from each slot's own real text. */
typedef struct {
    const char *shopPrompt;                /* [0] "Select/Add-Remove/Return" */
    const char *optionsStereoMonoDesc;     /* [1] "Switch between Stereo and Mono" */
    const char *optionsBgmVolumeDesc;      /* [2] "Adjust BGM Volume" */
    const char *optionsSfxVolumeDesc;      /* [3] "Adjust Sound Effects Volume" */
    const char *optionsRumbleDesc;         /* [4] "Rumble On/Off" */
    const char *changeReturnPrompt;        /* [5] "Change/Return" */
    const char *vsRuleTotalScoreDesc;      /* [6] 4-hole total-score ruleset blurb */
    const char *vsRuleMostHolesDesc;       /* [7] most-holes-won ruleset blurb (2 players) */
    const char *selectOkReturnPrompt;      /* [8] "Select/OK/Return" */
    const char *selectAddRemoveDonePrompt; /* [9] "Select/Add-Remove/Done!" */
    const char *needMoreCoinsMsg;          /* [10] "Need more C's" */
    const char *inventoryFullMsg;          /* [11] "You have 99 of these items and can't hold anymore." */
    const char *itemGalleryHeaderPrompt;   /* [12] "Select/OK/Return" - own real slot, same text as [8], confirmed via DrawBottleCapGalleryPanel.c's own +0x30 access */
    const char *itemActionPrompt[5];       /* [13-17] kind 0-4: "Feed frogs"/"Use items"/"Remove from list"/"Swap items"/"No item", see game/DrawAttractModeThrowMarkerBoard.c's own `kind` dispatch */
    const char *frogActionPrompt[2];       /* [18-19] "In use"/"Swap frogs", see game/DrawAttractModeThrowMarkerBoard.c's own `dir` dispatch */
    const char *modeDescription[3];        /* [20-22] Champion/VS-Arena/Sudden-Death blurbs, indexed by `state->mode` - see game/DrawHolePreviewModeSelector.c */
    const char *holePreviewPrompt;         /* [23] "Select/OK/Return" - own real slot, same text as [8]/[12] */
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
extern FrogRosterEntry g_frogRosterTableJapanese[15], g_frogRosterTableEnglish[15], g_frogRosterTableSpanish[15],
    g_frogRosterTableFrench[15], g_frogRosterTableGerman[15], g_frogRosterTableItalian[15];
extern VsSetupStringTable g_vsSetupStringTableJapanese, g_vsSetupStringTableEnglish, g_vsSetupStringTableSpanish,
    g_vsSetupStringTableFrench, g_vsSetupStringTableGerman, g_vsSetupStringTableItalian;

/* Per-language planet text, [language][world]: each string is the planet's
 * name, "\r\r", then its description. */
extern char **lbl_8016977C[6];

/* Per-language save-screen and memory card messages, [language][message]
 * (a save screen's 1-based messageKind picks message messageKind - 1). */
extern char **lbl_80169B4C[6];

#endif
