#ifndef GAME_DRAWSHAPEPRIMITIVE_H
#define GAME_DRAWSHAPEPRIMITIVE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* An actor's optional pre-draw hook (Actor.callback): returning FALSE skips
 * the primitive. The draws that bring their own vertex buffer pass it too. */
typedef BOOL (*ShapePrimitiveDrawHook)(Actor *node, void *item);
typedef BOOL (*ShapePrimitiveVerticesDrawHook)(Actor *node, void *item, void *vertices);

void DrawShapePrimitiveWithVertices(Actor *node, void *item, void *vertices);
void DrawShapePrimitive(Actor *node, void *item);

#endif
