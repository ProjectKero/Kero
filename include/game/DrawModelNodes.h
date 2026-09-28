#ifndef GAME_DRAWMODELNODES_H
#define GAME_DRAWMODELNODES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/Scene.h"

/* The extraData of a morphing shape node (flags 0x04000000): drawn as its
 * `from` shape blended toward its `to` shape. */
typedef struct MorphShapeData {
    u16 fromShape;    /* +0x00: shape table indices */
    u16 toShape;      /* +0x02 */
    f32 weight;       /* +0x04: 0 = `from`, 1 = `to` */
    u8 unk08[4];
    u8 *vertexBuffer;  /* +0x0C: the blended vertices' buffer */
    s32 vertexStride; /* +0x10: bytes per blended vertex */
} MorphShapeData;

s32 DrawShapeNodeUnculled(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx);
void DrawParticleNode(SceneView *view, CollisionNode *node, s32 unused);
void QueueParticleNodeDraws(SceneView *view, CollisionNode *node, s32 unused);
s32 DrawMorphShapeNode(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx);
s32 DrawRenderSlotNode(SceneView *view, CollisionNode *node, BOOL skipNodeCull);
s32 DrawShapeNode(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx);

#endif
