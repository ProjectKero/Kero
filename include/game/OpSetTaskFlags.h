#ifndef GAME_OPSETTASKFLAGS
#define GAME_OPSETTASKFLAGS

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpSetTaskFlags(KeroFiber *dest, void *stackRaw);

#endif
