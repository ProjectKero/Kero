#ifndef _GAME_SCENECAMERA
#define _GAME_SCENECAMERA

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"

BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up);
void UpdateSceneViewPlanes(SceneView *view);
MtxPtr BuildCameraViewMtx(SceneCamera *camera, Mtx44 out);

#endif
