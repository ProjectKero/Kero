#include <dolphin/types.h>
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

extern const f32 lbl_8029E508; /* 1e-7 */
extern const f32 lbl_8029E50C; /* 0.0f */
extern const f32 lbl_8029E510; /* pi */
extern const f32 lbl_8029E514; /* 180.0f */
extern const f32 lbl_8029E518; /* 0.5f */

/**
 * @note Address: 0x800831D0
 * @note Size: 0x370
 * @note Match: 99.5% (fuzzy)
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
