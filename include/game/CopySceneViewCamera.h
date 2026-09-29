#ifndef GAME_COPYSCENEVIEWCAMERA_H
#define GAME_COPYSCENEVIEWCAMERA_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Gives `dst` the camera and look target of `src`, the follow start at
 * `src`'s eye, and re-aims it. */
void CopySceneViewCamera(SceneView *dst, SceneView *src);

#endif
