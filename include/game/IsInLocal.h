#ifndef GAME_ISINLOCAL_H
#define GAME_ISINLOCAL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether `target` is within `radius` of `center`, which is in `node`'s local space. */
BOOL IsInLocalRadius(Actor *node, Vec *center, f32 radius, Actor *target);

/* Whether `target` is in the XZ box around `center` (in `node`'s local space). */
BOOL IsInLocalBox(Actor *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target);

#endif
