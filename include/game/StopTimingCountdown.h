#ifndef _GAME_RESETCONFIGSTATEBYTE2
#define _GAME_RESETCONFIGSTATEBYTE2

#include <dolphin/types.h>

/* Real body (src/game/GetTimingPressError.c) never reads its argument, but the
 * real caller (game/ActorEventHandlerCluster_8002AC68.c's
 * OpStopTimingCountdown, part of the batch-mined byte-for-byte
 * OpAssignResultsPlaceScaleRecords-shaped cluster that always forwards its
 * argSlot regardless of the target) is TRUE 100% with a real r3 argument
 * set up before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte (game/SetConfigStateWord.h) just next door. */
void StopTimingCountdown(s32 value);

#endif
