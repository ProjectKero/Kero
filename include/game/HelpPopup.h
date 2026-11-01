#ifndef GAME_HELPPOPUP_H
#define GAME_HELPPOPUP_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot);

s32 HelpPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg);

s32 DrawHelpPopup(PadTriggerPopupRecord *record, s32 textureId);

s32 HandleHelpPopupInput(PadTriggerPopupRecord *record, s32 buttons);

#endif
