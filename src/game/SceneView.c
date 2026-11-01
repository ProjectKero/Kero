#include <dolphin/types.h>
#include "game/CornerShot.h"
#include "game/Scene.h"
#include "game/SetCornerShotSpread.h"
#include <dolphin/mtx.h>
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/SetCornerShotCorner.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/Actor.h"
#include "game/SetCornerShotBase.h"
#include <stddef.h>
#include "game/PsVec.h"
#include "game/SceneViewCameras.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/Vec3Math.h"
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/Mtx44.h"
#include "game/SceneViewModes.h"
#include "game/fabsf.h"
#include "game/TrigPoly.h"
#include "game/JitteredWaves.h"

/**
 * @note Address: 0x80083E58
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Sets up the camera shake of mode 12 (UpdateSceneViewShake) on `view`:
 * the shake is centred on the active view's current eye, swings `rightAmp`
 * and `upAmp` along the camera's axes and fades over `duration` seconds
 * from now.
 */
void StartSceneViewShake(SceneView *view, s32 tag, f32 rightAmp, f32 upAmp, f32 duration) {
    view->shakeTag = tag;
    view->anchorEye = g_scene->activeView->camera.eye;
    view->shakeRightAmp = rightAmp;
    view->shakeUpAmp = upAmp;
    view->shakeDuration = duration;
    view->shakeElapsed = 0.0f;
}

/**
 * @note Address: 0x80083CC0
 * @note Size: 0x198
 * @note Match: 100%
 *
 * Camera mode 12 (entry 12 of the status table): looks at the look target
 * from the fixed eye in anchorEye, moved along the camera's right and up axes
 * by triangle waves of the scene time (ten cycles per five seconds, phased
 * by the eye's own x and y) scaled by the two amplitudes and a fade. The
 * fade runs over `shakeDuration` seconds (up for a negative one, down for a
 * positive one; zero holds it at full) and the shake stops once
 * `shakeElapsed` has passed it.
 */
void UpdateSceneViewShake(SceneView *view, f32 dt) {
    Scene *scene = g_scene;
    Vec eye;
    f32 shakeRight;
    f32 shakeUp;
    f32 fade;

    eye = view->anchorEye;
    if (view->shakeElapsed < fabsf(view->shakeDuration)) {
        if (0.0f == view->shakeDuration) {
            fade = 1.0f;
        } else {
            view->shakeElapsed += dt;
            if (view->shakeDuration < 0.0) {
                fade = view->shakeElapsed / fabsf(view->shakeDuration);
            } else {
                fade = 1.0f - view->shakeElapsed / fabsf(view->shakeDuration);
            }
        }
        shakeRight = fade * (view->shakeRightAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->anchorEye.x, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.right, shakeRight, &eye);
        shakeUp = fade * (view->shakeUpAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->anchorEye.y, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.up, shakeUp, &eye);
    }
    SetSceneCameraLookAt(&view->camera, &eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083CBC
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing.
 */
void UpdateSceneViewIdle13(SceneView *view, f32 dt) {
}

/**
 * @note Address: 0x80083B50
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * Starts camera mode 15 (a timed blend between two eyes) on `view`, which
 * follows `target`: takes the direction from `from` to `target`, turns it
 * by a fixed angle about Y and puts the two eyes on it, `nearDistance` and
 * `farDistance` from `from`. Runs the blend for `duration` seconds,
 * puts the eye at the first one, points the look target at `target` and aims
 * the camera, Y axis up.
 */
void StartCameraBlendBetweenEyes(SceneView *view, Actor *from, Actor *target, f32 nearDistance, f32 farDistance, f32 duration) {
    Vec dir;
    AlignedMtx44 rot;

    ComputeNormalizedDelta(&dir, &from->pos, &target->pos);
    RotYToMtx44(rot.m, 0.2617994f);
    RotatePoint(&dir, &dir, rot.m);
    ScaleAddVec(&view->blendFrom, &dir, nearDistance, &from->pos);
    ScaleAddVec(&view->blendTo, &dir, farDistance, &from->pos);
    view->followTarget = target;
    view->partner = from;
    view->blendTime = 0.0f;
    view->blendDuration = duration;
    SetVec3(&view->camera.eye, view->blendFrom.x, view->blendFrom.y, view->blendFrom.z);
    SetSceneViewFollowTarget(view, target, 0.0f, 0.0f, 0.0f);
    view->lookTargetStart = view->lookTarget;
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083794
 * @note Size: 0x3BC
 * @note Match: 100%
 *
 * Camera mode 15 (entry 15 of the status table): for `blendDuration`
 * seconds, an orbit camera like UpdateSceneViewOrbitFollow (with the pitch
 * goalPitch used as is, and no octree push) around a point that moves from
 * `blendTo` to `blendFrom` along a quarter cosine. The look target eases
 * toward the midpoint of the followed actor and the partner at half the
 * usual catch-up rate.
 */
void UpdateSceneViewBlendOrbit(SceneView *view, f32 dt) {
    AlignedMtx44 rot;
    Vec w;
    Vec mid;
    Vec step;
    Vec flat;
    Vec axis;
    Actor *target = view->followTarget;
    f32 catchUp;
    f32 dist;
    f32 spring;
    f32 speed;
    f32 pull;

    if (target != NULL) {
        if (view->blendTime < view->blendDuration) {
            view->blendTime += dt;
            LerpVec3(&mid, &view->blendTo, &view->blendFrom, CosPoly(1.5707964f * (view->blendTime / view->blendDuration)));
            SubVec(&w, &view->camera.eye, &mid);
            SubVec(&step, &view->lookTargetStart, &mid);
            ScaleVec(&step, &step, dt);
            dist = NormalizeVec3(&w);
            if (dist > 1e-07f) {
                dist = -view->distance;
                if (fabsf(dist) > 1e-07f) {
                    view->distance += dt * (view->springStiffness * dist);
                }
                spring = view->springStiffness * (view->distance - dist) + view->springDamping * DotVec(&w, &step) / dist;
                ScaleVec(&step, &w, spring * dt);
                SubVec(&w, &view->camera.eye, &mid);
                dist = ComputeDistance3D(&w.x);
                flat.x = w.x;
                flat.y = 0.0f;
                flat.z = w.z;
                if (NormalizeVec3(&flat) > 1e-07f) {
                    CrossVec(&g_unitAxes[1], &flat, &axis);
                    ScaleVec(&flat, &flat, dist);
                    AxisAngleToMtx44(rot.m, &axis, view->goalPitch);
                    RotatePoint(&flat, &flat, rot.m);
                    SubVec(&flat, &flat, &w);
                    pull = view->springStiffness * NormalizeVec3(&flat);
                    ScaleAddVec(&step, &flat, pull * dt, &step);
                }
            }
            AddVecInPlace(&view->camera.eye, &step);
            view->lookTargetStart = mid;
            LerpVec3(&mid, &(view->partner)->pos, &target->pos, 0.5f);
            SubVec(&w, &mid, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&w);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}

/**
 * @note Address: 0x80083540
 * @note Size: 0x254
 * @note Match: 100%
 *
 * Starts a view's two-actor framing camera (status 18, see
 * UpdateSceneViewDuel) on `target` and `partner`: stores the orbit
 * `radius`, `angle`, `height`, `lift` and `blend`, places the eye on the
 * orbit `radius` from the partner (on the line from it to the target turned
 * by `angle` degrees, `height` above it) as the eye goal, and resets the
 * easing (rate, wanted distance and the distance from the eye to that
 * goal). Unless `keepView` is nonzero the eye also jumps to the goal and the
 * look target to the point `blend` of the way from the target to the
 * partner.
 */
void StartSceneViewDuel(SceneView *view, Actor *target, Actor *partner, f32 radius, f32 angle, f32 height, f32 lift, f32 blend, s32 keepView) {
    AlignedMtx44 rot;
    Vec side;
    Vec axis;
    Vec p;
    Vec delta;

    view->followTarget = target;
    view->partner = partner;
    SubVecXZ(&side, &target->pos, &partner->pos);
    NormalizeVec3(&side);
    CrossVec(&g_unitAxes[1], &side, &axis);
    NormalizeVec3(&axis);
    RotYToMtx44(rot.m, 3.1415927f * angle / 180.0f);
    RotatePoint(&side, &axis, rot.m);
    ScaleAddVec(&p, &side, radius, &partner->pos);
    p.y = partner->pos.y + height;
    view->eyeGoal = p;
    if (keepView == 0) {
        view->camera.eye = p;
        LerpVec3(&view->lookTarget, &target->pos, &partner->pos, blend);
    }
    view->springStiffness = kSceneViewCatchUpRate;
    view->goalDistance = 0.1f;
    SubVec(&delta, &view->camera.eye, &p);
    view->distance = ComputeDistance3D(&delta.x);
    view->lookTargetStart = view->camera.eye;
    view->duelRadius = radius;
    view->duelAngle = angle;
    view->duelHeight = height;
    view->duelLift = lift;
    view->duelBlend = blend;
}

/**
 * @note Address: 0x800831D0
 * @note Size: 0x370
 * @note Match: 100%
 *
 * Camera mode 18 (entry 18 of the status table): a camera for two actors
 * facing each other. The follow distance eases toward goalDistance, and the eye
 * is pulled along its line to eyeGoal by the spring on that distance (as
 * in UpdateSceneViewSpringFollow, with no approach speed). When `duelOrbit`
 * is set the eye and eyeGoal are also put at `duelRadius` around the
 * partner, on the horizontal line from the partner to the followed actor
 * turned by `duelAngle` degrees, `duelHeight` above the partner. The look
 * target eases toward the point `duelBlend` of the way from the followed
 * actor to the partner (raised by `duelLift`) at half the usual catch-up
 * rate, jumping straight to the followed actor while `duelOrbit` is set.
 */
void UpdateSceneViewDuel(SceneView *view, f32 dt) {
    AlignedMtx44 rot;
    Vec goal;
    Vec w;
    Vec vel;
    Vec side;
    Vec axis;
    Vec p;
    Actor *target = view->followTarget;
    Actor *partner = view->partner;
    f32 catchUp;
    f32 dist;
    f32 spring;
    f32 speed;

    dist = view->goalDistance - view->distance;
    if (fabsf(dist) > 1e-07f) {
        view->distance += dt * (view->springStiffness * dist);
    }
    goal = view->eyeGoal;
    SubVec(&w, &view->camera.eye, &goal);
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    dist = NormalizeVec3(&w);
    if (dist > 1e-07f) {
        spring = view->springStiffness * (view->distance - dist) + view->springDamping * DotVec(&w, &vel) / dist;
        ScaleAddVec(&view->camera.eye, &w, spring * dt, &view->camera.eye);
    }
    if (view->duelOrbit) {
        SubVecXZ(&side, &target->pos, &partner->pos);
        NormalizeVec3(&side);
        CrossVec(&g_unitAxes[1], &side, &axis);
        NormalizeVec3(&axis);
        RotYToMtx44(rot.m, 3.1415927f * view->duelAngle / 180.0f);
        RotatePoint(&side, &axis, rot.m);
        ScaleAddVec(&p, &side, view->duelRadius, &partner->pos);
        p.y = (view->partner)->pos.y + view->duelHeight;
        view->eyeGoal = p;
        view->camera.eye = p;
    }
    LerpVec3(&goal, &target->pos, &partner->pos, view->duelBlend);
    goal.y += view->duelLift;
    SubVec(&w, &goal, &view->lookTarget);
    speed = kSceneViewCatchUpRate / 2.0f * NormalizeVec3(&w);
    catchUp = speed * dt;
    ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
    if (view->duelOrbit) {
        view->lookTarget = target->pos;
    }
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x8008319C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Calls SetSceneCameraLookAt with the view and the Y axis as up, where `scratch`
 * is a local, never-initialized 0xc-byte stack buffer. `unused1`/`unused2`/`v1`/
 * `v2` are never read in this function's body; the caller's own 6 floats
 * built into `v1`/`v2` are dead setup at this call site. Its one caller is
 * OpSetSceneViewLookAt (game/KeroNatives).
 */
void SetSceneViewLookAt(SceneView *view, s32 unused1, s32 unused2, Vec *v1, Vec *v2) {
    Vec target;

    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083198
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing.
 */
void UpdateSceneViewIdle16(SceneView *view, f32 dt) {
}

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Setter for g_cornerShot.unused4.
 */
void SetCornerShotField4(f32 value) {
    g_cornerShot.unused4 = value;
}

/**
 * @note Address: 0x80083178
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Setter for g_cornerShot.spread.
 */
void SetCornerShotSpread(f32 value) {
    g_cornerShot.spread = value;
}

/**
 * @note Address: 0x800830CC
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Sets `g_cornerShot.corner`: `corner == -1` picks a random value
 * in [0,4); `corner == -2` picks a random value in [4,8); `corner == -3` picks a
 * random value in [0,8); anything else stores `corner` directly (truncated
 * to a byte).
 */
void SetCornerShotCorner(s32 corner) {
    if (corner == -1) {
        g_cornerShot.corner = (MTRandomSmall() % 4);
    } else if (corner == -2) {
        g_cornerShot.corner = ((MTRandomSmall() % 4) + 4);
    } else if (corner == -3) {
        g_cornerShot.corner = (MTRandomSmall() % 8);
    } else {
        g_cornerShot.corner = corner;
    }
}

/**
 * @note Address: 0x800830A8
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Sets the corner shot's base to `actor`'s position.
 */
void SetCornerShotBase(Actor *actor) {
    g_cornerShot.base = actor->pos;
}

/**
 * @note Address: 0x80082ECC
 * @note Size: 0x1DC
 * @note Match: 100%
 *
 * Camera mode 11 (entry 11 of the status table): puts the eye at the corner
 * shot's base point, raised by its spread when the corner index is below 4
 * and moved out by the spread in x and z to the corner the index picks
 * (x+ z-, x+ z+, x- z-, x- z-), then eases the look target toward the
 * followed actor and re-aims the camera, Y axis up.
 */
void UpdateSceneViewCornerShot(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    Vec eye;
    Vec dir;
    Vec goal;
    f32 speed;
    f32 step;
    f32 spread;

    if (target != NULL) {
        spread = g_cornerShot.spread;
        eye = g_cornerShot.base;
        if (g_cornerShot.corner <= 3) {
            eye.y += spread;
        }
        switch (g_cornerShot.corner % 4) {
        case 0:
            eye.x += spread;
            eye.z -= spread;
            break;
        case 1:
            eye.x += spread;
            eye.z += spread;
            break;
        case 2:
            eye.x -= spread;
            eye.z -= spread;
            break;
        case 3:
            eye.x -= spread;
            eye.z -= spread;
            break;
        }
        view->camera.eye = eye;
        AddVec(&goal, &target->pos, &view->targetOffset);
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
