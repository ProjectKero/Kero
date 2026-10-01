#ifndef GAME_FN_80040A14
#define GAME_FN_80040A14

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/SweepQuery.h"

/* Whether `node` touches the swept path of `count` points from `path`, in the query's frame. */
s32 fn_80040A14(SweepQuery *query, CollisionNode *node, Vec *path, s32 count);

#endif
