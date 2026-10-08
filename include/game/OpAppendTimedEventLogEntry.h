#ifndef GAME_OPAPPENDTIMEDEVENTLOGENTRY
#define GAME_OPAPPENDTIMEDEVENTLOGENTRY

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

void OpAppendTimedEventLogEntry(ActorEventRecord *dest, void *stackRaw);

#endif
