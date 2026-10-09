#ifndef GAME_SCENECAMERA_H
#define GAME_SCENECAMERA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/PlaneOutcode.h"
#include "game/UpdateSceneViewProjection.h"

BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up);
void UpdateSceneViewPlanes(SceneView *view);
MtxPtr BuildCameraViewMtx(SceneCamera *camera, Mtx44 out);
void ResetSceneViewCameraAxes(SceneView *view);
void SetSceneViewDepthRange(SceneView *view, u32 zMin, u32 zMax, f32 nearZ, f32 farZ);
void SetSceneViewViewport(SceneView *view, s32 width, s32 height, s32 scaledWidth, s32 scaledHeight, f32 fovY);
void BuildOrthoMtx44(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
s32 ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes);
void SetVecXYZ(f32 *arg0, f32 x, f32 y, f32 z);
void UpdateSceneViewProjection(struct SceneView *view);

#endif
