#ifndef _GAME_COMPUTETRIANGLENORMAL
#define _GAME_COMPUTETRIANGLENORMAL

#include <dolphin/types.h>

/* Computes the (unit, when non-degenerate) normal of the triangle
 * v0,v1,v2 - see game/ComputeTriangleNormal.c's own doc comment. */
void ComputeTriangleNormal(void *outNormal, void *v0, void *v1, void *v2);

#endif
