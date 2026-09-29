#ifndef GAME_FN_80012BD4
#define GAME_FN_80012BD4

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"

/* Finds the surface under `pos` for `actor` (whose ground movement state is
 * `obj`): the node it is tracking, else the octree's nearest surface, else
 * the probes of the entries under obj+0x110. Sets pos[1] (to the height found
 * plus the state's height offset), gives the surface normal to `outNormal`,
 * and returns the node found (or NULL). */
void *fn_80012BD4(Actor *actor, void *obj, f32 *pos, Vec *outNormal);

#endif
