#ifndef GAME_FN_80011624
#define GAME_FN_80011624

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* Finds the ground height under the position `pos` points to (x, y, z; y is
 * updated to the height found) for `actor`, whose reach is in `obj`. Returns
 * -1 with no surface, 0 for the octree, 1 for a probed surface, 3 for a
 * steppable node; `hitOut` (if not NULL) receives the node found. */
s32 fn_80011624(void *actor, void *obj, f32 *pos, CollisionNode **hitOut);

#endif
