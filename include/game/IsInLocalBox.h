#ifndef _GAME_FN_80099744
#define _GAME_FN_80099744

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether `target` is in the XZ box around `center` (in `node`'s local space). */
BOOL IsInLocalBox(Actor *node, Vec *center, f32 minX, f32 maxX, f32 minZ, f32 maxZ, Actor *target);

#endif
