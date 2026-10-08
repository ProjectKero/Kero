#ifndef GAME_OPWAIT
#define GAME_OPWAIT

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpWait(KeroFiber *dest, void *stackRaw);

#endif
