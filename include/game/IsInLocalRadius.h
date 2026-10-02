#ifndef _GAME_FN_8009987C
#define _GAME_FN_8009987C

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether `target` is within `radius` of `center`, which is in `node`'s local space. */
BOOL IsInLocalRadius(Actor *node, Vec *center, f32 radius, Actor *target);

#endif
