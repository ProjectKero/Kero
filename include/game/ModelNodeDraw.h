#ifndef GAME_MODELNODEDRAW_H
#define GAME_MODELNODEDRAW_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"

s32 ClipFocusSegmentToBox(Vec *corners, s32 focusActive, SceneViewFocus *focus);
s32 DrawShapeNodeUnculled(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
void DrawParticleNode(SceneView *view, Actor *node, s32 unused);
void QueueParticleNodeDraws(SceneView *view, Actor *node, s32 unused);
s32 DrawAnimBlendShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
s32 DrawActorModel(SceneView *view, Actor *node, BOOL skipNodeCull);
s32 DrawShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
void BuildNodeWorldToLocalMtx(Mtx44 out, struct Actor *node);

/* BuildNodeLocalToWorldMtx with the node's first basis row negated. */
void BuildNodeMirroredLocalToWorldMtx(Mtx44 outMtx, Actor *node);

/* Builds a Actor's own local-to-world (forward) transform Mtx44 -
 * see BuildNodeWorldToLocalMtx's doc comment. */
void BuildNodeLocalToWorldMtx(void *outMtx, Actor *node);

void *AllocExtraBuffer(Actor *ctx, s32 size, s32 flags);

extern Actor **g_actorPool;

void UnpoolActor(Actor *node);
void PoolActor(Actor *owner, Actor *node);

struct ShapeTable;

struct ShapeRecord *LinkPoolNodeToChain(struct ShapeTable *base, s32 idx1, s32 idx2);

void SetActorPool(Actor **pool);

#endif
