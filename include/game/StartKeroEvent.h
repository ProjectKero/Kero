#ifndef GAME_STARTKEROEVENT_H
#define GAME_STARTKEROEVENT_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

/* Starts the script of event `eventIndex` on a free record of `owner`, with
 * `arg0` and `arg1` as its arguments, and returns the record (NULL if the
 * index is not a script or no record is free). The record's waitFlags bit 0x80
 * is set once the script has ended. */
KeroFiber *StartKeroEvent(KeroVM *owner, s32 eventIndex, void *arg0, s32 arg1);

#endif
