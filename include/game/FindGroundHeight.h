#ifndef GAME_FINDGROUNDHEIGHT_H
#define GAME_FINDGROUNDHEIGHT_H

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;

/* Real signature derived from the richest of its 3 real callers
 * (game/UpdateHoleCompletionMovementState.c, which genuinely reads back a written `void *`
 * through this 3rd out-param - case 3 of its own switch on the return
 * value stores it to `obj+8`). game/UpdateTrajectoryGroundNormalMovementState.c/game/UpdateTrajectoryFallbackSearchMovementState.c
 * both always pass literal 0 for this argument (their own local externs
 * previously typed it `s32 zero`) - compiles identically to a NULL
 * void**, not a real disagreement, just a less precise type at those 2
 * call sites. */
s32 FindGroundHeight(struct Actor *actor, struct RenderSlotExtraData *obj, void **hitOut);

#endif
