#ifndef GAME_QUEUECALLBACKNODEDRAW_H
#define GAME_QUEUECALLBACKNODEDRAW_H

#include <dolphin/types.h>
#include "game/Scene.h"

void fn_80052168(SceneView *view, Actor *node);
void QueueCallbackNodeDraw(SceneView *view, Actor *node);

#endif
