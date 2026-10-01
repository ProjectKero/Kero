#ifndef GAME_GETATTACHPOINTPOSITIONS_H
#define GAME_GETATTACHPOINTPOSITIONS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Writes the world position of attach point `indices[i]` of the render slot
 * `actor` to `out[i]` for each of `count` indices (a point past the model's
 * last one gets (0, 0, 0)). Poses the slot's skeleton at its current
 * animation time first. Unless `skipRootAdjust`, the root is held in place
 * as PoseRenderSlotSkeleton does. Returns 0 when the model has no attach
 * points, 1 otherwise. */
s32 GetAttachPointPositions(Actor *actor, s32 count, u16 *indices, Vec *out, BOOL skipRootAdjust);

#endif
