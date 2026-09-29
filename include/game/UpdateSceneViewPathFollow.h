#ifndef GAME_UPDATESCENEVIEWPATHFOLLOW_H
#define GAME_UPDATESCENEVIEWPATHFOLLOW_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 6: the eye rides a looping spline path of the followed actor's path actor. */
void UpdateSceneViewPathFollow(SceneView *view, f32 dt);

#endif
