#ifndef GAME_HELPPOPUPCALLBACK_H
#define GAME_HELPPOPUPCALLBACK_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"

s32 HelpPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg);
s32 HandleHelpPopupInput(PadTriggerPopupRecord *record, s32 buttons);

#endif
