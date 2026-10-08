#ifndef GAME_ACTIVATESCENEVIEW_H
#define GAME_ACTIVATESCENEVIEW_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* `pool` is the Scene; returns &pool->widgets[index]. */
SceneView *ActivateSceneView(Scene *scene, s32 index);

#endif
