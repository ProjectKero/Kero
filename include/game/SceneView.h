#ifndef GAME_SCENEVIEW_H
#define GAME_SCENEVIEW_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>

/* Camera mode 18: keeps the followed actor and a partner actor in frame. */
void UpdateSceneViewDuel(SceneView *view, f32 dt);

void StartSceneViewDuel(SceneView *view, Actor *target, Actor *partner, f32 radius, f32 angle, f32 height, f32 lift, f32 blend, s32 keepView);

/* Camera mode 15: an orbit camera around a point that moves between two
 * points over a fixed time. */
void UpdateSceneViewBlendOrbit(SceneView *view, f32 dt);

void StartCameraBlendBetweenEyes(SceneView *view, Actor *from, Actor *target, f32 nearDistance, f32 farDistance, f32 duration);
void UpdateSceneViewIdle13(SceneView *view, f32 dt);

/* Camera mode 12: a fixed eye that shakes along the camera's right and up axes. */
void UpdateSceneViewShake(SceneView *view, f32 dt);

void StartSceneViewShake(SceneView *view, s32 tag, f32 rightAmp, f32 upAmp, f32 duration);

void SetCornerShotBase(Actor *actor);

void SetCornerShotCorner(s32 corner);

void SetCornerShotSpread(f32 value);
void SetCornerShotField4(f32 value);
void UpdateSceneViewIdle16(SceneView *view, f32 dt);
void SetSceneViewLookAt(SceneView *view, s32 unused1, s32 unused2, Vec *v1, Vec *v2);

/* Camera mode 11: the eye sits at one of the corners of g_cornerShot, looking at the followed actor. */
void UpdateSceneViewCornerShot(SceneView *view, f32 dt);

#endif
