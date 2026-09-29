#ifndef _GAME_FN_80099744
#define _GAME_FN_80099744

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"

/* Whether `target` is in the XZ box around `center` (in `node`'s local space). */
BOOL fn_80099744(CollisionNode *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target);

#endif
