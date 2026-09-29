#ifndef GAME_UPDATESCENEVIEWORBITFOLLOW_H
#define GAME_UPDATESCENEVIEWORBITFOLLOW_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera modes 1 and 17: the eye orbits the followed actor at the follow
 * distance and pitch, easing toward them. */
void UpdateSceneViewOrbitFollow(SceneView *view, f32 dt);

#endif
