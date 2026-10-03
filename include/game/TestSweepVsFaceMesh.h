#ifndef GAME_TESTSWEEPVSFACEMESH_H
#define GAME_TESTSWEEPVSFACEMESH_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include "game/SweepQueryContext.h"

s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *node, ShapeRecord *shape);

#endif
