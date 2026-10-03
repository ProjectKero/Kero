#ifndef _GAME_BLENDVERTEXSKINNINGWEIGHTS
#define _GAME_BLENDVERTEXSKINNINGWEIGHTS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SkinnedMeshEntry.h"

/* outBounds = 6-float AABB (min xyz, max xyz) of the computed points.
 * positions = output array of `self->vertexCount` skinned Vec positions
 * (game/TestSweepVsSkinnedMeshEntry.c/game/TestSweepVsStaticMeshEntry.c's
 * own `g_skinnedVertices` at every real call site - confirmed real element
 * type, not the opaque scratch blob it used to be treated as). */
void BlendVertexSkinningWeights(SkinnedMeshEntry *self, f32 *outBounds, Vec *positions);

#endif
