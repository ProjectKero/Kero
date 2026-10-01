#ifndef GAME_FN_8003F13C
#define GAME_FN_8003F13C

#include <dolphin/types.h>
#include "game/SweepContact.h"
#include "game/SweepQuery.h"

/* Tests the sweep along the `count` points at `path` against `node` in the
 * query's frame and writes the contacts to `out`; returns how many. */
s32 fn_8003F13C(SweepQuery *query, CollisionNode *node, Vec *path, u16 count, s16 kind, SweepContact *out);

#endif
