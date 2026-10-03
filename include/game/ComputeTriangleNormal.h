#ifndef _GAME_COMPUTETRIANGLENORMAL
#define _GAME_COMPUTETRIANGLENORMAL

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Computes the (unit, when non-degenerate) normal of the triangle
 * v0,v1,v2 - see game/ComputeTriangleNormal.c's own doc comment. */
void ComputeTriangleNormal(Vec *outNormal, Vec *v0, Vec *v1, Vec *v2);

#endif
