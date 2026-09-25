#ifndef _GAME_FN_800AFFB4
#define _GAME_FN_800AFFB4

#include <dolphin/types.h>

/* Real canonical signature is 3-arg - the callee never reads its 2nd
 * param at all (confirmed via ground-truth disasm, see
 * game/fn_800AFFB4.c's own doc comment), but several real callers
 * across this cluster (game/SwingAndYAxisMovementStates.c,
 * game/GroundProbeAndHitReactionMovementStates.c) genuinely set up a
 * real 3rd register at their own call sites - the widest available
 * evidence for its true historical signature. Was previously kept as
 * several conflicting per-callsite local declarations. */
s32 fn_800AFFB4(void *out, s32 unused, s32 x);

#endif
