#ifndef GAME_EVALUATELOOPINGCATMULLROMSPLINE
#define GAME_EVALUATELOOPINGCATMULLROMSPLINE

#include <dolphin/types.h>
#include <dolphin/mtx.h>

Vec *EvaluateLoopingCatmullRomSpline(s32 count, Vec *points, Vec *out, f32 t);

#endif
