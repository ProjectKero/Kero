#ifndef _GAME_COMPUTEDISTANCEHELPERS
#define _GAME_COMPUTEDISTANCEHELPERS

#include <dolphin/types.h>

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

/* 1 / sqrt(delta[0]^2 + delta[2]^2) - the reciprocal of ComputeXZDistance's
 * own XZ-plane distance. See game/ComputeXZInverseDistance.c's own doc
 * comment. */
f32 ComputeXZInverseDistance(f32 *delta);

#endif
