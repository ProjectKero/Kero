#ifndef GAME_COLLECTSWEEPPATHNODES_H
#define GAME_COLLECTSWEEPPATHNODES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/MotionSweep.h"

/* Sets up g_sweepQuery's frame for the `count - first` points of `path` from
 * `first` (its box, and axes that run along the path and across it) and
 * moves the nodes whose shape the path touches onto `sweep->touchedNodes`.
 * Returns 0 when the path is too short to have a direction or no node is
 * near it, 1 otherwise. */
s32 CollectSweepPathNodes(MotionSweep *sweep, Vec *path, s32 first, s32 count);

#endif
