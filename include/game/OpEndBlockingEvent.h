#ifndef GAME_OPENDBLOCKINGEVENT
#define GAME_OPENDBLOCKINGEVENT

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpEndBlockingEvent(KeroFiber *dest, void *stack);

#endif
