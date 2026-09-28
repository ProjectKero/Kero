#ifndef GAME_QUEUECALLBACKNODEDRAW_H
#define GAME_QUEUECALLBACKNODEDRAW_H

#include <dolphin/types.h>
#include "game/Scene.h"

void fn_80052168(SceneView *view, CollisionNode *node);
void QueueCallbackNodeDraw(SceneView *view, CollisionNode *node);

#endif
