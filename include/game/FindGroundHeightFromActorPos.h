#ifndef GAME_FINDGROUNDHEIGHTFROMACTORPOS_H
#define GAME_FINDGROUNDHEIGHTFROMACTORPOS_H

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include "game/Actor.h"

/* FindGroundHeightForActor for an actor's own position: the ground height under `actor`
 * is stored in `heightOut`, the node it came from in `hitOut` (if not NULL).
 * Returns the kind of surface found (-1 none, 0 octree, 1 probed floor or
 * ceiling, 2 platform, 3 steppable node). */
s32 FindGroundHeightFromActorPos(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *heightOut, Actor **hitOut);

#endif
