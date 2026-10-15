#ifndef GAME_LOCALIZEDTEXT_H
#define GAME_LOCALIZEDTEXT_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/HelpPopupCallback.h"
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/FrontEndState.h"
#include "game/FrontEndPhase.h"
#include "game/SaveSlotSelectState.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

/* Two-string tables in .sdata (game/LocalizedText.c). Declared without a
 * size: retail code addresses them with lis/addi, not as small data. */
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
 * to SetRenderSlotMarker. */
extern s16 g_characterAimReactions[20][8];

/* The characters' names, per language: each entry is that language's
 * 20-entry `char *` table (game/sweep_data/sweep_data_80167448_3.c). */
extern void *g_characterNameTable[6];

/* The three lines of the controller-removed message, per language. */
extern char *g_levelMessageFormats[6][3];

/* The scoreboard caption in each language. */
extern char *g_scoreboardTitleTexts[6];

/* The scoreboard's "Information" caption in each language. */
extern char *g_scoreboardInfoTexts[6];

/* The sound options' two help lines per row (stereo/mono, BGM, SE,
 * rumble), per language; NULL where there is no second line. */
extern char *g_optionsHelpTextEn[4][2];

extern char *g_optionsHelpTextEs[4][2];

extern char *g_optionsHelpTextFr[4][2];

extern char *g_optionsHelpTextDe[4][2];

extern char *g_optionsHelpTextIt[4][2];

extern char *g_languagePreviewStrings[5];

/* Per-language TextLinePair pointers (index = GetLanguage()) for the results screen prompt popup; the second table
 * swaps the first language-independent line. */
extern void *g_resultsPopupLinesA[6];

extern void *g_resultsPopupLinesB[6];

/* Per-language planet text, [language][world]: each string is the planet's
 * name, "\r\r", then its description. */
extern char **g_selectionDescriptions[6];

/* Per-language save-screen and memory card messages, [language][message]
 * (a save screen's 1-based messageKind picks message messageKind - 1). */
extern char **g_saveMessageTexts[6];

/* Every ordered pair of distinct values 0-2, for (mode0, mode1); picked by a
 * random 0-5 roll in character select and by SortLevelTransitionPlayers. */
extern u8 g_holeModePairs[6][2];

/* Per character (characterId): the rival's LevelTransitionPlayer.field2 in
 * a Champion mode course (SetupChampionCourseHole). */
extern u8 g_rivalPresetIds[20];

/* Per language (JP, EN, ES, FR, DE, IT): the "Play Time" and "Money" labels */
extern char *g_saveSlotLabels[6][2];

/* Per language: the "NEW" label of an empty slot */
extern char *g_saveSlotEmptyLabels[6];

/* Hint text: per-language tables of line arrays, and flat line arrays. */
extern char **g_helpPopupTexts0[6];

extern char **g_helpPopupTexts1[6];

extern char **g_helpPopupTexts2[6];

extern char **g_helpPopupTexts3[6];

extern char **g_helpPopupTexts4[6];

extern char **g_helpPopupTexts5[6];

extern char **g_helpPopupTexts6[6];

extern char *g_helpPopupLines0[6];

extern char *g_helpPopupLines1[6];

extern char *g_scoreboardStyleTexts[4];

extern char *g_hintItems00[10];

extern char *g_hintItems10[10];

extern char *g_hintItems20[6];

extern char *g_hintItems26[8];

/* The throw speed multiplier for each value of a player's +0x67 byte. */
extern f32 g_throwSpeedScales[8];

/* Landing sound ids by surface class and planet; -1 is silent. */
extern s16 g_landingSurfaceSfxIds[3][5];

/* Frog-in sound ids, indexed by planet. */
extern s16 g_frogInSfxIds[5];

/* Each character part's animation channel, indexed by part id; 0xFF has none. */
extern u8 g_characterPartAnims[24];

#endif
