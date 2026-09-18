#ifndef GAME_FORWARDVOIDCALLTORECORDPLAYERTURN
#define GAME_FORWARDVOIDCALLTORECORDPLAYERTURN

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void ForwardVoidCallToRecordPlayerTurn(ActorEventRecord *record, void *stack);

#endif
