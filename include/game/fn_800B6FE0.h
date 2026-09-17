#ifndef _GAME_FN_800B6FE0
#define _GAME_FN_800B6FE0

#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/CollisionNode.h"

/**
 * Collects every CollisionNode within `threshold` of the segment from
 * `actor`'s own cached position to `*pos`, spliced into a singly-linked
 * result list via each node's own `resultNext` field. See
 * src/game/fn_800B6FE0.c's own doc comment for the real behavior.
 */
CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 threshold);

#endif
