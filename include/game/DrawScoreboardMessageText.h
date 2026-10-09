#ifndef GAME_DRAWSCOREBOARDMESSAGETEXT_H
#define GAME_DRAWSCOREBOARDMESSAGETEXT_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/HelpPopupCallback.h"

s32 DrawScoreboardMessageText(PadTriggerPopupRecord *record, s32 texture);

s32 HandleHelpPopupInput(PadTriggerPopupRecord *record, s32 buttons);

#endif
