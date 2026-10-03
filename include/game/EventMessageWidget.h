#ifndef GAME_EVENTMESSAGEWIDGET_H
#define GAME_EVENTMESSAGEWIDGET_H

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void CloseEventMessageWidget(ActorEventRecordManager *owner, s32 slot);
WidgetRecord *OpenEventMessageWidget(ActorEventRecordManager *owner, s32 slot);

#endif
