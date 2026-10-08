#ifndef GAME_OPBEGINBLOCKINGEVENT
#define GAME_OPBEGINBLOCKINGEVENT

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpBeginBlockingEvent(KeroFiber *dest, void *stack);

#endif
