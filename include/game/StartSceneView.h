#ifndef GAME_STARTSCENEVIEW_H
#define GAME_STARTSCENEVIEW_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

SceneView *StartSceneView(Scene *scene, Actor *owner, s32 index, s32 copyCamera);

#endif
