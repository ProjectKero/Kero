#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/CameraPathExtra.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewPathFollow.h"
#include "game/Vec3NormalizeH.h"
#include <dolphin/mtx.h>
#include <stdlib.h>
#include "game/RenderSlotAnim.h"
#include "game/HitComboTarget.h"
#include "game/TickActorCode0D.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorStateContext.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/GetAttachPointPositions.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/MTRandomFloat.h"
#include "game/ResolvedCourseHandle.h"
#include "game/RandomSign.h"
#include "game/RotatePoint.h"
#include "game/SplineCarrierContext.h"
#include "game/StartActorEvent.h"
#include "game/StartWalkerLaunch.h"
#include "game/fabsf.h"
#include "game/SplineCarrier.h"
#include "game/FireActorMovementEvent.h"
#include "game/BuildBasisFromDirection.h"
#include "game/RenderSlotExtraData.h"
#include "game/MTRandom.h"
#include "game/AppendActorExtraDataFields.h"


#include "game/AppendActorCode0DSecondPathPoint.h"


#include "game/AppendActorCode0DPathPoint.h"
#include "game/ActorCode.h"
#include "game/ActorCode13ExtraData.h"
#include "game/AllocActor.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/InitActorCode0D.h"
#include "game/TurnBasisToward.h"






typedef struct {
    s32 value;
} IntElem;



/**
 * @note Address: 0x8004838C
 * @note Size: 0x310
 * @note Match: 96.86% (fuzzy)
 *
 * Camera mode 6 (entry 6 of the status table): the followed actor's +8 is
 * a path actor (see CameraPathExtra). While its segment is below its point
 * count, the time along the path (its own time plus one) is wrapped around
 * the loop and turned into a spline position (whole segments plus the
 * fraction through the current one), which becomes eyeGoal. The eye is
 * pulled along its line to it by the spring on its distance (as in
 * UpdateSceneViewSpringFollow), put on eyeGoal plus the target offset, and
 * the look target eases toward the path actor's look-at actor's position plus
 * the offset. A segment below zero skips the wrap and leaves the position
 * unset, so retail evaluates the spline at whatever the float register
 * held, the frame time.
 *
 * NonMatching: register numbering of the wrap loop's temporaries, and where
 * the offset of the loop time is computed.
 */
void UpdateSceneViewPathFollow(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    Vec step;
    Vec spot;
    Vec toLook;
    Vec look;
    f32 catchUp;
    f32 t;
    f32 u;
    f32 dist;
    f32 spring;
    f32 speed;
    CameraPathExtra *path;
    s8 i;
    u8 count;

    if (view->followTarget != NULL) {
        path = (CameraPathExtra *) ((Actor *) view->followTarget->unk08)->extraData;
        i = path->segment;
        if (path->count > i) {
            t = 1.0f + path->time;
            count = path->count;
            if (i >= 0) {
                while (t > path->keyTimes[i]) {
                    i++;
                    if (i >= count) {
                        t -= path->keyTimes[count - 1];
                        i = 0;
                    }
                }
                if (i == 0) {
                    u = t / path->keyTimes[0];
                } else {
                    u = (t - path->keyTimes[i - 1]) / (path->keyTimes[i] - path->keyTimes[i - 1]);
                }
                u = u + (f32) i;
            }
            EvaluateLoopingCatmullRomSpline(count, path->points, &spot, u);
            view->eyeGoal = spot;
            goal = view->eyeGoal;
            SubVec(&dir, &view->camera.eye, &goal);
            SubVec(&step, &view->lookTargetStart, &goal);
            ScaleVec(&step, &step, dt);
            dist = NormalizeVec3(&dir);
            if (dist > 1e-07f) {
                spring = view->springStiffness * (view->distance - dist) + view->springDamping * DotVec(&dir, &step) / dist;
                ScaleAddVec(&view->camera.eye, &dir, spring * dt, &view->camera.eye);
            }
            view->camera.eye = view->eyeGoal;
            AddVecInPlace(&view->camera.eye, &view->targetOffset);
            view->lookTargetStart = goal;
            AddVec(&look, &((CameraPathExtra *) ((Actor *) view->followTarget->unk08)->extraData)->lookAt->pos, &view->targetOffset);
            SubVec(&toLook, &look, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&toLook);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &toLook, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}

/**
 * @note Address: 0x8004869C
 * @note Size: 0x454
 * @note Match: 94.79% (fuzzy)
 *
 * Tick callback of a code 0x0D actor, a gadget that carries an actor along a
 * looping spline; its extra data is the SplineCarrierContext the state
 * handlers below work on. The carrier actor's animation clock is advanced
 * first. The state byte picks the handler: 0 UpdateSplineCarrierCatchState;
 * 1 sets 0x50000000 on the carrier's owner flags, switches it to animation 1
 * and goes to 2; 2 UpdateSplineCarrierWaitState, then (if that ends its state) 3
 * UpdateSplineCarrierRideState, then (if that ends) 5 UpdateSplineCarrierState;
 * 6 moves the carrier back along the spline (two control points short of the
 * end), and on reaching the start lets go of the rider, resets the spline,
 * switches back to animation 0, runs event 0xA and goes to 0. While it holds a
 * rider, each of its `parts` that is closer to the rider than 0.5f
 * plus its own scaled radius hits it (HitComboTarget). The carrier's position is
 * kept as `prevPos`.
 *
 * NonMatching: the same loop-setup placement as the carrier states, a different callee-saved register split (retail keeps the tick in r29 and the owner in r28), the retail jump table and the shared-pool conversion constant.
 */
void TickActorCode0D(Scene *scene, Actor *actor) {
    SplineCarrierContext *ctx = actor->extraData;
    OwnerStateExtraData *owner = ctx->carrier->extraData;
    f32 t;
    f32 time;
    s32 wrapped;
    u32 count;
    s32 i;
    Vec spline;
    Vec diff;
    Vec delta;
    Vec *rot;

    AdvanceAnimTimerAndEvaluate(ctx->carrier, scene->frameDt);
    switch (ctx->state) {
    case 0:
        UpdateSplineCarrierCatchState(scene, actor, ctx, owner);
        break;
    case 1:
        owner->flags |= 0x50000000;
        SwitchAnimChannel(ctx->carrier, 1);
        ctx->state = 2;
        break;
    case 2:
        if (UpdateSplineCarrierWaitState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case 3:
        if (UpdateSplineCarrierRideState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case 5:
        UpdateSplineCarrierState(scene, actor, ctx, owner);
        break;
    case 6:
        wrapped = 0;
        ctx->time = ctx->time + scene->frameDt;
        time = ctx->time;
        count = ctx->countA - 2;
        if (ctx->segment >= 0) {
            while (time > ctx->splineA.knots[ctx->segment + 1]) {
                ctx->segment = ctx->segment + 1;
                if (ctx->segment >= count) {
                    ctx->segment = 0;
                    wrapped = 1;
                    time -= ctx->splineA.knots[count];
                }
            }
            if (ctx->segment == 0) {
                t = time / ctx->splineA.knots[1];
            } else {
                t = (time - ctx->splineA.knots[ctx->segment]) / (ctx->splineA.knots[ctx->segment + 1] - ctx->splineA.knots[ctx->segment]);
            }
            t = t + (f32) ctx->segment;
        }
        if (wrapped) {
            ctx->rider = NULL;
            ctx->time = 0.0f;
            ctx->segment = 0;
            SwitchAnimChannel(ctx->carrier, 0);
            ctx->state = 0;
            if (ctx->carrier->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, ctx->carrier->unk18, ctx->carrier, 0xA);
            }
            ctx->eventTimer = 0.0f;
        } else {
            EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
            ctx->carrier->pos.x = spline.x;
            ctx->carrier->pos.y = spline.y;
            ctx->carrier->pos.z = spline.z;
            rot = ctx->carrier->rot;
            SubVec(&delta, &spline, &ctx->prevPos);
            if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
                SubVec(&rot[2], &spline, &ctx->prevPos);
                NormalizeVec3(&rot[2]);
                CrossVec(&g_unitAxes[1], &rot[2], &rot[0]);
                NormalizeVec3(&rot[0]);
                CrossVec(&rot[2], &rot[0], &rot[1]);
                NormalizeVec3(&rot[1]);
            }
        }
        break;
    }
    if (ctx->rider != NULL) {
        f32 reach = 0.5f;

        for (i = 0; i < ctx->partCount; i++) {
            Actor *part = ctx->parts[i];
            f32 radius = part->extentMax.z * part->scale.x;

            SubVec(&diff, &ctx->rider->pos, &part->pos);
            if (ComputeDistance3D(&diff.x) < reach + radius) {
                HitComboTarget(part, ctx->rider, &part->pos);
            }
        }
    }
    ctx->prevPos = ctx->carrier->pos;
}

/**
 * @note Address: 0x80048AF0
 * @note Size: 0x504
 *
 * A state handler (returns 1 when the state is over) of a gadget that carries
 * an actor along a looping spline. It advances the spline time; when the
 * owner sets 0x80000000 it hands back the flag and ends in state 6. Once the
 * owner's timer passes 0x28A ticks it launches the rider (flag 2) at a speed
 * spread randomly either side of 2.0f, keys the voice off and plays a
 * sound. While still carrying, the rider is put on the gadget's attach points
 * and its basis follows them. The time is then turned into a position on the
 * spline (the segment index counts up as the knots are passed and wraps at
 * the loop length), the carrier is moved there, and its basis is turned to
 * face along the move once that is long enough. Returns 0.
 *
 * NonMatching: the (f32) int conversion constant lives in the unit's shared pool (@324), and retail lays the loop's invariant setup (count * 4 + 0xB8, the zero for the wrapped segment) after the function's last block instead of before the loop.
 */
s32 UpdateSplineCarrierState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    f32 t;
    f32 time;
    s32 count;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;
    Vec *rot;

    ctx->time = ctx->time + scene->frameDt;
    if (owner->flags & 0x80000000) {
        owner->flags &= ~0x40000000;
        owner->unkC0 = 2;
        ctx->state = 6;
        return 1;
    }
    if (owner->timer > 0x28A && (ctx->flags & 2)) {
        f32 sign;
        f32 speed = 2.0f;

        ctx->flags &= ~2;
        sign = (f32) RandomSign();
        speed = 0.5f * MTRandomFloat() * sign + speed;
        StartWalkerLaunch(ctx->rider, &ctx->carrier->rot[2], speed, -1.0f);
        if (ctx->voice != SND_ID_ERROR) {
            KeyOffSfxVoice(ctx->voice);
        }
        PlaySfxAtPositionB(0x154, &ctx->rider->pos, 50.0f);
        if (ctx->carrier->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, ctx->carrier->unk18, ctx->carrier, 9);
        }
    }
    if (ctx->flags & 2) {
        Actor *rider = ctx->rider;

        GetAttachPointPositions(ctx->carrier, 3, g_actorCode0DAttachPoints, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, 0.5f, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], -0.05f, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], -0.04f, &rider->pos);
    }
    time = ctx->time;
    count = ctx->countA;
    if (ctx->segment >= 0) {
        while (time > ctx->splineA.knots[ctx->segment + 1]) {
            ctx->segment = ctx->segment + 1;
            if (ctx->segment >= count) {
                ctx->segment = 0;
                time -= ctx->splineA.knots[count];
            }
        }
        if (ctx->segment == 0) {
            t = time / ctx->splineA.knots[1];
        } else {
            t = (time - ctx->splineA.knots[ctx->segment]) / (ctx->splineA.knots[ctx->segment + 1] - ctx->splineA.knots[ctx->segment]);
        }
        t = t + (f32) ctx->segment;
    }
    EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
    ctx->carrier->pos.x = spline.x;
    ctx->carrier->pos.y = spline.y;
    ctx->carrier->pos.z = spline.z;
    rot = ctx->carrier->rot;
    SubVec(&delta, &spline, &ctx->prevPos);
    if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
        SubVec(&rot[2], &spline, &ctx->prevPos);
        NormalizeVec3(&rot[2]);
        CrossVec(&g_unitAxes[1], &rot[2], &rot[0]);
        NormalizeVec3(&rot[0]);
        CrossVec(&rot[2], &rot[0], &rot[1]);
        NormalizeVec3(&rot[1]);
    }
    return 0;
}

/**
 * @note Address: 0x80048FF4
 * @note Size: 0x4B0
 *
 * The other state handler of the spline carrier: while it has a rider and
 * the course has a hazard event slot, it counts 2.0f seconds at a time
 * toward that event (run with the value 4). Past the segment after which the
 * ride is over (`lastSegment`) it switches the carrier to animation 3, gives
 * the owner 1.0f and ends in state 5. Otherwise the spline time is
 * turned into a position as in UpdateSplineCarrierState, the carrier is moved
 * there and turned along the move, and the rider (flag 2) is put on the
 * carrier's attach points. Returns 0.
 *
 * NonMatching: same loop-setup placement and shared-pool conversion constant as UpdateSplineCarrierState, and the carrier's facing is addressed through a pointer in retail.
 */
s32 UpdateSplineCarrierRideState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    Actor *rider = ctx->rider;
    Actor *carrier = ctx->carrier;
    Vec *facing;
    f32 t;
    f32 time;
    s32 count;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;

    ctx->time = ctx->time + scene->frameDt;
    if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
        ctx->eventTimer = ctx->eventTimer + scene->frameDt;
        if (ctx->eventTimer >= 2.0f) {
            StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 4, 0);
            ctx->eventTimer = ctx->eventTimer - 2.0f;
        }
    }
    time = ctx->time;
    count = ctx->countA;
    if (ctx->segment >= 0) {
        while (time > ctx->splineA.knots[ctx->segment + 1]) {
            ctx->segment = ctx->segment + 1;
            if (ctx->segment >= count) {
                ctx->segment = 0;
                time -= ctx->splineA.knots[count];
            }
        }
        if (ctx->segment == 0) {
            t = time / ctx->splineA.knots[1];
        } else {
            t = (time - ctx->splineA.knots[ctx->segment]) / (ctx->splineA.knots[ctx->segment + 1] - ctx->splineA.knots[ctx->segment]);
        }
        t = t + (f32) ctx->segment;
    }
    if (ctx->segment > ctx->lastSegment) {
        SwitchAnimChannel(ctx->carrier, 3);
        owner->unkC4 = 1.0f;
        owner->flags |= 0x40000000;
        ctx->state = 5;
        return 1;
    }
    EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
    carrier->pos.x = spline.x;
    carrier->pos.y = spline.y;
    carrier->pos.z = spline.z;
    SubVec(&delta, &spline, &ctx->prevPos);
    facing = &carrier->rot[2];
    if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
        SubVec(facing, &spline, &ctx->prevPos);
        NormalizeVec3(facing);
        CrossVec(&g_unitAxes[1], facing, &carrier->rot[0]);
        NormalizeVec3(&carrier->rot[0]);
        CrossVec(facing, &carrier->rot[0], &carrier->rot[1]);
        NormalizeVec3(&carrier->rot[1]);
    }
    if (ctx->flags & 2) {
        rider = ctx->rider;
        GetAttachPointPositions(ctx->carrier, 3, g_actorCode0DAttachPoints, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, 0.5f, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], -0.05f, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], -0.04f, &rider->pos);
    }
    return 0;
}

/**
 * @note Address: 0x800494A4
 * @note Size: 0x330
 *
 * The spline carrier's waiting state. Once the owner's timer passes 0x834
 * ticks it starts carrying the rider (flag 2): the rider's animation 0x10, a
 * sound whose voice is kept in `voice`, and event 2. When the owner sets
 * 0x80000000 it hands back the flag and rewinds the spline to its start (the
 * first two control points become the home position and the carrier's own),
 * runs event 0xB and ends in state 3 with 1.1f for the owner. Until
 * then, if the owner's +0xA4 is at least 1e-07f in size, the carrier
 * is held at the home position plus the owner's offset turned by `pointMtx`;
 * a carried rider is put on the carrier's attach points as in the other
 * handlers. Returns 0.
 *
 * Byte-identical to retail; the unit stays NonMatching with its two siblings.
 */
s32 UpdateSplineCarrierWaitState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    Actor *carrier;
    Vec attach[3];
    Vec offset;
    Vec span;

    if (!(ctx->flags & 2) && owner->timer > 0x834) {
        ctx->flags |= 2;
        SwitchAnimChannel(ctx->rider, 0x10);
        ctx->voice = PlaySfx(0x11D);
        carrier = ctx->carrier;
        if (carrier->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, carrier->unk18, carrier, 2);
        }
    }
    if (owner->flags & 0x80000000) {
        owner->flags &= ~0x40000000;
        owner->unkC0 = 2;
        ctx->splineA.points[0].x = ctx->home.x;
        ctx->splineA.points[0].y = ctx->home.y;
        ctx->splineA.points[0].z = ctx->home.z;
        ctx->splineA.points[1].x = ctx->carrier->pos.x;
        ctx->splineA.points[1].y = ctx->carrier->pos.y;
        ctx->splineA.points[1].z = ctx->carrier->pos.z;
        ctx->time = ctx->splineA.knots[1];
        ctx->segment = 0;
        carrier = ctx->carrier;
        if (carrier->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, carrier->unk18, carrier, 0xB);
        }
        owner->unkC4 = 1.1f;
        ctx->state = 3;
        return 1;
    }
    if (fabsf(owner->unkA4) >= 1e-07f) {
        offset.x = owner->unk94;
        offset.z = owner->unk98;
        offset.y = owner->unk9C;
        RotatePoint(&offset, &offset, ctx->pointMtx);
        AddVec(&ctx->carrier->pos, &offset, &ctx->home);
    }
    if (ctx->flags & 2) {
        Actor *rider = ctx->rider;

        GetAttachPointPositions(ctx->carrier, 3, g_actorCode0DAttachPoints, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, 0.5f, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], -0.05f, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], -0.04f, &rider->pos);
    }
    return 0;
}

/* Takes the level player as the rider if it is standing (pose 6), not in state 0x80 and
 * rising enough, and close enough to the anchor: its position becomes the home position.
 * A player that is not there at all clears the rider; one that is there but not catchable
 * leaves it. */
static inline s32 CatchLevelPlayer(SplineCarrierContext *self) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        RenderSlotExtraData *playerExtra = player->extraData;

        if (playerExtra->flags & 0x80) {
            return 0;
        }
        if (playerExtra->pose == 6) {
            if (playerExtra->unk10 < 0.03f) {
                return 0;
            }
            {
                f32 dx = self->anchor->pos.x - player->pos.x;
                f32 dz = self->anchor->pos.z - player->pos.z;

                if (dz * dz + dx * dx < 4.0f) {
                    self->home.x = player->pos.x;
                    self->home.y = player->pos.y;
                    self->home.z = player->pos.z;
                    self->rider = player;
                    return 1;
                }
            }
        }
    }
    self->rider = NULL;
    return 0;
}

/**
 * @note Address: 0x800497D4
 * @note Size: 0x5AC
 *
 * The spline carrier's catching state. It waits for the level player,
 * standing (pose 6) and not in state 0x80, with a rise of at least 0.03f
 * in its field 0x10, to come within 4.0f (squared flat distance) of the
 * anchor actor: the player is then taken as the rider and its position becomes
 * the home position. On a catch the spline time is rewound to the first knot,
 * the rider gets movement event 8, the carrier is turned to face the rider's
 * second control point (the flat direction from the rider to it) and given
 * its basis, the second control point is moved to the home position plus
 * the point turned by `pointMtx`, event 1 and a sound run, and one of the
 * three `lastSegmentChoices` is picked at random as `lastSegment`; the state
 * becomes 1. Without a catch the rider is dropped, the sound timer counts to
 * 10.0f for a repeating sound, the carrier is marked and the owner
 * flagged 0x10000000, and the carrier follows splineB.
 *
 * NonMatching: same loop-setup placement and shared-pool conversion constant as UpdateSplineCarrierState; the catch test's float registers and abs() differ in numbering.
 */
s32 UpdateSplineCarrierCatchState(Scene *scene, Actor *actor, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    SplineCarrierContext *self;
    s32 caught;
    f32 t;
    f32 time;
    s32 count;
    f32 soundTimer;
    Vec spline;
    Vec dir;
    Vec delta;
    Vec *rot;

    ctx->time = ctx->time + scene->frameDt;
    self = actor->extraData;
    caught = CatchLevelPlayer(self);
    if (caught) {
        Actor *carrier;
        s32 pick;

        ctx->time = ctx->splineA.knots[1];
        FireActorMovementEvent(ctx->rider, 8);
        ctx->state = 1;
        ctx->splineA.points[0].x = ctx->rider->pos.x;
        ctx->splineA.points[0].y = ctx->rider->pos.y;
        ctx->splineA.points[0].z = ctx->rider->pos.z;
        SubVec(&dir, &ctx->splineA.points[2], &ctx->rider->pos);
        dir.y = 0.0f;
        NormalizeVec3(&dir);
        ctx->dir.x = dir.x;
        ctx->dir.y = dir.y;
        ctx->dir.z = dir.z;
        ctx->carrier->rot[2].x = ctx->dir.x;
        ctx->carrier->rot[2].y = ctx->dir.y;
        ctx->carrier->rot[2].z = ctx->dir.z;
        ctx->carrier->rot[1].x = g_unitAxes[1].x;
        ctx->carrier->rot[1].y = g_unitAxes[1].y;
        ctx->carrier->rot[1].z = g_unitAxes[1].z;
        CrossVec(&ctx->carrier->rot[1], &ctx->carrier->rot[2], &ctx->carrier->rot[0]);
        NormalizeVec3(&ctx->carrier->rot[0]);
        BuildBasisFromDirection(&dir, ctx->pointMtx);
        dir.x = 0.0f;
        dir.y = 4.454f;
        dir.z = 4.247f;
        RotatePoint(&ctx->splineA.points[1], &dir, ctx->pointMtx);
        AddVec(&ctx->splineA.points[1], &ctx->splineA.points[1], &ctx->home);
        carrier = ctx->carrier;
        if (carrier->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, carrier->unk18, carrier, 1);
        }
        PlaySfxAtPositionB(0x11E, &ctx->carrier->pos, 50.0f);
        pick = abs(MTRandomSmall() % 5);
        if (pick < 2) {
            ctx->lastSegment = ctx->lastSegmentChoices[0];
        } else if (pick < 4) {
            ctx->lastSegment = ctx->lastSegmentChoices[1];
        } else {
            ctx->lastSegment = ctx->lastSegmentChoices[2];
        }
        return 1;
    }
    soundTimer = ctx->soundTimer + scene->frameDt;
    ctx->soundTimer = soundTimer;
    if (soundTimer != 0.0f) {
        if (ctx->soundTimer >= 10.0f) {
            PlaySfxAtPositionB(0x11F, &ctx->carrier->pos, 40.0f);
            ctx->soundTimer = 0.0f;
        }
    }
    ctx->flags |= 4;
    owner->flags |= 0x10000000;
    time = ctx->time;
    count = ctx->countB;
    if (ctx->segment >= 0) {
        while (time > ctx->splineB.knots[ctx->segment + 1]) {
            ctx->segment = ctx->segment + 1;
            if (ctx->segment >= count) {
                ctx->segment = 0;
                time -= ctx->splineB.knots[count];
            }
        }
        if (ctx->segment == 0) {
            t = time / ctx->splineB.knots[1];
        } else {
            t = (time - ctx->splineB.knots[ctx->segment]) / (ctx->splineB.knots[ctx->segment + 1] - ctx->splineB.knots[ctx->segment]);
        }
        t = t + (f32) ctx->segment;
    }
    EvaluateLoopingCatmullRomSpline(ctx->countB, ctx->splineB.points, &spline, t);
    ctx->carrier->pos.x = spline.x;
    ctx->carrier->pos.y = spline.y;
    ctx->carrier->pos.z = spline.z;
    rot = ctx->carrier->rot;
    SubVec(&delta, &spline, &ctx->prevPos);
    if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
        SubVec(&rot[2], &spline, &ctx->prevPos);
        NormalizeVec3(&rot[2]);
        CrossVec(&g_unitAxes[1], &rot[2], &rot[0]);
        NormalizeVec3(&rot[0]);
        CrossVec(&rot[2], &rot[0], &rot[1]);
        NormalizeVec3(&rot[1]);
    }
    return 0;
}

/**
 * @note Address: 0x80049D80
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Appends `value` to a u32 array at the actor's own extra-data buffer
 * +0x22C, indexed by the byte counter at +0x26, then increments that
 * counter.
 */
void AppendActorExtraDataIntArray0x22C(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    IntElem *arr = (IntElem *) (extraData + 0x22C);

    arr[extraData[0x26]++].value = value;
}

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Writes `value` to the actor's own extra-data +0x25 byte, then also
 * appends it to a byte array at +0x28, indexed by the byte counter at
 * +0x27 (which is incremented afterward). Real extra-data struct/field
 * names unconfirmed.
 */
void SetAndAppendActorExtraDataByte0x25And0x28(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    u8 idx;

    extraData[0x25] = (u8) value;
    idx = extraData[0x27];
    extraData[0x27] = idx + 1;
    extraData[0x28 + idx] = (u8) value;
}

/**
 * @note Address: 0x80049DC0
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Appends `b` (a Vec3) into a 0xc-byte-stride array at `a`'s own
 * extra-data buffer +0xEC, indexed by the byte counter at +0x21. Then,
 * into a 4-byte-stride array at +0x17C (same index): if the extra-
 * data's own +0x22 byte is set, adds `c` to the value at +0x178
 * relative to the current entry (i.e. the same index's own "previous"
 * slot); otherwise stores `c` directly. Finally increments the +0x21
 * counter. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002E934.c)
 * already used the pre-existing header's real signature.
 *
 * NonMatching: one instruction. The else arm's index is `(u8) idx << 2`
 * (`clrlslwi`) in retail; this build drops the mask. The tables are indexed
 * from bases with their offsets added, `((f32 *) (extraData + 0x17C))[idx]`,
 * as retail's add then displacement accesses need.
 */
void AppendActorCode0DSecondPathPoint(s32 a, Vec *b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);
    u8 idx;

    ((Vec *) (extraData + 0xec))[extraData[0x21]].x = b->x;
    ((Vec *) (extraData + 0xec))[extraData[0x21]].y = b->y;
    ((Vec *) (extraData + 0xec))[extraData[0x21]].z = b->z;

    if (extraData[0x22] == 0) {
        ((f32 *) (extraData + 0x17c))[extraData[0x21]] = c;
    } else {
        idx = extraData[0x21];
        ((f32 *) (extraData + 0x178))[idx + 1] = c + ((f32 *) (extraData + 0x178))[idx];
    }

    extraData[0x21] = extraData[0x21] + 1;
}

/**
 * @note Address: 0x80049E48
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Tables are indexed from bases with their offsets added, as in AppendActorCode0DSecondPathPoint.
 *
 * Byte-shape-related twin of this file's own AppendActorCode0DSecondPathPoint, but uses a
 * single shared counter at +0x22 for both arrays: appends `b` (a Vec3)
 * into a 0xc-byte-stride array at `a`'s own extra-data buffer +0x2C,
 * indexed by that counter. Then, into a 4-byte-stride array at +0xB4
 * (same index): if the counter is 0, does nothing to this 2nd array;
 * if the counter is 1, stores `c` directly; otherwise (>=2) adds `c`
 * to the value at the previous slot (+0xB4 relative to the current
 * entry). Finally increments the +0x22 counter. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002E934.c)
 * already used the pre-existing header's real signature.
 */
void AppendActorCode0DPathPoint(s32 a, Vec *b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);
    u8 idx;

    ((Vec *) (extraData + 0x2c))[extraData[0x22]].x = b->x;
    ((Vec *) (extraData + 0x2c))[extraData[0x22]].y = b->y;
    ((Vec *) (extraData + 0x2c))[extraData[0x22]].z = b->z;

    idx = extraData[0x22];
    if (idx != 0) {
        if (idx == 1) {
            ((f32 *) (extraData + 0xb8))[idx] = c;
        } else {
            ((f32 *) (extraData + 0xb8))[idx] = c + ((f32 *) (extraData + 0xb4))[idx];
        }
    }

    extraData[0x22] = extraData[0x22] + 1;
}

/* Adds a point to the polyline of `actor`, and the length up to it. The
 * point's coordinates are never set: retail stores whatever its float
 * register held. */
static inline void AppendPoint(Actor *actor) {
    ActorCode13ExtraData *extra = (ActorCode13ExtraData *) actor->extraData;
    f32 unset;

    extra->points[extra->pointCount].x = unset;
    extra->points[extra->pointCount].y = unset;
    extra->points[extra->pointCount].z = unset;
    if (extra->pointCount != 0) {
        if (extra->pointCount == 1) {
            extra->lengths[extra->pointCount] = 2.0f;
        } else {
            extra->lengths[extra->pointCount] = 2.0f + extra->lengths[extra->pointCount - 1];
        }
    }
    extra->pointCount++;
}

/**
 * @note Address: 0x80049ED0
 * @note Size: 0x1A4
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor for `source` (flagging `source` 0x08000000) with extra
 * data code 0xD: a polyline that starts with two points, remembering `target`
 * and `source`. Returns the actor. The points are added by AppendPoint,
 * which leaves their coordinates unset.
 */
Actor *InitActorCode0D(Actor *source, Actor *target) {
    Actor *actor = AllocActor(3, (u32) source, -1);
    ActorCode13ExtraData *extra;

    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_0D);
    extra = (ActorCode13ExtraData *) actor->extraData;
    extra->unk25 = 0xFF;
    extra->unk21 = 0;
    extra->unk23 = 0;
    extra->unk1C = 0;
    extra->target = target;
    extra->source = source;
    extra->unk24 = 0;
    extra->unk20 = 0;
    AppendPoint(actor);
    AppendPoint(actor);
    return actor;
}

/**
 * @note Address: 0x8004A074
 * @note Size: 0x210
 * @note Match: 99.05% (fuzzy)
 *
 * Turns `basis` toward the direction from `b` to `a`: does nothing (returns
 * `basis`) when they are closer than 1e-07f. Otherwise `basis->dir`
 * is set to `from` and then moved along the unit vector from `from` toward
 * that direction by kSceneViewCatchUpRate times its distance and `turn`, and
 * right and up are rebuilt from it (right the Y axis crossed with dir, up dir
 * crossed with right, both normalized). Returns `basis`.
 *
 * NonMatching: register numbering only (retail keeps the step in f31 and
 * the two cross products in f29/f30 and f27/f28).
 */
DirectionBasis *TurnBasisToward(DirectionBasis *basis, Vec *from, Vec *a, Vec *b, f32 turn) {
    Vec dir;
    Vec toward;
    Vec delta;
    f32 step;

    SubVec(&delta, a, b);
    if (ComputeDistance3D(&delta.x) < 1e-07f) {
        return basis;
    }
    SubVec(&dir, a, b);
    NormalizeVec3(&dir);
    basis->dir = *from;
    SubVec(&toward, &dir, from);
    step = kSceneViewCatchUpRate * NormalizeVec3(&toward);
    step = step * turn;
    ScaleAddVec(&basis->dir, &toward, step, &basis->dir);
    CrossVec(&g_unitAxes[1], &basis->dir, &basis->right);
    NormalizeVec3(&basis->right);
    CrossVec(&basis->dir, &basis->right, &basis->up);
    NormalizeVec3(&basis->up);
    return basis;
}
