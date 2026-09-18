#ifndef GAME_FORWARDVOIDCALLTORESETTIMEDEVENTLOG
#define GAME_FORWARDVOIDCALLTORESETTIMEDEVENTLOG

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void ForwardVoidCallToResetTimedEventLog(ActorEventRecord *record, void *stack);

#endif
