#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/LerpVec3.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewDuel.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/StartSceneViewDuel.h"
#include <dolphin/mtx.h>
#include "game/CosPoly.h"
#include "game/Scene.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/StartCameraBlendBetweenEyes.h"
#include "game/JitteredWaves.h"
#include "game/UpdateSceneViewShake.h"
#include "game/fn_80083E58.h"

/**
 * @note Address: 0x800831D0
 * @note Size: 0x370
 * @note Match: 99.52% (fuzzy)
 *
 * Camera mode 18 (entry 18 of the status table): a camera for two actors
 * facing each other. The follow distance eases toward unk33C, and the eye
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
    Actor *partner = (Actor *) view->partner;
    f32 catchUp;
    f32 dist;
    f32 spring;
    f32 speed;

    dist = view->unk33C - view->unk340;
    if (fabsf(dist) > lbl_8029E508) {
        view->unk340 = dt * (view->unk348 * dist) + view->unk340;
    }
    goal = view->eyeGoal;
    SubVec(&w, &view->camera.eye, &goal);
    vel.x = lbl_8029E50C;
    vel.y = lbl_8029E50C;
    vel.z = lbl_8029E50C;
    dist = NormalizeVec3(&w);
    if (dist > lbl_8029E508) {
        spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&w, &vel) / dist;
        ScaleAddVec(&view->camera.eye, &w, spring * dt, &view->camera.eye);
    }
    if (view->duelOrbit) {
        SubVecXZ(&side, &target->pos, &partner->pos);
        NormalizeVec3(&side);
        CrossVec(&g_unitAxes[1], &side, &axis);
        NormalizeVec3(&axis);
        RotYToMtx44(rot.m, lbl_8029E510 * view->duelAngle / lbl_8029E514);
        RotatePoint(&side, &axis, rot.m);
        ScaleAddVec(&p, &side, view->duelRadius, &partner->pos);
        p.y = ((Actor *) view->partner)->pos.y + view->duelHeight;
        view->eyeGoal = p;
        view->camera.eye = p;
    }
    LerpVec3(&goal, &target->pos, &partner->pos, view->duelBlend);
    goal.y = goal.y + view->duelLift;
    SubVec(&w, &goal, &view->lookTarget);
    speed = kSceneViewCatchUpRate * lbl_8029E518 * NormalizeVec3(&w);
    catchUp = speed * dt;
    ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
    if (view->duelOrbit) {
        view->lookTarget = target->pos;
    }
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083540
 * @note Size: 0x254
 * @note Match: 100.00% (fuzzy)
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
void StartSceneViewDuel(SceneView *view, Actor *target, Actor *partner, s32 keepView, f32 radius, f32 angle, f32 height, f32 lift, f32 blend) {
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
    RotYToMtx44(rot.m, lbl_8029E510 * angle / lbl_8029E514);
    RotatePoint(&side, &axis, rot.m);
    ScaleAddVec(&p, &side, radius, &partner->pos);
    p.y = partner->pos.y + height;
    view->eyeGoal = p;
    if (keepView == 0) {
        view->camera.eye = p;
        LerpVec3(&view->lookTarget, &target->pos, &partner->pos, blend);
    }
    view->unk348 = kSceneViewCatchUpRate;
    view->unk33C = lbl_8029E51C;
    SubVec(&delta, &view->camera.eye, &p);
    view->unk340 = ComputeDistance3D(&delta.x);
    view->lookTargetStart = view->camera.eye;
    view->duelRadius = radius;
    view->duelAngle = angle;
    view->duelHeight = height;
    view->duelLift = lift;
    view->duelBlend = blend;
}

/**
 * @note Address: 0x80083794
 * @note Size: 0x3BC
 * @note Match: 99.91% (fuzzy)
 *
 * Camera mode 15 (entry 15 of the status table): for `blendDuration`
 * seconds, an orbit camera like UpdateSceneViewOrbitFollow (with the pitch
 * unk334 used as is, and no octree push) around a point that moves from
 * `blendTo` to `blendFrom` along a quarter cosine. The look target eases
 * toward the midpoint of the followed actor and the partner at half the
 * usual catch-up rate.
 *
 * NonMatching: only the order of two paired loads inside the pull's inlined
 * ScaleAddVec differs from retail (as in UpdateSceneViewOrbitFollow).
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
            view->blendTime = view->blendTime + dt;
            LerpVec3(&mid, &view->blendTo, &view->blendFrom, CosPoly(1.5707964f * (view->blendTime / view->blendDuration)));
            SubVec(&w, &view->camera.eye, &mid);
            SubVec(&step, &view->lookTargetStart, &mid);
            ScaleVec(&step, &step, dt);
            dist = NormalizeVec3(&w);
            if (dist > lbl_8029E508) {
                dist = -view->unk340;
                if (fabsf(dist) > lbl_8029E508) {
                    view->unk340 = dt * (view->unk348 * dist) + view->unk340;
                }
                spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&w, &step) / dist;
                ScaleVec(&step, &w, spring * dt);
                SubVec(&w, &view->camera.eye, &mid);
                dist = ComputeDistance3D(&w.x);
                flat.x = w.x;
                flat.y = lbl_8029E50C;
                flat.z = w.z;
                if (NormalizeVec3(&flat) > lbl_8029E508) {
                    CrossVec(&g_unitAxes[1], &flat, &axis);
                    ScaleVec(&flat, &flat, dist);
                    AxisAngleToMtx44(rot.m, &axis, view->unk334);
                    RotatePoint(&flat, &flat, rot.m);
                    SubVec(&flat, &flat, &w);
                    pull = view->unk348 * NormalizeVec3(&flat);
                    ScaleAddVec(&step, &flat, pull * dt, &step);
                }
            }
            AddVecInPlace(&view->camera.eye, &step);
            view->lookTargetStart = mid;
            LerpVec3(&mid, &((Actor *) view->partner)->pos, &target->pos, lbl_8029E518);
            SubVec(&w, &mid, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&w);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}

/**
 * @note Address: 0x80083B50
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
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
    view->blendTime = lbl_8029E50C;
    view->blendDuration = duration;
    SetVec3(&view->camera.eye.x, view->blendFrom.x, view->blendFrom.y, view->blendFrom.z);
    SetupVec3AddPairedSingle(view, target, lbl_8029E50C, lbl_8029E50C, lbl_8029E50C);
    view->lookTargetStart = view->lookTarget;
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083CBC
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_80083CBC(void) {
}

/**
 * @note Address: 0x80083CC0
 * @note Size: 0x198
 * @note Match: 99.08% (fuzzy)
 *
 * Camera mode 12 (entry 12 of the status table): looks at the look target
 * from the fixed eye in unk350, moved along the camera's right and up axes
 * by triangle waves of the scene time (ten cycles per five seconds, phased
 * by the eye's own x and y) scaled by the two amplitudes and a fade. The
 * fade runs over `shakeDuration` seconds (up for a negative one, down for a
 * positive one; zero holds it at full) and the shake stops once
 * `shakeElapsed` has passed it.
 *
 * NonMatching: register numbering only (retail holds the duration and the
 * elapsed time in f3 and f2, here it is the other way round) and the order
 * of two paired loads inside the inlined ScaleAddVec.
 */
void UpdateSceneViewShake(SceneView *view, f32 dt) {
    Scene *scene = g_scene;
    Vec eye;
    f32 shakeRight;
    f32 shakeUp;
    f32 fade;

    eye = view->unk350;
    if (view->shakeElapsed < fabsf(view->shakeDuration)) {
        if (0.0f == view->shakeDuration) {
            fade = 1.0f;
        } else {
            view->shakeElapsed = view->shakeElapsed + dt;
            if (view->shakeDuration < 0.0) {
                fade = view->shakeElapsed / fabsf(view->shakeDuration);
            } else {
                fade = 1.0f - view->shakeElapsed / fabsf(view->shakeDuration);
            }
        }
        shakeRight = fade * (view->shakeRightAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->unk350.x, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.right, shakeRight, &eye);
        shakeUp = fade * (view->shakeUpAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->unk350.y, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.up, shakeUp, &eye);
    }
    SetSceneCameraLookAt(&view->camera, &eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083E58
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Initializes a widget's own fields: stores `b` (masked to a byte) at
 * +0x35c, copies `g_scene->activeView`'s own +0/+4/+8 words
 * (a real Vec3-shaped sub-field) into `a`'s own +0x350/+0x354/+0x358,
 * then stores `c`/`d`/`e` at +0x364/+0x368/+0x36c and a fixed .sdata2
 * constant at +0x370. Was previously unclaimed; confirmed 1 real
 * caller (game/ActorEventHandlerCluster_8002D488.c's
 * OpForwardSceneFieldValueAndVec3_1, passing
 * `g_scene->activeView` as `a` too - the copy source and
 * destination widget are the same real object at this call site, but
 * the function re-fetches the source independently rather than reading
 * `a` itself). Real struct/field names unconfirmed - kept as raw
 * offsets (`SceneView` is an opaque struct project-wide).
 */
void fn_80083E58(s32 a, s32 b, f32 c, f32 d, f32 e) {
    u8 *w = (u8 *) a;

    *(u8 *) (w + 0x35c) = (u8) b;

    {
        u8 *src;
        f32 constVal = lbl_8029E50C;
        src = (u8 *) g_scene->activeView;

        *(Vec *) (w + 0x350) = *(Vec *) (src + 0);

        *(f32 *) (w + 0x364) = c;
        *(f32 *) (w + 0x368) = d;
        *(f32 *) (w + 0x36c) = e;
        *(f32 *) (w + 0x370) = constVal;
    }
}
