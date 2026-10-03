#ifndef _GAME_FN_8001267C
#define _GAME_FN_8001267C

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include <dolphin/mtx.h>

/* Real signature derived from the richer of its 2 real callers
 * (game/DispatchActorMovementState.c, which genuinely reads back a written `void *`
 * through this 5th out-param - `hitOut != NULL` / `hitOut->0x10` are both
 * read after the call). game/UpdateCorridorFallbackSearchMovementState.c always passes literal 0 for
 * this argument (its own local extern previously typed it `s32 zero`) -
 * compiles identically to a NULL void**, not a real disagreement. */
s32 fn_8001267C(struct Actor *actor, struct RenderSlotExtraData *obj, s32 kind, Vec *pos, void **hitOut);

#endif
