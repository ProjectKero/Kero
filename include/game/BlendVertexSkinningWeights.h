#ifndef _GAME_BLENDVERTEXSKINNINGWEIGHTS
#define _GAME_BLENDVERTEXSKINNINGWEIGHTS

#include <dolphin/types.h>
#include <dolphin/vec.h>

/* self = a "skin group" record (u16 count @0, Vec[count] rest-pose local
 * positions @0x10, followed by a variable-length per-point blend-weight
 * stream - see game/BlendVertexSkinningWeights.c's own comment for the full layout).
 * outBounds = 6-float AABB (min xyz, max xyz) of the computed points.
 * positions = output array of `count` skinned Vec positions (game/
 * TestSweepVsSkinnedMeshEntry.c/game/TestSweepVsStaticMeshEntry.c's own `lbl_80268D40` at every real call
 * site - confirmed real element type, not the opaque scratch blob it used
 * to be treated as). */
void BlendVertexSkinningWeights(void *self, f32 *outBounds, Vec *positions);

#endif
