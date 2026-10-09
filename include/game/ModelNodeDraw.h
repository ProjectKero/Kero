#ifndef GAME_MODELNODEDRAW_H
#define GAME_MODELNODEDRAW_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/Scene.h"
#include "game/DrawModelNodes.h"

s32 ClipFocusSegmentToBox(Vec *corners, s32 focusActive, SceneViewFocus *focus);
s32 DrawShapeNodeUnculled(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
void DrawParticleNode(SceneView *view, Actor *node, s32 unused);
void QueueParticleNodeDraws(SceneView *view, Actor *node, s32 unused);
s32 DrawMorphShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
s32 DrawActorModel(SceneView *view, Actor *node, BOOL skipNodeCull);
s32 DrawShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx);
void BuildNodeWorldToLocalMtx(Mtx44 out, struct Actor *node);

/* BuildNodeLocalToWorldMtx with the node's first basis row negated. */
void BuildNodeMirroredLocalToWorldMtx(void *outMtx, Actor *node);

/* Builds a Actor's own local-to-world (forward) transform Mtx44 -
 * see game/BuildNodeWorldToLocalMtx.c's doc comment. */
void BuildNodeLocalToWorldMtx(void *outMtx, void *node);

#endif
