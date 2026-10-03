#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildFacingBasisMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/MTRandom.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/SharedConstants.h"
#include "game/StartSceneViewReactionShot.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"

/* Status 8 over the followed actor: the eye sits kSceneViewMinFollowDistance
 * from it along the direction (x, y, z), turned to the actor's heading, and
 * looks at it. */
static inline void FollowActorFromBehind(SceneView *view, f32 x, f32 y, f32 z) {
    Actor *target;
    AlignedMtx44 basis;
    Vec dir;
    Vec anchor;

    view->sideAxis.x = x;
    view->sideAxis.y = y;
    view->sideAxis.z = z;
    NormalizeVec3(&view->sideAxis);
    view->sideDistance = kSceneViewMinFollowDistance;
    target = view->followTarget;
    BuildFacingBasisMtx44(basis.m, target);
    RotatePoint(&dir, &view->sideAxis, basis.m);
    AddVec(&anchor, &target->pos, &view->targetOffset);
    ScaleAddVec(&view->camera.eye, &dir, view->sideDistance, &anchor);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target->pos, &g_unitAxes[1]);
}

/**
 * @note Address: 0x800BCF70
 * @note Size: 0x60C
 *
 * Starts one of the camera shots that follow a reaction (attract mode's and
 * stroke play's flight reactions, a hit that sends `target` flying): the view
 * follows `target` with no offset and `shot` picks the framing, random from 1
 * to 8 for -1. 0 and 1 are status 7, the eye straight above the target's
 * position along the world up axis, looking down with the up vector from the
 * target's heading (or its side, when it is facing up). 2 is status 8 from
 * the target's side, behind and above, to the left or the right at random;
 * 4, 5 and 6 are status 8 from above and in front, above and behind, and from
 * below and behind. 3 is status 9, the eye put at `pos` plus an offset turned
 * by the target's node matrix. 7 is status 10, the eye at `pos` plus an offset
 * turned by the target's heading, with the heading's side as the side axis.
 * The last two keep the look target on the target if there is one.
 *
 * The code matches, but the unit is NonMatching: the switch's jump table
 * (0x8025010C, in sweep_data_8024B138_2) starts on a 4-byte boundary, so it
 * shared a .data section with the data before it in retail; MWCC 8-aligns a
 * file's .data, and alone it links 4 bytes late.
 */
void StartSceneViewReactionShot(SceneView *view, Actor *target, Vec *pos, s32 shot) {
    Vec nodeDir;
    Vec facingDir;
    Vec anchor;

    if (shot == -1) {
        shot = (MTRandomSmall() & 7) + 1;
    }
    view->followTarget = target;
    view->targetOffset.x = kZeroInitDefault;
    view->targetOffset.y = kZeroInitDefault;
    view->targetOffset.z = kZeroInitDefault;
    AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
    view->lookTargetStart.x = view->lookTarget.x;
    view->lookTargetStart.y = view->lookTarget.y;
    view->lookTargetStart.z = view->lookTarget.z;
    view->shot = shot;
    switch (shot) {
    case 0:
    case 1:
    default: {
        Actor *follow;

        view->status = 7;
        view->sideAxis.x = kZeroInitDefault;
        view->sideAxis.y = lbl_8029EE28;
        view->sideAxis.z = kZeroInitDefault;
        view->sideDistance = lbl_8029EE28;
        follow = view->followTarget;
        AddVec(&anchor, &follow->pos, &view->targetOffset);
        ScaleAddVec(&view->camera.eye, &view->sideAxis, view->sideDistance, &anchor);
        if (fabsf(DotVec(&g_unitAxes[1], &follow->rot[2])) > lbl_8029EE2C) {
            anchor.x = follow->rot[1].x;
            anchor.y = kZeroInitDefault;
            anchor.z = follow->rot[1].z;
        } else {
            anchor.x = follow->rot[2].x;
            anchor.y = kZeroInitDefault;
            anchor.z = follow->rot[2].z;
        }
        NormalizeVec3(&anchor);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &follow->pos, &anchor);
        break;
    }
    case 2:
        view->status = 8;
        FollowActorFromBehind(view, (MTRandomSmall() & 1) ? lbl_8029EE1C : lbl_8029EE28, lbl_8029EE30,
                              kSceneViewGoalCatchUp);
        break;
    case 3: {
        AlignedMtx44 nodeMtx;

        view->status = 9;
        BuildNodeLocalToWorldMtx(nodeMtx.m, target);
        nodeDir.x = (MTRandomSmall() & 1) ? lbl_8029EE1C : lbl_8029EE28;
        nodeDir.y = lbl_8029EE30;
        nodeDir.z = lbl_8029EE28;
        NormalizeVec3(&nodeDir);
        RotatePoint(&nodeDir, &nodeDir, nodeMtx.m);
        ScaleAddVec(&view->camera.eye, &nodeDir, kSceneViewMinFollowDistance, pos);
        if (view->followTarget != NULL) {
            AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
        break;
    }
    case 4:
        view->status = 8;
        FollowActorFromBehind(view, kZeroInitDefault, kZeroPointFiveInitDefault, lbl_8029EE28);
        break;
    case 5:
        view->status = 8;
        FollowActorFromBehind(view, kZeroInitDefault, kZeroPointFiveInitDefault, lbl_8029EE1C);
        break;
    case 6:
        view->status = 8;
        FollowActorFromBehind(view, kZeroInitDefault, lbl_8029EE1C, lbl_8029EE38);
        break;
    case 7: {
        AlignedMtx44 basis;

        view->status = 10;
        BuildFacingBasisMtx44(basis.m, target);
        facingDir.x = kZeroInitDefault;
        facingDir.y = lbl_8029EE1C;
        facingDir.z = lbl_8029EE38;
        NormalizeVec3(&facingDir);
        RotatePoint(&facingDir, &facingDir, basis.m);
        ScaleAddVec(&view->camera.eye, &facingDir, kSceneViewMinFollowDistance, pos);
        view->sideAxis = *(Vec *) basis.m[0];
        if (view->followTarget != NULL) {
            AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
        break;
    }
    }
}
