#ifndef _GAME_LANGUAGEPREVIEWSTRINGS
#define _GAME_LANGUAGEPREVIEWSTRINGS

#include <dolphin/types.h>

extern char *g_languagePreviewStrings[5];

/* Per-language TextLinePair pointers (index = GetLanguage()) for the results screen prompt popup; the second table
 * swaps the first language-independent line. */
extern void *g_resultsPopupLinesA[6];
extern void *g_resultsPopupLinesB[6];

#endif
