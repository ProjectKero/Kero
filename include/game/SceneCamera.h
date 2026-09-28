#ifndef _GAME_SCENECAMERA
#define _GAME_SCENECAMERA

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"

BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up);
void UpdateSceneViewPlanes(SceneView *view);
MtxPtr BuildCameraViewMtx(SceneCamera *camera, Mtx44 out);
void ResetSceneViewCameraAxes(SceneView *view);
void SetSceneViewDepthRange(SceneView *view, u32 zMin, u32 zMax, f32 nearZ, f32 farZ);
void SetSceneViewViewport(SceneView *view, s32 width, s32 height, s32 scaledWidth, s32 scaledHeight, f32 fovY);

#endif
