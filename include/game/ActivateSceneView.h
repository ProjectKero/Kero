#ifndef GAME_ACTIVATEACTORMANAGERWIDGET_H
#define GAME_ACTIVATEACTORMANAGERWIDGET_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* `pool` is the Scene; returns &pool->widgets[index]. */
SceneView *ActivateSceneView(Scene *scene, s32 index);

#endif
