#ifndef _GAME_PROBEPATHGROUNDAHEAD
#define _GAME_PROBEPATHGROUNDAHEAD

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include <dolphin/mtx.h>

/* Real signature derived from the richer of its 2 real callers
 * (game/DispatchActorMovementState.c, which genuinely reads back a written `void *`
 * through this 5th out-param - `hitOut != NULL` / `hitOut->0x10` are both
 * read after the call). game/UpdateTrajectoryFallbackSearchMovementState.c always passes literal 0 for
 * this argument (its own local extern previously typed it `s32 zero`) -
 * compiles identically to a NULL void**, not a real disagreement. */
s32 ProbePathGroundAhead(struct Actor *actor, struct RenderSlotExtraData *obj, s32 kind, Vec *pos, void **hitOut);

#endif
