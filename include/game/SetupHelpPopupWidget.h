#ifndef _GAME_SETUPHELPPOPUPWIDGET
#define _GAME_SETUPHELPPOPUPWIDGET

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot);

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

#endif
