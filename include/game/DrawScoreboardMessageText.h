#ifndef _GAME_DRAWSCOREBOARDMESSAGETEXT
#define _GAME_DRAWSCOREBOARDMESSAGETEXT

#include <dolphin/types.h>

/* The scoreboard caption in each language. */
extern char *lbl_8016A328[6];
#include "game/PadTriggerPopup.h"

s32 DrawScoreboardMessageText(PadTriggerPopupRecord *record, s32 texture);

#endif
