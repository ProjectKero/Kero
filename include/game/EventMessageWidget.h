#ifndef GAME_EVENTMESSAGEWIDGET_H
#define GAME_EVENTMESSAGEWIDGET_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void CloseEventMessageWidget(KeroVM *owner, s32 slot);
WidgetRecord *OpenEventMessageWidget(KeroVM *owner, s32 slot);

#endif
