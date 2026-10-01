#ifndef _GAME_DRAWSHAPEPRIMITIVEINDEXED
#define _GAME_DRAWSHAPEPRIMITIVEINDEXED

#include <dolphin/types.h>
#include "game/Actor.h"

/* Draws a primitive as `triangleCount` triangles indexing `vertices`
 * (a blended or skinned copy of its vertices) and, with
 * SHAPE_PRIMITIVE_INDEXED_UVS, its texture coordinates. */
void DrawShapePrimitiveIndexed(Actor *node, void *item, void *vertices);
void DrawIndexedTriangles(Actor *node, void *item, void *vertices);

#endif
