#ifndef GAME_REFINEACTORGROUNDY_H
#define GAME_REFINEACTORGROUNDY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;
struct RenderSlotExtraData;

/* Moves `pos` (a walker's position) onto the ground under it: the cached
 * contact node's surface, else the nearest octree node or probed surface,
 * with `weight` added to the height. Returns 8 for the contact node,
 * otherwise FindNearestNodeAndStoreResult's 0x10 found flag OR'd with
 * FindSurfacesAboveAndBelow's surface bits. */
s32 RefineActorGroundY(struct Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, f32 weight);

#endif
