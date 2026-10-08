#ifndef GAME_FORWARDVOIDCALLTORECORDPLAYERTURN
#define GAME_FORWARDVOIDCALLTORECORDPLAYERTURN

#include <dolphin/types.h>
#include "game/KeroVM.h"

void ForwardVoidCallToRecordPlayerTurn(KeroFiber *record, void *stack);

#endif
