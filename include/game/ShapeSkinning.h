#ifndef GAME_SHAPESKINNING_H
#define GAME_SHAPESKINNING_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ModelExtraData.h"
#include "game/ShapeRecord.h"
#include "game/SkinnedMeshEntry.h"
#include "game/ActorPool.h"
#include "game/PoolNodeList.h"

/* Writes the world position of attach point `indices[i]` of the render slot
 * `actor` to `out[i]` for each of `count` indices (a point past the model's
 * last one gets (0, 0, 0)). Poses the slot's skeleton at its current
 * animation time first. Unless `skipRootAdjust`, the root is held in place
 * as PoseActorSkeleton does. Returns 0 when the model has no attach
 * points, 1 otherwise. */
s32 GetAttachPointPositions(Actor *actor, s32 count, u16 *indices, Vec *out, BOOL skipRootAdjust);

ShapeSkinVertex *SkinShapePrimitive(ParsedBlobHeader *model, ModelExtraData *slot, ShapePrimitive *prim, Vec *bounds);
void SwitchAnimChannel(Actor *actor, s32 animIndex);
void SeekAnimChannel(Actor *actor, s32 animIndex, u32 time);
void AdvanceAnimTimerAndEvaluate(Actor *actor, f32 delta);
void PoseActorSkeleton(Actor *node, BOOL skipRootAdjust);

/* outBounds = 6-float AABB (min xyz, max xyz) of the computed points.
 * positions = output array of `entry->vertexCount` skinned Vec positions
 * (g_skinnedVertices in TestSweepVsSkinnedMeshEntry and
 * TestSweepVsStaticMeshEntry). */
void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions);

/* The posed bone matrices of the skeleton being drawn (PoseActorSkeleton). */
extern Mtx44 g_boneMatrices[64];

void *AllocShapeVertexBuffer(ParsedBlobHeader *model);

void FreeActorVertexBuffer(Actor *actor);

void RebaseShapeTextureIds(ShapeRecord *shape, u16 firstTexBindingIndex);

void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable);

ShapeRecord *SetModelShapeHidden(Actor *actor, s32 index, BOOL visible);

#endif
