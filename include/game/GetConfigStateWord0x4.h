#ifndef _GAME_GETCONFIGSTATEWORD0X4
#define _GAME_GETCONFIGSTATEWORD0X4

#include <dolphin/types.h>

/* Real body (src/game/GetConfigStateWord0x4.c) never reads its argument,
 * but both real callers (game/ActorEventHandlerCluster_8002AD5C.c, part of
 * the batch-mined MaybeForwardValueToDestField0x10_N cluster's own
 * documented "1-arg getter" shape) are disasm-confirmed to set up a real
 * r3 argument before the `bl` - same "dead-but-real parameter" pattern as
 * MaybeResetConfigStateByte (game/SetConfigStateWord.h) and
 * Nop_80087868 elsewhere in this project. */
s32 MaybeGetConfigStateWord0x4(s32 arg);

#endif
