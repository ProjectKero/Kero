#ifndef GAME_UPDATESCENEVIEWSPRINGFOLLOW_H
#define GAME_UPDATESCENEVIEWSPRINGFOLLOW_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 3: the eye is pulled toward the follow distance from eyeGoal
 * as on a damped spring, and pushed out of the level geometry. */
void UpdateSceneViewSpringFollow(SceneView *view, f32 dt);

#endif
