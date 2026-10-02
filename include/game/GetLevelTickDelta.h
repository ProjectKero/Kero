#ifndef _GAME_FN_8006E288
#define _GAME_FN_8006E288

#include <dolphin/types.h>

/* Real body (src/game/GetLevelTickDelta.c) never reads any argument - it's a
 * pure getter of global state (lbl_80263DA8). Declared with a real s32
 * parameter anyway, not void(void): its sole real caller (game/
 * ActorEventHandlerCluster_8002AC68.c's OpForwardValueToDestField0x10_9,
 * part of the batch-mined ForwardValueToDestField0x10_N cluster that
 * always forwards its argSlot) is TRUE 100% with a real r3 argument set
 * up before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte/ResetConfigStateByte2 in the same file. */
s32 GetLevelTickDelta(s32 arg);

#endif
