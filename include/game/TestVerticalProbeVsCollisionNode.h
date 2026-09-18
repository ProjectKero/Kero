#ifndef _GAME_TESTVERTICALPROBEVSCOLLISIONNODE
#define _GAME_TESTVERTICALPROBEVSCOLLISIONNODE

#include <dolphin/types.h>

/* Real 5-arg signature confirmed via game/TestVerticalProbeVsCollisionNode.c's
 * own definition and ground-truth disasm at every real call site (only
 * r3-r6/f1 are ever set up before the `bl`, never f2/f3) - see
 * game/UpdateCorridorFallbackSearchMovementState.c/
 * game/UpdateHitReactionMovementState.c's own 2026-09-18 fix, which
 * dropped 2 extra trailing float args their calls previously (and
 * incorrectly) passed. */
s32 TestVerticalProbeVsCollisionNode(void *node, void *self, f32 *pos, f32 *out, f32 threshold);

#endif
