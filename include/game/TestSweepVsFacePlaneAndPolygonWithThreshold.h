#ifndef _GAME_TESTSWEEPVSFACEPLANEANDPOLYGONWITHTHRESHOLD
#define _GAME_TESTSWEEPVSFACEPLANEANDPOLYGONWITHTHRESHOLD

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SweepQueryContext.h"

s32 TestSweepVsFacePlaneAndPolygonWithThreshold(SweepQueryContext *rec, Vec *vertices, u16 *face, Vec *normal, f32 threshold);

#endif
