#ifndef _GAME_SETUPHELPPOPUPWIDGET
#define _GAME_SETUPHELPPOPUPWIDGET

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot);

#endif
