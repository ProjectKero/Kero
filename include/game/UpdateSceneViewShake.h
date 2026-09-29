#ifndef GAME_UPDATESCENEVIEWSHAKE_H
#define GAME_UPDATESCENEVIEWSHAKE_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 12: a fixed eye that shakes along the camera's right and up axes. */
void UpdateSceneViewShake(SceneView *view, f32 dt);

#endif
