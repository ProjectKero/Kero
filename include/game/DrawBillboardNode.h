#ifndef GAME_DRAWBILLBOARDNODE_H
#define GAME_DRAWBILLBOARDNODE_H

#include <dolphin/types.h>
#include "game/Scene.h"

void fn_80061338(void *extraData);
void DrawBillboardNode(SceneView *view, CollisionNode *node, ShapeTable *table);

#endif
