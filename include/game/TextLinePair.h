#ifndef GAME_TEXTLINEPAIR_H
#define GAME_TEXTLINEPAIR_H

#include <dolphin/types.h>

/* A two-line message; tables of these are indexed by language. */
typedef struct TextLinePair {
    char *line0;
    char *line1;
} TextLinePair;

/* Champion dialog prompt (UpdateChampionDialogPhase). */
extern TextLinePair g_pauseMenuPrompts[6];
/* Attract mode dialog prompt (UpdateAttractModeDialogPhase and the
 * 0x8009B638-0x8009C1A4 state handlers). */
extern TextLinePair g_confirmPrompts[6];
/* Save screen Yes/No choice labels (DrawSaveScreenOverlay). */
extern TextLinePair g_saveYesNoLabels[6];

#endif
