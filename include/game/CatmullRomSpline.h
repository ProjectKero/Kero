#ifndef GAME_CATMULLROMSPLINE_H
#define GAME_CATMULLROMSPLINE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

Vec *EvaluateLoopingCatmullRomSpline(s32 count, Vec *points, Vec *out, f32 t);
f32 GetHermiteWeight01(f32 t);
void GetHermiteBasis(f32 *out, f32 t);

#endif
