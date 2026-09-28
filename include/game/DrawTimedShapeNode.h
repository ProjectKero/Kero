#ifndef GAME_DRAWTIMEDSHAPENODE_H
#define GAME_DRAWTIMEDSHAPENODE_H

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/ShapeRecord.h"

void fn_80063330(CollisionNode *node, ShapePrimitive *prim, f32 time);
s32 DrawTimedShapeNode(SceneView *view, CollisionNode *node, ShapeTable *table, f32 time);

#endif
