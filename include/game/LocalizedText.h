#ifndef GAME_LOCALIZEDTEXT_H
#define GAME_LOCALIZEDTEXT_H

#include <dolphin/types.h>
#include "game/GameSettings.h" // IWYU pragma: keep

/* Two-string tables (game/LocalizedText.c). */
extern char *g_windPromptJp[];

extern char *g_windPromptEn[];

extern char *g_windPromptEs[];

extern char *g_windPromptFr[];

extern char *g_windPromptDe[];

extern char *g_windPromptIt[];

extern char *g_playerNumberStrings[];

extern char *g_buyChoiceJp[];

extern char *g_yesNoEn[];

extern char *g_yesNoEs[];

extern char *g_yesNoFr[];

extern char *g_yesNoDe[];

extern char *g_yesNoIt[];

extern char *g_wantChoiceJp[];

/* Aim reaction values, one row per record kind (the record's byte at +3).
 * The reaction code k (0, 2, 4 or 6) selects the pair [k], [k + 1] passed
 * to SetModelMarker. */
extern s16 g_characterAimReactions[20][8];

/* The characters' names, per language: each entry is that language's
 * 20-entry `char *` table. */
extern char **g_characterNameTable[6];
#define CHARACTERNAME(n) (g_characterNameTable[GetLanguage()][n])

/* The three lines of the controller-removed message, per language. */
extern char *g_padDisconnectedLines[6][3];

/* The scoreboard caption in each language. */
extern char *g_helpPopupTitleTexts[6];
#define HELPPOPUPTITLETEXT (g_helpPopupTitleTexts[GetLanguage()])

/* The scoreboard's "Information" caption in each language. */
extern char *g_helpPopupInfoTexts[6];
#define HELPPOPUPINFOTEXT (g_helpPopupInfoTexts[GetLanguage()])

/* The sound options' two help lines per row (stereo/mono, BGM, SE,
 * rumble), per language; NULL where there is no second line. */
extern char *g_optionsHelpTextEn[4][2];

extern char *g_optionsHelpTextEs[4][2];

extern char *g_optionsHelpTextFr[4][2];

extern char *g_optionsHelpTextDe[4][2];

extern char *g_optionsHelpTextIt[4][2];

/* The language selector's preview sentence in each of the five EFIGS
 * languages; the selector only reaches slots 0 and 1. */
extern char *g_languagePreviewStrings[5];

/* Per-language TextLinePair pointers (index = GetLanguage()) for the results screen prompt popup; the second table
 * swaps the first language-independent line. */
extern char **g_resultsPopupLinesA[6];
#define RESULTSPOPUPLINEA(n) (g_resultsPopupLinesA[GetLanguage()][n])

extern char **g_resultsPopupLinesB[6];
#define RESULTSPOPUPLINEB(n) (g_resultsPopupLinesB[GetLanguage()][n])

/* Per-language planet text, [language][world]: each string is the planet's
 * name, "\r\r", then its description. */
extern char **g_selectionDescriptions[6];
#define SELECTIONDESCRIPTION(n) (g_selectionDescriptions[GetLanguage()][n])

/* Per-language save-screen and memory card messages, [language][message - 1]
 * (message is a SaveMessage, which starts at 1). */
extern char **g_saveMessageTexts[6];
#define SAVEMESSAGETEXT(message) (g_saveMessageTexts[GetLanguage()][(message) - 1])

/* The save screen's per-language file comments, indexed by GetLanguage()'s return value. */
extern char *g_saveFileComments[6];
#define SAVEFILECOMMENT (g_saveFileComments[GetLanguage()])

/* Every ordered pair of distinct values 0-2, for (mode0, mode1); picked by a
 * random 0-5 roll in character select and by SortLevelTransitionPlayers. */
extern u8 g_holeModePairs[6][2];

/* Per hub-world course, which others it conflicts with (WorldHub's FUV object lists). */
extern u8 g_fuvConflicts[34][4];

/* Per character (characterId): the rival's LevelTransitionPlayerRecord.frogKind in
 * a Champion mode course (SetupChampionCourseHole). */
extern u8 g_rivalPresetIds[20];

/* Per language (JP, EN, ES, FR, DE, IT): the "Play Time" and "Money" labels */
extern char *g_saveSlotLabels[6][2];

/* Per language: the "NEW" label of an empty slot */
extern char *g_saveSlotEmptyLabels[6];

/* Popup menu text: per-language tables of line arrays, and flat line arrays. */
extern char **g_helpPopupTexts0[6];

extern char **g_helpPopupTexts1[6];

extern char **g_helpPopupTexts2[6];

extern char **g_helpPopupTexts3[6];

extern char **g_helpPopupTexts4[6];

extern char **g_helpPopupTexts5[6];
#define HELPPOPUPTEXT5(n) (g_helpPopupTexts5[GetLanguage()][n])

extern char **g_helpPopupTexts6[6];

extern char *g_helpPopupLines0[6];

extern char *g_helpPopupLines1[6];

extern char *g_goodsCategoryNames[4];

extern char *g_goodsToyNames[10];

extern char *g_goodsObjectNames[10];

extern char *g_goodsFashionNames[6];

extern char *g_goodsMakeoverNames[8];

/* The throw speed multiplier for each value of a player's +0x67 byte. */
extern f32 g_launchSpeedScales[8];

/* Landing sound ids by surface class and planet; -1 is silent. */
extern s16 g_landingSurfaceSfxIds[3][5];

/* Frog-in sound ids, indexed by planet. */
extern s16 g_wallSplatSfxIds[5];

/* Each character part's animation channel, indexed by part id; 0xFF has none. */
extern u8 g_characterPartAnims[24];

#endif
