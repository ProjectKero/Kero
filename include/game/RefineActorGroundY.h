#ifndef GAME_REFINEACTORGROUNDY_H
#define GAME_REFINEACTORGROUNDY_H

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;

/* Confirmed 4-arg via the function's own ground-truth disasm prologue
 * (only r3/r4/r5/f1 ever read): (actor, obj, pos, weight). `pos` is a
 * real 3-float Vec forwarded verbatim into TestVerticalProbeVsActor
 * and FindNearestNodeAndStoreResult's own same-named parameter at both
 * real call sites below - same object every sibling movement-state file
 * passes as `self + 0x38`/`out`. Returns s32 (a small status/event code:
 * 8, 0x10-ish flag combos, or an OR of FindNearestNodeAndStoreResult's
 * found-flag with FindSurfacesAboveAndBelow's own low 2 status bits) - real callers
 * that only declared `void` return just discard it, which is harmless.
 *
 * NOTE: 2 stale sibling-file externs (game/UpdateCorridorFollowVariantMovementState.c's
 * own 6-arg version, game/UpdateGroundProbeMovementState.c's own 8-arg version) were
 * never actually disasm-verified against this function's real prologue -
 * left untouched, out of this pass's scope (their own call sites, not
 * this function, would need re-deriving to fix). */
s32 RefineActorGroundY(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *pos, f32 weight);

#endif
