#ifndef _GAME_SWEEP_80060BAC
#define _GAME_SWEEP_80060BAC

#include <dolphin/types.h>

/* arg1 is s32-wide here, not u8: the real body (game/sweep/
 * sweep_80060BAC.c) only ever STORES this into an 8-bit field
 * (`M2C_FIELD(temp_r6, u8 *, 0x28) = arg1`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it lets the real caller (game/
 * ActorEventHandlerCluster_8002DC24.c's OpForwardTwoValues21, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void fn_80060BAC(void *arg0, s32 arg1);

#endif
