#ifndef GAME_UPDATESCENEVIEWSIDELOOK_H
#define GAME_UPDATESCENEVIEWSIDELOOK_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 10: looks at the followed actor plus the offset, with an up
 * vector perpendicular to both the line of sight and `sideAxis`. */
void UpdateSceneViewSideLook(SceneView *view, f32 dt);

#endif
