#ifndef GAME_OPREQUESTGAMESTATETRANSITION
#define GAME_OPREQUESTGAMESTATETRANSITION

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpRequestGameStateTransition(KeroFiber *record, void *stack);

#endif
