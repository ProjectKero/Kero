#ifndef GAME_VEC3MATH_H
#define GAME_VEC3MATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Computes the (unit, when non-degenerate) normal of the triangle
 * v0,v1,v2 - see game/ComputeTriangleNormal.c's own doc comment. */
void ComputeTriangleNormal(Vec *outNormal, Vec *v0, Vec *v1, Vec *v2);

/* dst = (p1 - p0) x (p2 - p1), the unnormalized normal of triangle
 * p0,p1,p2. */
void ComputeTriangleCross(Vec *dst, Vec *p0, Vec *p1, Vec *p2);

f32 ComputeNormalizedXZDelta(Vec *dst, Vec *a, Vec *b);
f32 ComputeNormalizedDelta(Vec *out, Vec *a, Vec *b);
f32 NormalizeVec3Into(Vec *dest, Vec *src);

/* Scales the 3-float vector `v` to unit length (unless it is shorter than
 * 1e-7) and returns its original length. */
f32 NormalizeVec3(Vec *v);

/* 1 / sqrt(delta[0]^2 + delta[2]^2) - the reciprocal of ComputeXZDistance's
 * own XZ-plane distance. See game/ComputeXZInverseDistance.c's own doc
 * comment. */
f32 ComputeXZInverseDistance(f32 *delta);

/* sqrt(delta[0]^2 + delta[2]^2) - horizontal/XZ-plane distance, y ignored.
 * See game/ComputeDistanceHelpers.c's own doc comment. Real 1-arg
 * signature confirmed via ground-truth disasm (r4 is never read) - 2
 * separate earlier-pass callers (game/ResolveSweepVsCapsuleNode.c,
 * game/OpDispatchLevelDataField.c) had each guessed a different, wrong
 * extra-arg shape for this same address before this file's own body was
 * independently landed. */
f32 ComputeXZDistance(f32 *delta);

/* sqrt(delta[0]^2 + delta[1]^2 + delta[2]^2) - full 3D Euclidean
 * distance. See game/ComputeDistanceHelpers.c's own doc comment. */
f32 ComputeDistance3D(f32 *delta);

void MulVec4InPlace(register f32 *dst, register const f32 *other);

/* Real paired-single RGBA lerp: out4 = in4 + (end4 - in4) * t. `t` is a
 * genuine 4th argument passed in f1 - every existing call site in this
 * project was dropping it entirely (a real bug, found and fixed
 * alongside this function's own landing; see game/DrawScreenFadeOverlay.c
 * and the 3 game/LevelStateUpdate*.c call sites for the fix). */
void LerpScreenFadeOverlay(f32 *out4, f32 *in4, f32 *end4, f32 t);

void AddScaledVec4(f32 *dest4, f32 *src4, f32 scale);

#endif
