#ifndef GAME_OPAPPENDTIMEDEVENTLOGENTRY
#define GAME_OPAPPENDTIMEDEVENTLOGENTRY

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpAppendTimedEventLogEntry(KeroFiber *dest, void *stackRaw);

#endif
