#ifndef GAME_FINDGROUNDHEIGHTFORACTOR_H
#define GAME_FINDGROUNDHEIGHTFORACTOR_H

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include "game/Actor.h"

/* Finds the ground height under the position `pos` points to (x, y, z; y is
 * updated to the height found) for `actor`, whose reach is in `obj`. Returns
 * -1 with no surface, 0 for the octree, 1 for a probed surface, 3 for a
 * steppable node; `hitOut` (if not NULL) receives the node found. */
s32 FindGroundHeightForActor(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *pos, Actor **hitOut);

#endif
