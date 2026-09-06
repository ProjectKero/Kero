#ifndef _GAME_FN_800BC53C
#define _GAME_FN_800BC53C

#include <dolphin/types.h>

/* Real body (build/GKREB2/asm/auto_01_800BC168_text.s @ 0x800BC53C)
 * stores `index` as a halfword, `value` as a plain 32-bit word, and
 * `flags` as a byte into a fixed-stride array on `node` - the raw
 * 32-bit store can't distinguish pointer vs integer for `value` at the
 * codegen level, so this uses the plain s32 slot type both real callers
 * agree fits their own content (game/SetupHubTransitionHintWidget.c's own `s32 *table`
 * content words; game/ActorEventHandlerCluster_80029A40.c's resolved
 * offset value, cast through s32 the same way ResolveRelOffsetEntry's
 * own callers do elsewhere). */
void fn_800BC53C(void *node, s32 index, s32 value, s32 flags);

#endif
