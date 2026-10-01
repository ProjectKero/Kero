#ifndef GAME_NODETOUCHESSWEEPPATH_H
#define GAME_NODETOUCHESSWEEPPATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/SweepQuery.h"

/* Whether `node` touches the swept path of `count` points from `path`, in the query's frame. */
s32 NodeTouchesSweepPath(SweepQuery *query, CollisionNode *node, Vec *path, s32 count);

#endif
