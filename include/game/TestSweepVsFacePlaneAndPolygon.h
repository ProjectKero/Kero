#ifndef _GAME_TESTSWEEPVSFACEPLANEANDPOLYGON
#define _GAME_TESTSWEEPVSFACEPLANEANDPOLYGON

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SweepQueryContext.h"

s32 TestSweepVsFacePlaneAndPolygon(SweepQueryContext *ctx, u16 *face, Vec *vertices, Vec *normal);

#endif
