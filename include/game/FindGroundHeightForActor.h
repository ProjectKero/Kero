#ifndef GAME_FINDGROUNDHEIGHTFORACTOR_H
#define GAME_FINDGROUNDHEIGHTFORACTOR_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

struct RenderSlotExtraData;

/* Finds the ground height under `pos` (its y is updated to the height found)
 * for `actor`, whose reach is in `obj`. Returns -1 with no surface, 0 for
 * the octree, 1 for a probed surface, 3 for a steppable node; `hitOut` (if
 * not NULL) receives the node found. */
s32 FindGroundHeightForActor(Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, Actor **hitOut);

#endif
