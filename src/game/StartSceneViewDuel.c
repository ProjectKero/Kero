#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/LerpVec3.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/StartSceneViewDuel.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"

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
