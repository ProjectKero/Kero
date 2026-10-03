#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/InitActorVec6AndAngleFields.h"
#include "game/SetDirectionBasisLookAt.h"
#include "game/QuatMath.h"
#include "game/UnitAxes.h"
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/StartSceneViewFollow.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/MTRandom.h"
#include "game/OctreeCollision.h"
#include "game/RotatePoint.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/StartSceneViewRebound.h"
#include "game/GetSweepPathApexPoint.h"
#include "game/RewindActorSnapshot.h"
#include "game/BuildFacingBasisMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/fabsf.h"
#include "game/StartSceneViewReactionShot.h"
#include "game/Vec3NormalizeH.h"
#include "game/PlaceFollowViewEye.h"
#include "game/fn_800BD6A8.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/MotionSweep.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/CosPoly.h"
#include "game/SinPoly.h"
#include "game/StartArcChaseCamera.h"
#include "game/NormalizeVec3Into.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/StepSceneViewFrames.h"
#include "game/UpdateSceneViews.h"
#include "game/AlignedQuaternion.h"
#include "game/LerpVec3.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/UpdateSceneViewTransition.h"
#include "game/UpdateSceneViewSideLook.h"
#include "game/UpdateSceneViewLookAtTarget.h"
#include "game/UpdateSceneViewSideOrbit.h"
#include "game/UpdateSceneViewFacingUp.h"
#include "game/sweep_data/UpdateFollowSceneViewCamera.h"
#include "game/MathConstants.h"
#include "game/UpdateSceneViewChaseTarget.h"
#include "game/UpdateSceneViewSpringFollow.h"
#include "game/UpdateSceneViewOrbitFollow.h"
#include "game/Nop_800BEB88.h"
#include "game/Nop_800BE6B8.h"
#include "game/UpdateSceneViewPathFollow.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/UpdateSceneViewShake.h"
#include "game/Nop_80083CBC.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/Nop_80083198.h"
#include "game/UpdateSceneViewDuel.h"

extern const f32 kSceneViewEpsilon;
extern const f32 kSceneViewPitchEase;
extern const f32 kSceneViewPushbackShrink;
extern const f32 kSceneViewMinFollowDistance;
extern const f32 kSceneViewGoalSnapDistSq;
extern const f32 kSceneViewGoalCatchUp;
extern const f32 kSceneViewSpringMinDistance;
extern const f32 lbl_8029EE1C;
extern const f32 lbl_8029EE24;
extern const f32 lbl_8029EE28;
extern const f32 kNegativeThirtyDegreesInRadians;
extern const f32 kOnePointFive;
extern const f32 lbl_8029EE2C;
extern const f32 lbl_8029EE30;
extern const f32 lbl_8029EE38;
extern const f32 kGravityMagnitude;
extern const f32 lbl_8029EE40;
extern const f32 lbl_8029EE44;
extern const f32 lbl_8029EE48;
extern const f32 kZeroInitDefault;
extern const f32 kTwoPointFive;
extern const f32 kZeroPointFiveInitDefault;


/**
 * @note Address: 0x800BCB44
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * `vec3` (4th argument) is never read by this function's own body - it's
 * forwarded untouched straight into the SetDirectionBasisLookAt call below. Its real
 * value: this function's sole known caller, game/ActorEventHandlerCluster_80028138.c's
 * own OpInitActorVec6AndAngleFields, builds a 6-float local array and
 * passes its first 3 floats as `vec6` and its last 3 floats as `vec3`.
 *
 * Copies `vec6`'s own 3 words into `actor`'s own +0x350/+0x354/+0x358,
 * then self-copies `actor`'s own +0x0/+0x4/+0x8 into its own
 * +0x35c/+0x360/+0x364. Calls SetDirectionBasisLookAt(stack-local 0x30-byte buffer,
 * vec6, vec3, &g_unitAxes[1]), then Mtx33ToQuat(actor+0x380, that
 * stack-local buffer) and Mtx33ToQuat(actor+0x370, actor+0xc). Finally
 * sets actor's own +0x390=0.0f, +0x394=`angle`, +0x2f0=0xe, +0x2f1=0 -
 * the same large "actor init" struct game/fn_800BCBF8.c's own sibling
 * setter touches (a different +0x2f0 mode value, 0x11 there vs 0xe here).
 */
typedef struct Word2 {
    s32 lo, hi;
} Word2;


extern const f32 kOnePointFive;


extern const f32 kNegativeThirtyDegreesInRadians;


extern const f32 lbl_8029EE14;


extern const f32 lbl_8029EE18;              /* default height above the target */


extern const f32 lbl_8029EE1C;              /* -1.0f */


extern const f32 kThreePointEight;


extern const f32 kNegativeTenDegreesInRadians;






extern const f32 lbl_8029EE28; /* 1.0f */

/* The camera modes' per-frame updates, by SceneView::status. */
SceneViewUpdateFn g_sceneViewUpdaters[19] = {
    Nop_800BEB88,
    UpdateSceneViewOrbitFollow,
    Nop_800BE6B8,
    UpdateSceneViewSpringFollow,
    UpdateSceneViewChaseTarget,
    UpdateFollowSceneViewCamera,
    UpdateSceneViewPathFollow,
    UpdateSceneViewFacingUp,
    UpdateSceneViewSideOrbit,
    UpdateSceneViewLookAtTarget,
    UpdateSceneViewSideLook,
    UpdateSceneViewCornerShot,
    UpdateSceneViewShake,
    Nop_80083CBC,
    UpdateSceneViewTransition,
    UpdateSceneViewBlendOrbit,
    Nop_80083198,
    UpdateSceneViewOrbitFollow,
    UpdateSceneViewDuel,
};

void InitActorVec6AndAngleFields(void *actor, f32 *vec6, f32 angle, f32 *vec3) {
    u8 *a = (u8 *) actor;
    f32 *yAxis = &g_unitAxes->x;
    f32 stack[12];

    *(Word2 *) (a + 0x350) = *(Word2 *) vec6;
    yAxis += 3;
    *(s32 *) (a + 0x358) = *(s32 *) ((u8 *) vec6 + 8);

    *(Word2 *) (a + 0x35C) = *(Word2 *) a;
    *(s32 *) (a + 0x364) = *(s32 *) (a + 8);

    SetDirectionBasisLookAt((DirectionBasis *) stack, (Vec *) vec6, (Vec *) vec3, (Vec *) yAxis);
    Mtx33ToQuat((Quaternion *) (a + 0x380), *(Mtx33 *) stack);
    Mtx33ToQuat((Quaternion *) (a + 0x370), *(Mtx33 *) (a + 0xC));

    *(f32 *) (a + 0x390) = kZeroInitDefault;
    *(f32 *) (a + 0x394) = angle;
    a[0x2F0] = 0xE;
    a[0x2F1] = 0;
}

/**
 * @note Address: 0x800BCBF8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Init-style setter: +0x33c=kOnePointFive, +0x334=kNegativeThirtyDegreesInRadians,
 * +0x348=kTwoPointFive, +0x34c=kZeroPointFiveInitDefault, +0x300=arg1 (s32),
 * +0x2f4/+0x2fc=kZeroInitDefault, +0x2f8=kZeroPointFiveInitDefault,
 * +0x2f0=0x11 (u8/s8). Real struct/field names unconfirmed; no caller
 * found yet.
 */
void fn_800BCBF8(void *arg0, s32 arg1) {
    u8 *base = (u8 *) arg0;

    *(f32 *) (base + 0x33c) = kOnePointFive;
    *(f32 *) (base + 0x334) = kNegativeThirtyDegreesInRadians;
    *(f32 *) (base + 0x348) = kTwoPointFive;
    *(f32 *) (base + 0x34c) = kZeroPointFiveInitDefault;
    *(s32 *) (base + 0x300) = arg1;
    *(f32 *) (base + 0x2f4) = kZeroInitDefault;
    *(f32 *) (base + 0x2f8) = kZeroPointFiveInitDefault;
    *(f32 *) (base + 0x2fc) = kZeroInitDefault;
    *(s8 *) (base + 0x2f0) = 0x11;
}

/**
 * @note Address: 0x800BCC38
 * @note Size: 0x100
 *
 * Unless `view` is already following (status 1), points it at `target`:
 * the look target sits lbl_8029EE18 above the target's position, or on
 * it when `atTarget` is set. Also resets the follow tuning fields.
 */
void StartSceneViewFollow(SceneView *view, Actor *target, BOOL atTarget) {
    if (view->status == 1) {
        return;
    }
    view->unk340 = kTwoPointFive;
    view->unk344 = kTwoPointFive;
    view->unk33C = kTwoPointFive;
    view->unk334 = lbl_8029EE14;
    view->unk338 = lbl_8029EE14;
    view->unk348 = kTwoPointFive;
    view->unk34C = kZeroPointFiveInitDefault;
    if (!atTarget) {
        view->followTarget = target;
        view->targetOffset.x = kZeroInitDefault;
        view->targetOffset.y = lbl_8029EE18;
        view->targetOffset.z = kZeroInitDefault;
        AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
        view->lookTargetStart.x = view->lookTarget.x;
        view->lookTargetStart.y = view->lookTarget.y;
        view->lookTargetStart.z = view->lookTarget.z;
    } else {
        view->followTarget = target;
        view->targetOffset.x = kZeroInitDefault;
        view->targetOffset.y = kZeroInitDefault;
        view->targetOffset.z = kZeroInitDefault;
        AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
        view->lookTargetStart.x = view->lookTarget.x;
        view->lookTargetStart.y = view->lookTarget.y;
        view->lookTargetStart.z = view->lookTarget.z;
    }
    view->status = 1;
    view->lookTargetStart = view->lookTarget;
}

/**
 * @note Address: 0x800BCD38
 * @note Size: 0x238
 *
 * Starts scene view status 9 on `target`: the view follows it with no
 * offset, then the eye is put 1.5 units from it along a direction turned 30
 * degrees to a random side. That direction is the target's own motion
 * heading mirrored about the up axis when the sweep path gives one of at
 * least half a unit, else its stored direction reversed. The eye is lifted
 * above the ground there, the target saves a position snapshot and the
 * camera looks at it from there.
 */
void StartSceneViewRebound(SceneView *view, Actor *target) {
    AlignedMtx44 turn;
    Vec away;
    Vec heading;
    f32 dist; /* first the heading's height along up, then the ground height under the eye */

    view->followTarget = target;
    view->targetOffset.x = kZeroInitDefault;
    view->targetOffset.y = kZeroInitDefault;
    view->targetOffset.z = kZeroInitDefault;
    AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
    view->lookTargetStart.x = view->lookTarget.x;
    view->lookTargetStart.y = view->lookTarget.y;
    view->lookTargetStart.z = view->lookTarget.z;
    view->status = 9;

    if (GetSweepPathApexPoint(target, &heading) == 0
        || ComputeNormalizedDelta(&heading, &target->pos, &heading) < kZeroPointFiveInitDefault) {
        ScaleVec(&away, (Vec *) ((u8 *) target->extraData + 0xF8), lbl_8029EE1C);
    } else {
        dist = DotVec(&g_unitAxes[1], &heading);
        ScaleVec(&away, &g_unitAxes[1], kSceneViewMinFollowDistance * dist);
        SubVec(&away, &away, &heading);
    }

    RotYToMtx44(turn.m, (MTRandomSmall() & 1) ? lbl_8029EE24 : kNegativeThirtyDegreesInRadians);
    RotatePoint(&away, &away, turn.m);
    ScaleAddVec(&view->camera.eye, &away, kOnePointFive, &target->pos);
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, view, &dist) != 0) {
        if (view->camera.eye.y < lbl_8029EE28 + dist) {
            view->camera.eye.y = lbl_8029EE28 + dist;
        }
    }
    RewindActorSnapshot(target, 0x14);
    AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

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

/**
 * @note Address: 0x800BD57C
 * @note Size: 0x12C
 * @note Match: 99.47% (fuzzy)
 *
 * Places the eye of a view that follows an actor at `distance` from the
 * actor's position plus the view's target offset, in the direction given by
 * the two angles (RotXYToMtx44's third row) turned into the actor's own
 * frame (its three basis rows, which reuse the angles' matrix). Does nothing without a followed actor.
 *
 * NonMatching: register numbering only (f1/f2 swapped around the copy of the
 * direction and the zero padding).
 */
void PlaceFollowViewEye(SceneView *view, f32 yaw, f32 pitch, f32 distance) {
    Actor *actor = view->followTarget;
    AlignedMtx44 m;
    Vec dir;
    Vec center;

    if (actor != NULL) {
        RotXYToMtx44(m.m, pitch, yaw);
        dir.x = m.m[2][0];
        dir.y = m.m[2][1];
        dir.z = m.m[2][2];
        m.m[0][0] = actor->rot[0].x;
        m.m[0][1] = actor->rot[0].y;
        m.m[0][2] = actor->rot[0].z;
        m.m[0][3] = kZeroInitDefault;
        m.m[1][0] = actor->rot[1].x;
        m.m[1][1] = actor->rot[1].y;
        m.m[1][2] = actor->rot[1].z;
        m.m[1][3] = kZeroInitDefault;
        m.m[2][0] = actor->rot[2].x;
        m.m[2][1] = actor->rot[2].y;
        m.m[2][2] = actor->rot[2].z;
        m.m[2][3] = kZeroInitDefault;
        RotatePoint(&dir, &dir, m.m);
        AddVec(&center, &actor->pos, &view->targetOffset);
        ScaleAddVec(&view->camera.eye, &dir, distance, &center);
    }
}

/**
 * @note Address: 0x800BD6A8
 * @note Size: 0x94
 *
 * Given `ctx`'s own struct: computes a ballistic-style trajectory
 * offset using `ctx`'s own +0x368/+0x36c/+0x370/+0x374 fields (a
 * velocity/time/gravity-coefficient set) and 2 constant vectors at
 * +0x350/+0x354/+0x358 (base) and +0x35c/+0x360/+0x364 (velocity
 * direction): X/Z components use a plain `velDir*speedFactor + base`
 * form, while the Y component additionally folds in a
 * `-0.5*gravity*speedFactor^2` term (matching the classic ballistic
 * `p = v*t - 0.5*g*t^2` shape). Stores the result into `ctx`'s own
 * +0x328/+0x32c/+0x330, and copies `pos`'s own +0x54 position Vec
 * into `ctx`'s own +0x31c (a struct copy: two loads, then two stores). Real caller
 * confirmed (game/SetupAimTurnState.c, game/UpdateChampionAimPhase.c,
 * game/SetupStrokePlayAimTurnState.c). Hand-transcribed directly from disasm (real
 * Gekko paired-single SIMD with a deliberate stack-overwrite trick -
 * the 2nd word of a paired store is immediately overwritten by a
 * separate scalar store), not derived - real struct/field names
 * unconfirmed, kept as raw offsets.
 */
void fn_800BD6A8(register void *ctx, register void *pos) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6;
    register const f32 *pHalf = &kHalf;
    register const f32 *pGrav = &kGravityMagnitude;
    s32 stack[3];
    register s32 *pStack = stack;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       ps_0, 0(pHalf)
        lfs       ps_4, 0x368(ctx)
        lfs       ps_3, 0x374(ctx)
        fneg      ps_1, ps_0
        lfs       ps_2, 0(pGrav)
        fmuls     ps_6, ps_4, ps_3
        lfs       ps_0, 0x370(ctx)
        fmuls     ps_2, ps_2, ps_1
        lfs       ps_1, 0x36c(ctx)
        psq_l     ps_4, 0x35c(ctx), 0, 0
        fmuls     ps_5, ps_0, ps_6
        psq_l     ps_3, 0x350(ctx), 0, 0
        fmadds    ps_1, ps_2, ps_6, ps_1
        lfs       ps_0, 0x354(ctx)
        ps_madds0 ps_4, ps_4, ps_5, ps_3
        psq_l     ps_3, 0x364(ctx), 1, 0
        psq_l     ps_2, 0x358(ctx), 1, 0
        fmadds    ps_0, ps_6, ps_1, ps_0
        psq_st    ps_4, 0(pStack), 0, 0
        ps_madds0 ps_3, ps_3, ps_5, ps_2
        stfs      ps_0, 4(pStack)
        psq_st    ps_3, 8(pStack), 1, 0
    }
#endif // clang-format on

    *(s32 *) ((u8 *) ctx + 0x328) = stack[0];
    *(s32 *) ((u8 *) ctx + 0x32c) = stack[1];
    *(s32 *) ((u8 *) ctx + 0x330) = stack[2];

    *(Vec *) ((u8 *) ctx + 0x31c) = *(Vec *) ((u8 *) pos + 0x54);
}

/**
 * @note Address: 0x800BD73C
 * @note Size: 0x1F4
 * @note Match: 92.48% (fuzzy)
 *
 * Puts `view` on the chase of the arc in `sweep` (the shot record at
 * ctx+0x300): camera status 3. Unless `keepEye` is set it first moves the
 * eye goal to the launch point, turned about the heading-and-up axis by the
 * view's own angle, and resets the chase progress. Then it works out how long
 * the arc takes to reach its apex (apexStep / 120 s), how high it climbs, the
 * rise the eye needs to keep that apex in frame, and how far the eye is from
 * where the arc starts, and finally eases the view's blend back to 1.2.
 *
 * NonMatching: float register numbering (the inlined CrossVec and the arc
 * arithmetic) and the int-to-double bias constant living in another pool.
 */
void StartArcChaseCamera(SceneView *view, MotionSweep *sweep, s32 keepEye) {
    f32 apexTime;
    f32 launchDrop;
    f32 climb;
    f32 apexHeight;
    f32 launchSpeed;
    Vec v;
    Vec toEye;
    AlignedMtx44 turn;

    if (keepEye == 0) {
        CrossVec(&g_unitAxes[1], &sweep->anchor, &v);
        AxisAngleToMtx44(turn.m, &v, -view->unk334);
        ScaleVec(&v, &sweep->anchor, -view->unk33C);
        RotatePoint(&v, &v, turn.m);
        AddVecInPlace(&v, &sweep->origin);
        AddVec(&view->unk350, &view->targetOffset, &v);
        view->arcProgress = kZeroInitDefault;
        view->unk348 = lbl_8029EE40;
        view->unk34C = kZeroPointFiveInitDefault;
    }

    apexTime = lbl_8029EE44 * (f32) sweep->apexStep;
    launchDrop = sweep->speed * -SinPoly(sweep->angle);
    climb = (kGravityMagnitude * -kHalf) * sweep->gravityScale;
    climb = apexTime * climb + launchDrop;
    apexHeight = apexTime * climb + sweep->origin.y + kFloatOne;
    view->arcDir = sweep->anchor;
    view->arcApexTime = apexTime;
    view->arcRise = kGravityMagnitude * kHalf * apexTime + (apexHeight - view->unk350.y) / apexTime;

    launchSpeed = sweep->speed * CosPoly(sweep->angle);
    ScaleAddVec(&v, &sweep->anchor, launchSpeed, &sweep->origin);
    SubVec(&toEye, &view->unk350, &v);
    view->arcDistance = ComputeDistance3D(&toEye.x);
    view->unk348 = lbl_8029EE48;
    view->unk340 = kZeroInitDefault;
    view->unk33C = kZeroInitDefault;
    view->status = 3;
    view->unk2F1 = 0;
}

/**
 * @note Address: 0x800BD990
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Real 4-argument signature, confirmed via ground-truth disasm of both
 * this callee's own body AND every one of its 7 real call sites
 * project-wide (`find_bl_callers` against build/orig_main.dol):
 * 0x8000884C (UpdateChampionResultsTransitionPhase.c), 0x8000B028
 * (UpdateChampionAimPhase.c), 0x8008FF90 (UpdateStrokePlayTransitionPhase, not yet
 * decompiled), 0x80092368/0x80092990 (SetupStrokePlayAimTurnState.c, both call sites),
 * 0x80094CD4 (UpdateAttractModeTransitionPhase), 0x800969B8
 * (SetupAimTurnState.c).
 *
 * `marker` (r3) is the object being initialized - written at nearly
 * every offset below. `refPos` (r4) is only READ, at +0x0/+0x8 (its X/Z
 * only - Y is skipped). `dirVec` (r5) is never dereferenced directly by
 * this function; it's forwarded whole as NormalizeVec3Into's own input
 * (NormalizeVec3Into itself is confirmed r3=out/r4=in via its own disasm - a
 * Vec3-normalize-with-near-zero-guard). `height` (f1) is a plain scalar
 * float, stored straight into `marker`.
 *
 * Sets marker's own position-like Vec3 at +0x0/+0x4/+0x8 to
 * {refPos.x, height, refPos.z} - refPos's own Y is discarded and
 * replaced by the caller-supplied `height` scalar. Normalizes `dirVec`
 * into marker+0x18/+0x1c/+0x20 (NormalizeVec3Into). Derives a perpendicular
 * vector at marker+0xc/+0x10/+0x14 by rotating that normalized heading
 * through the fixed constant vector {0.0, -1.0, 0.0} via the same
 * cross-style paired-single blend already confirmed and shared as
 * GROUND_PROBE_TANGENT_ROTATE (include/game/GroundProbeAsm.h) elsewhere
 * in this codebase - kept as its own hand-transcribed instance here
 * (not the shared macro) since retail picked a different literal scratch
 * FPR trio (f3/f4/f5) at this one call site than every macro user seen
 * so far (which all use f0/f1/f2) - see `dont_macro_single_call_site`
 * project convention. Finally resets several far marker fields to fixed
 * defaults (+0x33c/+0x340=0.0, +0x348=2.5, +0x34c=0.5 - the exact same
 * named constants game/fn_800BCBF8.c's and fn_800BDA6C's own sibling
 * init-style setters already use at the same offsets, on what is
 * evidently the same marker/waypoint struct family) and a 2-byte
 * kind/flag pair at +0x2f0=2, +0x2f1=0.
 *
 * All Gekko paired-single math hand-transcribed as inline asm (m2c
 * cannot decode ps_* math) plus the surrounding constant loads/stores
 * that retail schedules interleaved with it, to reproduce -O4's exact
 * instruction ordering/register choices for this block. Plain C proved
 * unable to pin -O4's own chosen scratch FPR (f0, reused across all 3
 * ref-position/constant loads) or its real instruction interleaving
 * (`stfs height` lands physically between the two `ref` loads) - both
 * needed hand ordering/register control to close from an initial
 * partial match to this file's real TRUE 100%. The small-data constant
 * loads use bare `lfs fN, symbolName` (no explicit base register) so
 * MWCC emits the real R_PPC_EMB_SDA21 relocation with retail's own
 * placeholder base-register encoding (0, patched by the linker) -
 * writing `(r2)` explicitly compiles fine but bakes in the wrong
 * placeholder register bits, a real byte-level (not just relocation-type)
 * mismatch against retail.
 */
void SetupAimTrailMarker(void *marker, void *refPos, void *dirVec, f32 height) {
    register void *base = marker;
    register void *ref = refPos;

    ASM {
        lfs f0, 0x0(ref)
        stfs f0, 0x0(base)
    }
    *(f32 *) ((u8 *) base + 0x4) = height;
    ASM {
        lfs f0, 0x8(ref)
        stfs f0, 0x8(base)
    }

    NormalizeVec3Into((u8 *) base + 0x18, dirVec);

    ASM {
        lfs f2, kZeroInitDefault
        li r3, 2
        lfs f0, lbl_8029EE1C
        li r0, 0
        stfs f2, 0x24(base)
        lfs f1, kTwoPointFive
        stfs f0, 0x28(base)
        lfs f0, kZeroPointFiveInitDefault
        stfs f2, 0x2c(base)
        psq_l f4, 0x24(base), 0, 0
        lfs f30, 0x20(base)
        psq_l f5, 0x18(base), 0, 0
        ps_merge10 f3, f4, f4
        ps_mul f30, f4, f30
        lfs f31, 0x2c(base)
        ps_muls0 f4, f4, f5
        ps_msub f30, f5, f31, f30
        ps_msub f5, f5, f3, f4
        ps_merge11 f4, f30, f30
        ps_merge01 f5, f30, f5
        psq_st f4, 0xc(base), 1, 0
        ps_neg f5, f5
        psq_st f5, 0x10(base), 0, 0
        stfs f2, 0x340(base)
        stfs f2, 0x33c(base)
        stfs f1, 0x348(base)
        stfs f0, 0x34c(base)
        stb r3, 0x2f0(base)
        stb r0, 0x2f1(base)
    }
}

/**
 * @note Address: 0x800BDA6C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Init-style setter, same family as fn_800BCBF8 (game/fn_800BCBF8.c):
 * +0x300=0 (s32), +0x340/+0x344/+0x33c=kThreePointEight (shared register
 * across all 3 stores), +0x334/+0x338=kNegativeTenDegreesInRadians (shared
 * register), +0x348=kTwoPointFive (shared with fn_800BCBF8),
 * +0x34c=kZeroPointFiveInitDefault (shared with fn_800BCBF8), +0x2f1=0 (s8).
 * Real struct/field names unconfirmed.
 */
void fn_800BDA6C(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s32 *) (base + 0x300) = 0;
    *(f32 *) (base + 0x340) = kThreePointEight;
    *(f32 *) (base + 0x344) = kThreePointEight;
    *(f32 *) (base + 0x33c) = kThreePointEight;
    *(f32 *) (base + 0x334) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x338) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x348) = kTwoPointFive;
    *(f32 *) (base + 0x34c) = kZeroPointFiveInitDefault;
    *(s8 *) (base + 0x2f1) = 0;
}

/**
 * @note Address: 0x800BDAA8
 * @note Size: 0x1A8
 *
 * Places the view's camera behind its followed actor, looking along
 * `direction` tilted by the view's pitch (unk334), at the follow distance
 * (unk344, or 0.3 of unk33C when `zoomed`), and resets the look target to
 * the actor.
 */
void OrbitSceneViewCamera(SceneView *view, Vec *direction, BOOL zoomed) {
    Vec dir;
    Vec target;
    AlignedMtx44 rot;

    NormalizeVec3Into(&dir, &direction->x);
    CrossVec(&g_unitAxes[1], &dir, &target);
    AxisAngleToMtx44(rot.m, &target, -view->unk334);
    RotatePoint(&dir, &dir, rot.m);
    AddVec(&target, &view->followTarget->pos, &view->targetOffset);
    if (zoomed) {
        view->unk340 = 0.3f * view->unk33C;
    } else {
        view->unk340 = view->unk344;
    }
    ScaleAddVec(&view->camera.eye, &dir, -view->unk340, &target);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
    view->lookTargetStart = target;
    view->lookTarget = view->lookTargetStart;
    view->unk2F1 = 0;
}

/**
 * @note Address: 0x800BDC50
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Plain Vec3 write (`dst[0]=x; dst[1]=y; dst[2]=z;`) - the exact same body
 * shape as SetVecXYZ/game/SetVec3Fields.c (a separate, still-unrenamed
 * compile of the identical generic "set 3 floats" setter at a different
 * address). 13 real call sites project-wide, all via this function's own
 * already-correct real header (include/game/SetVec3.h) - 2 of them
 * (game/EndingState.c, game/SoundTestState.c) had their own stale local
 * `extern void *SetVec3(void *ctx, f32 a, f32 b, f32 c);` override predating
 * this decompile (wrong `void *` return, mis-typed `f32 *` as `void *`) -
 * fixed to use this real header instead.
 */
void SetVec3(f32 *dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

/**
 * @note Address: 0x800BDC60
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Stores `srcVec` into `actor`'s own `+0x300` pointer field and
 * `{f1,f2,f3}` into its own `+0x2F4/+0x2F8/+0x2FC` Vec3, then computes
 * `+0x304/+0x308/+0x30C` as that Vec3 plus `srcVec`'s own
 * `+0x38/+0x3C/+0x40` Vec3, and duplicates the result into
 * `+0x310/+0x314/+0x318`.
 */
void SetupVec3AddPairedSingle(void *actor, void *srcVec, f32 f1, f32 f2, f32 f3) {
    *(void **) ((u8 *) actor + 0x300) = srcVec;
    *(f32 *) ((u8 *) actor + 0x2F4) = f1;
    *(f32 *) ((u8 *) actor + 0x2F8) = f2;
    *(f32 *) ((u8 *) actor + 0x2FC) = f3;

    AddVec((Vec *) ((u8 *) actor + 0x304), (Vec *) ((u8 *) srcVec + 0x38), (Vec *) ((u8 *) actor + 0x2F4));

    *(f32 *) ((u8 *) actor + 0x310) = *(f32 *) ((u8 *) actor + 0x304);
    *(f32 *) ((u8 *) actor + 0x314) = *(f32 *) ((u8 *) actor + 0x308);
    *(f32 *) ((u8 *) actor + 0x318) = *(f32 *) ((u8 *) actor + 0x30C);
}

/**
 * @note Address: 0x800BDCAC
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Calls `ctx`'s own `+0x2F0` "type"-byte-selected handler (from the
 * shared 19-entry g_sceneViewUpdaters dispatch table) `a` times in a row,
 * passing `ctx` and the shared `0.033333335f` constant each time (not
 * the incoming `c` argument, which - like `b` - is never read). Sole
 * callers game/SetupLevelStateTurn.c/game/SetupBallisticPowerTurnState.c both pass `a=0x3C`.
 */
void StepSceneViewFrames(SceneView *view, s32 frames, void *unused, f32 unused2) {
    s32 i;

    for (i = 0; i < frames; i++) {
        g_sceneViewUpdaters[view->status](view, 0.033333335f);
    }
}

/**
 * @note Address: 0x800BDD28
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Iterates `scene`'s own 4 player-slot widget sub-records
 * (`+0x70`, stride 0x3A0 - the same layout game/InitScene.c's
 * own top comment establishes), dispatching each one's own `+0x2F0`
 * "type" byte through the shared g_sceneViewUpdaters table (same table game/
 * StepSceneViewFrames.c uses), passing the sub-record and a shared float from
 * `scene`'s own `+4` field (loaded once, reused for all 4 calls).
 */
void UpdateSceneViews(Scene *scene) {
    SceneView *view = scene->views;
    s32 i;

    for (i = 0; i < 4; i++) {
        g_sceneViewUpdaters[view->status](view, scene->frameDt);
        view++;
    }
}

/**
 * @note Address: 0x800BDDA4
 * @note Size: 0xF8
 *
 * Camera mode 14 (entry 14 of the status table): a transition. The view's
 * clock runs on by `dt`; its progress through the duration (1 once it is
 * over, when the status also goes back to 0) sets the eye between its
 * start and goal and the orientation between its start and goal rotations.
 * The rotation's matrix rows become the camera's right, up and forward
 * vectors.
 */
void UpdateSceneViewTransition(SceneView *view, f32 dt) {
    f32 progress;
    AlignedMtx44 mtx;
    AlignedQuaternion rot;

    view->transitionTime += dt;
    if (view->transitionTime >= view->transitionDuration) {
        progress = lbl_8029EE28;
        view->status = 0;
    } else {
        progress = view->transitionTime / view->transitionDuration;
    }
    LerpVec3(&view->camera.eye, &view->eyeStart, &view->unk350, progress);
    QuatSlerp((f32 *) &rot, (f32 *) &view->startRot, (f32 *) &view->goalRot, progress);
    QuatToMtx44(mtx.m, (f32 *) &rot);
    view->camera.right.x = mtx.m[0][0];
    view->camera.right.y = mtx.m[0][1];
    view->camera.right.z = mtx.m[0][2];
    view->camera.up.x = mtx.m[1][0];
    view->camera.up.y = mtx.m[1][1];
    view->camera.up.z = mtx.m[1][2];
    view->camera.forward.x = mtx.m[2][0];
    view->camera.forward.y = mtx.m[2][1];
    view->camera.forward.z = mtx.m[2][2];
}

/**
 * @note Address: 0x800BDE9C
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 10 (entry 10 of the status table): with a followed actor, the
 * look target is its position plus the view's target offset; the camera
 * looks at it from where it is, with the line of sight crossed with
 * `sideAxis` (and normalised) as its up vector.
 */
void UpdateSceneViewSideLook(SceneView *view, f32 dt) {
    Vec dir;

    if (view->followTarget != NULL) {
        AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
        SubVec(&dir, &view->lookTarget, &view->camera.eye);
        CrossVec(&dir, &view->sideAxis, &dir);
        NormalizeVec3(&dir);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &dir);
    }
}

/**
 * @note Address: 0x800BDF60
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * For a view following an actor: puts the look target at the actor's
 * position plus the view's target offset and re-aims the camera at it.
 */
void UpdateSceneViewLookAtTarget(SceneView *view, f32 dt) {
    if (view->followTarget != NULL) {
        AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}

/**
 * @note Address: 0x800BDFC0
 * @note Size: 0xC8
 * @note Match: 72% (fuzzy)
 *
 * Camera mode 8 (entry 8 of the status table): looks at the followed actor's
 * position plus the view's target offset from `sideDistance` along
 * `sideAxis` turned by the actor's level heading basis, Y axis up. Unlike
 * its neighbours it does not check that there is a followed actor.
 *
 * NonMatching: retail's AddVec/ScaleAddVec pair keeps the look point in
 * registers between the two (it stores it to the stack only afterwards);
 * AddVec + ScaleAddVec here store it and load it back.
 */
void UpdateSceneViewSideOrbit(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    AlignedMtx44 basis;
    Vec side;
    Vec look;

    BuildFacingBasisMtx44(basis.m, target);
    RotatePoint(&side, &view->sideAxis, basis.m);
    AddVec(&look, &target->pos, &view->targetOffset);
    ScaleAddVec(&view->camera.eye, &side, view->sideDistance, &look);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &look, &g_unitAxes[1]);
}

/**
 * @note Address: 0x800BE088
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 7 (entry 7 of the status table): puts the eye at the followed
 * actor's position plus the target offset, plus `sideAxis` scaled by the
 * `sideDistance`, then looks at the actor's position with a horizontal
 * up vector: the actor's second row when its facing is not nearly parallel
 * to the world up axis, its facing row otherwise.
 *
 * NonMatching only for the 0.9999999 literal, which lives in another
 * translation unit's .sdata2 pool in retail.
 */
void UpdateSceneViewFacingUp(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    Vec up;

    AddVec(&up, &target->pos, &view->targetOffset);
    ScaleAddVec(&view->camera.eye, &view->sideAxis, view->sideDistance, &up);

    if (fabsf(DotVec(&g_unitAxes[1], &target->rot[2])) > 0.9999999f) {
        up.x = target->rot[1].x;
        up.y = kZeroInitDefault;
        up.z = target->rot[1].z;
    } else {
        up.x = target->rot[2].x;
        up.y = kZeroInitDefault;
        up.z = target->rot[2].z;
    }
    NormalizeVec3(&up);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target->pos, &up);
}

/**
 * @note Address: 0x800BE17C
 * @note Size: 0x21C
 *
 * Camera mode 5 of the scene view (entry 5 of the status table): a camera
 * that keeps its eye still and turns to follow an actor. The goal is the
 * followed actor plus targetOffset. If the direction to it strays more
 * than 15 degrees from the Z axis, the goal is pulled back to exactly that
 * angle (rotating the Z axis about the axis perpendicular to the direction
 * to it, then scaling by the distance; only x and z are moved). The look
 * target then eases toward the goal at 5 units per second and the camera is
 * re-aimed at it, with the Y axis up.
 *
 * NonMatching: retail computes the first direction with paired-single
 * loads (single-element for the eye, hence the y quirk); the scalar
 * version here is behaviorally the same but compiles larger.
 */
void UpdateFollowSceneViewCamera(SceneView *view, f32 dt) {
    Actor *follow = view->followTarget;
    AlignedMtx44 rot;
    Vec dir;
    Vec goal;
    Vec axis;

    if (follow != NULL) {
        f32 dist;
        f32 speed;
        f32 step;

        AddVec(&goal, &follow->pos, &view->targetOffset);
        /* Retail loads the eye's x and z as single elements, so the y
         * component is measured from 1.0, not from the eye's height. */
        dir.x = goal.x - view->camera.eye.x;
        dir.y = goal.y - 1.0f;
        dir.z = goal.z - view->camera.eye.z;
        dist = NormalizeVec3(&dir);
        if (DotVec(&dir, &g_unitAxes[2]) < 0.9659258f) {
            CrossVec(&dir, &g_unitAxes[2], &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(rot.m, &axis, -DEG_TO_RAD(15.0f));
            RotatePoint(&axis, &g_unitAxes[2], rot.m);
            ScaleVec(&axis, &axis, dist);
            goal.x = axis.x + view->camera.eye.x;
            goal.z = axis.z + view->camera.eye.z;
        }
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}

/**
 * @note Address: 0x800BE398
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 4 (entry 4 of the status table): the same easing as mode 5
 * (UpdateFollowSceneViewCamera) without its angle limit. The goal is the
 * followed actor's position plus the view's target offset; the look target
 * moves toward it at five times the remaining distance per second, and the
 * camera, staying where it is, is re-aimed at it with the Y axis up.
 */
void UpdateSceneViewChaseTarget(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    f32 speed;
    f32 step;

    if (view->followTarget != NULL) {
        AddVec(&goal, &view->followTarget->pos, &view->targetOffset);
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}

/**
 * @note Address: 0x800BE478
 * @note Size: 0x240
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 3 (entry 3 of the status table): a spring between the eye and
 * eyeGoal. When the eye is farther than a hair from the goal, it moves
 * along the line to the goal by
 * `(unk348 * (unk340 - distance) + unk34C * (approach speed / distance)) * dt`
 * of that line's unit vector, where the approach speed is the goal's own
 * movement since last step (lookTargetStart is the previous goal) projected
 * on the line, times dt. The step is pushed out of the level's octree (a
 * push sets bit 0 of unk2F1, no push clears it) before it is applied.
 * lookTargetStart then takes the goal, and the look target eases toward
 * lookGoal like mode 4 and the camera is re-aimed at it, Y axis up.
 */
void UpdateSceneViewSpringFollow(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    Vec step;
    f32 dist;
    f32 spring;
    f32 stepScale;
    f32 speed;
    f32 catchUp;

    if (view->followTarget != NULL) {
        goal = view->eyeGoal;
        SubVec(&dir, &view->camera.eye, &goal);
        SubVec(&step, &view->lookTargetStart, &goal);
        ScaleVec(&step, &step, dt);
        dist = NormalizeVec3(&dir);
        if (dist > kSceneViewSpringMinDistance) {
            spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&dir, &step) / dist;
            stepScale = spring * dt;
            ScaleVec(&step, &dir, stepScale);
            if (g_scene->field0x1C != NULL) {
                if (PushSphereOutOfOctree(g_scene->field0x1C, &view->camera.eye, &step, &dir, kZeroPointFiveInitDefault)) {
                    view->unk2F1 |= 1;
                    AddVecInPlace(&step, &dir);
                } else {
                    view->unk2F1 &= ~1;
                }
            }
            AddVecInPlace(&view->camera.eye, &step);
        }
        view->lookTargetStart = goal;
        SubVec(&dir, &view->lookGoal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        catchUp = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, catchUp, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}

/**
 * @note Address: 0x800BE6B8
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_800BE6B8(SceneView *view, f32 dt) {
}

/**
 * @note Address: 0x800BE6BC
 * @note Size: 0x4CC
 * @note Match: 99.93% (fuzzy)
 *
 * Camera modes 1 and 17 (entries 1 and 17 of the status table): an orbit
 * camera behind the followed actor. Each step it
 *  - eases the pitch in unk338 toward the goal pitch in unk334 (a sixteenth
 *    of the way per step), and the follow distance in unk340 toward unk33C
 *    (or, while bit 0 of unk2F1 says the last step was pushed by geometry,
 *    lets it shrink by 0.1 down to 2);
 *  - builds the eye's step from the spring on its distance to the actor
 *    (as in UpdateSceneViewSpringFollow) plus a pull toward the point on the
 *    orbit at the current heading, tilted by the pitch;
 *  - while bit 1 of unk2F1 is set, also closes a quarter of the way to
 *    eyeGoal (clearing the bit once it is within 0.1);
 *  - pushes the step out of the octree, moves the eye, eases the look
 *    target toward the actor and re-aims the camera, Y axis up.
 *
 * NonMatching: only the order of two paired loads inside the pull's inlined
 * ScaleAddVec differs from retail.
 */
void UpdateSceneViewOrbitFollow(SceneView *view, f32 dt) {
    AlignedMtx44 rot;
    Vec w;
    Vec target;
    Vec step;
    Vec flat;
    Vec axis;
    Actor *actor = view->followTarget;
    f32 pullScale;
    f32 goalScale;
    f32 catchUp;
    f32 dist;
    f32 pitch;
    f32 eased;
    f32 spring;
    f32 speed;
    f32 pull;

    if (actor != NULL) {
        pitch = view->unk334;
        eased = view->unk338;
        dist = pitch - eased;
        if (fabsf(dist) > kSceneViewEpsilon) {
            pitch = dist * kSceneViewPitchEase + eased;
            view->unk338 = pitch;
        }
        AddVec(&target, &actor->pos, &view->targetOffset);
        if (view->unk2F1 & 1) {
            if (view->unk340 > kSceneViewMinFollowDistance) {
                view->unk340 = view->unk340 - kSceneViewPushbackShrink;
            }
        } else {
            eased = view->unk33C;
            dist = eased - view->unk340;
            if (fabsf(dist) > kSceneViewEpsilon) {
                view->unk340 = dt * (view->unk348 * dist) + view->unk340;
            }
            view->unk344 = view->unk340;
        }
        SubVec(&w, &view->camera.eye, &target);
        SubVec(&step, &view->lookTargetStart, &target);
        ScaleVec(&step, &step, dt);
        dist = NormalizeVec3(&w);
        spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&w, &step) / dist;
        ScaleVec(&step, &w, spring * dt);
        SubVec(&w, &view->camera.eye, &target);
        dist = ComputeDistance3D(&w.x);
        flat.x = w.x;
        flat.y = kZeroInitDefault;
        flat.z = w.z;
        if (NormalizeVec3(&flat) > kSceneViewEpsilon) {
            CrossVec(&g_unitAxes[1], &flat, &axis);
            ScaleVec(&flat, &flat, dist);
            AxisAngleToMtx44(rot.m, &axis, pitch);
            RotatePoint(&flat, &flat, rot.m);
            SubVec(&flat, &flat, &w);
            pull = view->unk348 * NormalizeVec3(&flat);
            pullScale = pull * dt;
            ScaleAddVec(&step, &flat, pullScale, &step);
        }
        if (view->unk2F1 & 2) {
            SubVec(&w, &view->eyeGoal, &view->camera.eye);
            if (DotVec(&w, &w) < kSceneViewGoalSnapDistSq) {
                view->unk2F1 &= ~2;
            }
            goalScale = kSceneViewGoalCatchUp;
            ScaleAddVec(&step, &w, goalScale, &step);
        }
        if (g_scene->field0x1C != NULL) {
            if (PushSphereOutOfOctree(g_scene->field0x1C, &view->camera.eye, &step, &w, kZeroPointFiveInitDefault)) {
                view->unk2F1 |= 1;
                AddVecInPlace(&step, &w);
            } else {
                view->unk2F1 &= ~1;
            }
        }
        AddVecInPlace(&view->camera.eye, &step);
        SubVec(&w, &target, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&w);
        catchUp = speed * dt;
        ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        view->lookTargetStart = target;
    }
}
