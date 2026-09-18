#ifndef GAME_THUNK_8002770C
#define GAME_THUNK_8002770C

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void ForwardVoidCallToRecordPlayerTurn(ActorEventRecord *record, void *stack);

#endif
