#ifndef GAME_FN_800B3C44_H
#define GAME_FN_800B3C44_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include "game/SweepQueryContext.h"

s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *node, ShapeRecord *shape);

#endif
