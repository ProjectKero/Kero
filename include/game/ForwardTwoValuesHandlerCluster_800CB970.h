#ifndef _GAME_FORWARDTWOVALUESHANDLERCLUSTER_800CB970
#define _GAME_FORWARDTWOVALUESHANDLERCLUSTER_800CB970

#include <dolphin/types.h>

/* Real signature is 2-arg, not 0 ("ZeroArg" in the name is a stale
 * misnomer from before a real caller was found) - confirmed via
 * game/ActorEventHandlerCluster_8002AE94.c, which already calls these
 * with 2 real argSlot values (stack[-2]/stack[-1]). Each one silently
 * forwards both straight through to its own real 2-arg
 * LevelExitSoundCategoryThunks.h target via register residency -
 * receiving them as real named parameters and passing them through
 * compiles identically (a value already in the right register costs
 * nothing to "forward"), so this is the honest canonical shape, not
 * just the 0-arg tail-call shape ground-truth disasm ALSO shows for
 * these specific functions' own bodies in isolation. */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x5D(s32 a, u8 b);
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x5B(s32 a, u8 b);
void ForwardTwoArgsToMaybeSafeCallFn801090E0Category0x1(s32 a, u16 b);
void ForwardTwoArgsToMaybeSafeCallFn801090E0Category0x80(s32 a, u16 b);
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x83(s32 a, u8 b);
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0xA(s32 a, u8 b);
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x7(s32 a, u8 b);

/* Nop_800CBA50: real canonical signature is 2-arg (void*, f32) - the
 * function is a total no-op regardless, but its widest real caller
 * (game/ActorEventHandlerCluster_8002AE94.c) sets up both args as
 * real, deliberately-loaded values. */
void Nop_800CBA50(void *a, f32 b);

#endif
