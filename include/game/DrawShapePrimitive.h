#ifndef GAME_DRAWSHAPEPRIMITIVE_H
#define GAME_DRAWSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* An actor's optional pre-draw hook (Actor.callback): returning FALSE skips
 * the primitive. The draws that bring their own vertex buffer pass it too. */
typedef BOOL (*ShapePrimitiveDrawHook)(CollisionNode *node, void *item);
typedef BOOL (*ShapePrimitiveVerticesDrawHook)(CollisionNode *node, void *item, void *vertices);

void DrawShapePrimitiveWithVertices(CollisionNode *node, void *item, void *vertices);
void DrawShapePrimitive(CollisionNode *node, void *item);

#endif
