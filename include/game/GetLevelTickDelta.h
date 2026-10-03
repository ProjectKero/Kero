#ifndef GAME_GETLEVELTICKDELTA_H
#define GAME_GETLEVELTICKDELTA_H

#include <dolphin/types.h>

/* Level tick bookkeeping: a running tick count, and the tick at which the
 * active player was marked (LatchPlayerPressTick), measured against refTicks by
 * GetLevelTickDelta. Cleared by ClearLevelTickBlob. */
typedef struct LevelTickState {
    u8 enabled;     /* 0x00: ticks only count while set (ResetConfigStateByte2 clears it) */
    u8 remaining;   /* 0x01: counts down from 4 (SetLevelTickState); DrawLevelTickMeter draws 5 - remaining quads */
    u8 marked;      /* 0x02: markTicks is set */
    u8 pad03;
    u32 ticks;      /* 0x04 */
    u32 markTicks;  /* 0x08 */
    s32 refTicks;   /* 0x0C */
} LevelTickState;

extern LevelTickState g_levelTickState;

/* Real body (src/game/GetLevelTickDelta.c) never reads any argument - it's a
 * pure getter of global state (g_levelTickState). Declared with a real s32
 * parameter anyway, not void(void): its sole real caller (game/
 * ActorEventHandlerCluster_8002AC68.c's OpForwardValueToDestField0x10_9,
 * part of the batch-mined ForwardValueToDestField0x10_N cluster that
 * always forwards its argSlot) is TRUE 100% with a real r3 argument set
 * up before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte/ResetConfigStateByte2 in the same file. */
s32 GetLevelTickDelta(s32 arg);

#endif
