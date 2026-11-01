#ifndef _GAME_BLENDVERTEXSKINNINGWEIGHTS
#define _GAME_BLENDVERTEXSKINNINGWEIGHTS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SkinnedMeshEntry.h"

/* outBounds = 6-float AABB (min xyz, max xyz) of the computed points.
 * positions = output array of `entry->vertexCount` skinned Vec positions
 * (g_skinnedVertices in TestSweepVsSkinnedMeshEntry and
 * TestSweepVsStaticMeshEntry). */
void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions);

/* The posed bone matrices of the skeleton being drawn (PoseActorSkeleton). */
extern Mtx44 g_boneMatrices[64];

#endif
