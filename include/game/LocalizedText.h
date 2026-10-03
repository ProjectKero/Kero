#ifndef GAME_LOCALIZEDTEXT_H
#define GAME_LOCALIZEDTEXT_H

#include <dolphin/types.h>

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

#endif
