#ifndef GAME_NODETOUCHESSWEEPPATH_H
#define GAME_NODETOUCHESSWEEPPATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/SweepQuery.h"

/* Whether `node` touches the swept path of `count` points from `path`, in the query's frame. */
s32 NodeTouchesSweepPath(SweepQuery *query, Actor *node, Vec *path, s32 count);

#endif
