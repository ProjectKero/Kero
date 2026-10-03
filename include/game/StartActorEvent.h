#ifndef GAME_STARTACTOREVENT_H
#define GAME_STARTACTOREVENT_H

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

/* Starts the script of event `eventIndex` on a free record of `owner`, with
 * `arg0` and `arg1` as its arguments, and returns the record (NULL if the
 * index is not a script or no record is free). The record's flags1 bit 0x80
 * is set once the script has ended. */
ActorEventRecord *StartActorEvent(ActorEventRecordManager *owner, s32 eventIndex, void *arg0, s32 arg1);

#endif
