#ifndef _GAME_FN_8006E288
#define _GAME_FN_8006E288

#include <dolphin/types.h>

/* Real body (src/game/fn_8006E288.c) never reads any argument - it's a
 * pure getter of global state (lbl_80263DA8). Declared with a real s32
 * parameter anyway, not void(void): its sole real caller (game/
 * ActorEventHandlerCluster_8002AC68.c's MaybeForwardValueToDestField0x10_9,
 * part of the batch-mined MaybeForwardValueToDestField0x10_N cluster that
 * always forwards its argSlot) is TRUE 100% with a real r3 argument set
 * up before the `bl` - same "dead-but-real parameter" pattern as
 * MaybeResetConfigStateByte/MaybeResetConfigStateByte2 in the same file. */
s32 fn_8006E288(s32 arg);

#endif
