#ifndef GAME_GETSCROLLSURFACEVELOCITY_H
#define GAME_GETSCROLLSURFACEVELOCITY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorPairEffectExtraData.h"

/* How fast the scrolling surface (the model quad `quadIndex` of the render slot
 * `link->slotOffset` past `node`'s) carries a point at `pos` (only its x and
 * z count): the way the surface's world-space tangents run along the texture
 * scroll. Returns 0 when there is no such quad or `pos` is over none of it. */
s32 GetScrollSurfaceVelocity(Actor *node, ActorPairEffectExtraData *link, Vec *pos, s32 quadIndex, Vec *out);

#endif
