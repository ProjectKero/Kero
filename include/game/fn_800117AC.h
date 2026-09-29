#ifndef GAME_FN_800117AC
#define GAME_FN_800117AC

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* fn_80011624 for an actor's own position: the ground height under `actor`
 * is stored in `heightOut`, the node it came from in `hitOut` (if not NULL).
 * Returns the kind of surface found (-1 none, 0 octree, 1 probed floor or
 * ceiling, 2 platform, 3 steppable node). */
s32 fn_800117AC(void *actor, void *obj, f32 *heightOut, CollisionNode **hitOut);

#endif
