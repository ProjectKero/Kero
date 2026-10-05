#ifndef GAME_FINDGROUNDUNDERACTOR
#define GAME_FINDGROUNDUNDERACTOR

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Finds the surface under `pos` for `actor` (whose ground movement state is
 * `obj`): the node it is tracking, else the octree's nearest surface, else
 * the probes of the entries under obj+0x110. Sets pos[1] (to the height found
 * plus the state's height offset), gives the surface normal to `outNormal`,
 * and returns the node found (or NULL). */
void *FindGroundUnderActor(Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, Vec *outNormal);

#endif
