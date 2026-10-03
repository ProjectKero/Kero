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
/* Save screen text crawl (DrawSaveScreenTextCrawl). */
extern TextLinePair g_saveCrawlLines[6];

#endif
