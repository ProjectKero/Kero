#ifndef _GAME_RESETCONFIGSTATEBYTE2
#define _GAME_RESETCONFIGSTATEBYTE2

#include <dolphin/types.h>

/* Real body (src/game/fn_8006E288.c) never reads its argument, but the
 * real caller (game/ActorEventHandlerCluster_8002AC68.c's
 * MaybeForwardActorInitValue8, part of the batch-mined byte-for-byte
 * MaybeForwardActorInitValue-shaped cluster that always forwards its
 * argSlot regardless of the target) is TRUE 100% with a real r3 argument
 * set up before the `bl` - same "dead-but-real parameter" pattern as
 * MaybeResetConfigStateByte (game/SetConfigStateWord.h) just next door. */
void MaybeResetConfigStateByte2(s32 value);

#endif
