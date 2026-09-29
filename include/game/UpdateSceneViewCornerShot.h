#ifndef GAME_UPDATESCENEVIEWCORNERSHOT_H
#define GAME_UPDATESCENEVIEWCORNERSHOT_H

#include <dolphin/types.h>
#include "game/Scene.h"

/* Camera mode 11: the eye sits at one of the corners of g_cornerShot, looking at the followed actor. */
void UpdateSceneViewCornerShot(SceneView *view, f32 dt);

#endif
