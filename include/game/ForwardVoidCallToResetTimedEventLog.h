#ifndef GAME_FORWARDVOIDCALLTORESETTIMEDEVENTLOG
#define GAME_FORWARDVOIDCALLTORESETTIMEDEVENTLOG

#include <dolphin/types.h>
#include "game/KeroVM.h"

void ForwardVoidCallToResetTimedEventLog(KeroFiber *record, void *stack);

#endif
