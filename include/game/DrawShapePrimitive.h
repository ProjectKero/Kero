#ifndef GAME_DRAWSHAPEPRIMITIVE_H
#define GAME_DRAWSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"

struct ShapePrimitive;

/* Does nothing. Its sole caller (game/RenderSlotItems.c) passes the actor,
 * the item and a vertex buffer. */
void SkipAltShapePrimitive(Actor *node, void *item, void *vertices);

void DrawShapePrimitiveWithVertices(Actor *node, void *item, void *vertices);

void DrawShapePrimitiveFlagged(Actor *node, void *item);

/* An actor's optional pre-draw hook (Actor.callback): returning FALSE skips
 * the primitive. The draws that bring their own vertex buffer pass it too. */
typedef BOOL (*ShapePrimitiveVerticesDrawHook)(Actor *node, void *item, void *vertices);

void DrawShapePrimitive(Actor *node, void *item);

/* Draws a primitive as `triangleCount` triangles indexing `vertices`
 * (a blended or skinned copy of its vertices) and, with
 * SHAPE_PRIMITIVE_INDEXED_UVS, its texture coordinates. */
void DrawShapePrimitiveIndexed(Actor *node, void *item, void *vertices);
void DrawIndexedTriangles(Actor *node, struct ShapePrimitive *prim, void *vertexBuffer);

#endif
