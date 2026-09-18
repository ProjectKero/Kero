#ifndef GAME_THUNK_8002D9B4
#define GAME_THUNK_8002D9B4

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void ForwardVoidCallToResetTimedEventLog(ActorEventRecord *record, void *stack);

#endif
