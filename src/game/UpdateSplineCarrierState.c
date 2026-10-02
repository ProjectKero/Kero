#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/GameState.h"
#include "game/GetAttachPointPositions.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/MTRandomFloat.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/ResolvedCourseHandle.h"
#include "game/RandomSign.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SplineCarrierContext.h"
#include "game/StartActorEvent.h"
#include "game/StartWalkerLaunch.h"
#include "game/UnitAxes.h"
#include "game/fabsf.h"
#include "game/UpdateSplineCarrierState.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x80048AF0
 * @note Size: 0x504
 *
 * A state handler (returns 1 when the state is over) of a gadget that carries
 * an actor along a looping spline. It advances the spline time; when the
 * owner sets 0x80000000 it hands back the flag and ends in state 6. Once the
 * owner's timer passes 0x28A ticks it launches the rider (flag 2) at a speed
 * spread randomly either side of lbl_8029D448, keys the voice off and plays a
 * sound. While still carrying, the rider is put on the gadget's attach points
 * and its basis follows them. The time is then turned into a position on the
 * spline (the segment index counts up as the knots are passed and wraps at
 * the loop length), the carrier is moved there, and its basis is turned to
 * face along the move once that is long enough. Returns 0.
 *
 * NonMatching: the (f32) int conversion constant lives in the unit's shared pool (lbl_8029D430), and retail lays the loop's invariant setup (count * 4 + 0xB8, the zero for the wrapped segment) after the function's last block instead of before the loop.
 */
s32 UpdateSplineCarrierState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    f32 t;
    f32 time;
    s32 count;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;
    Vec *rot;

    ctx->time = ctx->time + tick->dt;
    if (owner->flags & 0x80000000) {
        owner->flags &= ~0x40000000;
        owner->unkC0 = 2;
        ctx->state = 6;
        return 1;
    }
    if (owner->timer > 0x28A && (ctx->flags & 2)) {
        f32 sign;
        f32 speed = lbl_8029D448;

        ctx->flags &= ~2;
        sign = (f32) RandomSign();
        speed = lbl_8029D444 * MTRandomFloat() * sign + speed;
        StartWalkerLaunch(ctx->rider, &ctx->carrier->rot[2], speed, lbl_8029D44C);
        if (ctx->voice != SND_ID_ERROR) {
            ForwardToThunk800CD3A8(ctx->voice);
        }
        PlaySfxAtPositionB(0x154, &ctx->rider->pos, lbl_8029D450);
        if (ctx->carrier->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, ctx->carrier->unk18, ctx->carrier, 9);
        }
    }
    if (ctx->flags & 2) {
        Actor *rider = ctx->rider;

        GetAttachPointPositions(ctx->carrier, 3, lbl_8029BC88, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, lbl_8029D444, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], lbl_8029D454, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], lbl_8029D458, &rider->pos);
    }
    time = ctx->time;
    count = ctx->pointCount;
    if (ctx->segment >= 0) {
        while (time > ctx->knots[ctx->segment + 1]) {
            ctx->segment = ctx->segment + 1;
            if (ctx->segment >= count) {
                ctx->segment = 0;
                time -= ctx->knots[count];
            }
        }
        if (ctx->segment == 0) {
            t = time / ctx->knots[1];
        } else {
            t = (time - ctx->knots[ctx->segment]) / (ctx->knots[ctx->segment + 1] - ctx->knots[ctx->segment]);
        }
        t = t + (f32) ctx->segment;
    }
    EvaluateLoopingCatmullRomSpline(ctx->pointCount, ctx->points, &spline, t);
    ctx->carrier->pos.x = spline.x;
    ctx->carrier->pos.y = spline.y;
    ctx->carrier->pos.z = spline.z;
    rot = ctx->carrier->rot;
    SubVec(&delta, &spline, &ctx->prevPos);
    if (!(ComputeDistance3D(&delta.x) < lbl_8029D42C)) {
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
 * the course has a hazard event slot, it counts lbl_8029D448 seconds at a time
 * toward that event (run with the value 4). Past the segment after which the
 * ride is over (`lastSegment`) it switches the carrier to animation 3, gives
 * the owner lbl_8029D428 and ends in state 5. Otherwise the spline time is
 * turned into a position as in UpdateSplineCarrierState, the carrier is moved
 * there and turned along the move, and the rider (flag 2) is put on the
 * carrier's attach points. Returns 0.
 *
 * NonMatching: same loop-setup placement and shared-pool conversion constant as UpdateSplineCarrierState, and the carrier's facing is addressed through a pointer in retail.
 */
s32 UpdateSplineCarrierRideState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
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

    ctx->time = ctx->time + tick->dt;
    if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
        ctx->eventTimer = ctx->eventTimer + tick->dt;
        if (ctx->eventTimer >= lbl_8029D448) {
            StartActorEvent((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 4, 0);
            ctx->eventTimer = ctx->eventTimer - lbl_8029D448;
        }
    }
    time = ctx->time;
    count = ctx->pointCount;
    if (ctx->segment >= 0) {
        while (time > ctx->knots[ctx->segment + 1]) {
            ctx->segment = ctx->segment + 1;
            if (ctx->segment >= count) {
                ctx->segment = 0;
                time -= ctx->knots[count];
            }
        }
        if (ctx->segment == 0) {
            t = time / ctx->knots[1];
        } else {
            t = (time - ctx->knots[ctx->segment]) / (ctx->knots[ctx->segment + 1] - ctx->knots[ctx->segment]);
        }
        t = t + (f32) ctx->segment;
    }
    if (ctx->segment > ctx->lastSegment) {
        SwitchAnimChannel(ctx->carrier, 3);
        owner->unkC4 = lbl_8029D428;
        owner->flags |= 0x40000000;
        ctx->state = 5;
        return 1;
    }
    EvaluateLoopingCatmullRomSpline(ctx->pointCount, ctx->points, &spline, t);
    carrier->pos.x = spline.x;
    carrier->pos.y = spline.y;
    carrier->pos.z = spline.z;
    SubVec(&delta, &spline, &ctx->prevPos);
    facing = &carrier->rot[2];
    if (!(ComputeDistance3D(&delta.x) < lbl_8029D42C)) {
        SubVec(facing, &spline, &ctx->prevPos);
        NormalizeVec3(facing);
        CrossVec(&g_unitAxes[1], facing, &carrier->rot[0]);
        NormalizeVec3(&carrier->rot[0]);
        CrossVec(facing, &carrier->rot[0], &carrier->rot[1]);
        NormalizeVec3(&carrier->rot[1]);
    }
    if (ctx->flags & 2) {
        rider = ctx->rider;
        GetAttachPointPositions(ctx->carrier, 3, lbl_8029BC88, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, lbl_8029D444, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], lbl_8029D454, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], lbl_8029D458, &rider->pos);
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
 * runs event 0xB and ends in state 3 with lbl_8029D45C for the owner. Until
 * then, if the owner's +0xA4 is at least lbl_8029D42C in size, the carrier
 * is held at the home position plus the owner's offset turned by `pointMtx`;
 * a carried rider is put on the carrier's attach points as in the other
 * handlers. Returns 0.
 *
 * Byte-identical to retail; the unit stays NonMatching with its two siblings.
 */
s32 UpdateSplineCarrierWaitState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
    Actor *carrier;
    Vec attach[3];
    Vec offset;
    Vec span;

    if (!(ctx->flags & 2) && owner->timer > 0x834) {
        ctx->flags |= 2;
        SwitchAnimChannel(ctx->rider, 0x10);
        ctx->voice = PlaySfx(0x11D);
        carrier = ctx->carrier;
        if (carrier->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, carrier->unk18, carrier, 2);
        }
    }
    if (owner->flags & 0x80000000) {
        owner->flags &= ~0x40000000;
        owner->unkC0 = 2;
        ctx->points[0].x = ctx->home.x;
        ctx->points[0].y = ctx->home.y;
        ctx->points[0].z = ctx->home.z;
        ctx->points[1].x = ctx->carrier->pos.x;
        ctx->points[1].y = ctx->carrier->pos.y;
        ctx->points[1].z = ctx->carrier->pos.z;
        ctx->time = ctx->knots[1];
        ctx->segment = 0;
        carrier = ctx->carrier;
        if (carrier->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, carrier->unk18, carrier, 0xB);
        }
        owner->unkC4 = lbl_8029D45C;
        ctx->state = 3;
        return 1;
    }
    if (fabsf(owner->unkA4) >= lbl_8029D42C) {
        offset.x = owner->unk94;
        offset.z = owner->unk98;
        offset.y = owner->unk9C;
        RotatePoint(&offset, &offset, ctx->pointMtx);
        AddVec(&ctx->carrier->pos, &offset, &ctx->home);
    }
    if (ctx->flags & 2) {
        Actor *rider = ctx->rider;

        GetAttachPointPositions(ctx->carrier, 3, lbl_8029BC88, attach, 0);
        SubVec(&span, &attach[2], &attach[0]);
        ScaleAddVec(&rider->pos, &span, lbl_8029D444, &attach[0]);
        SubVec(&rider->rot[2], &attach[1], &attach[0]);
        NormalizeVec3(&rider->rot[2]);
        SubVec(&rider->rot[1], &attach[1], &attach[2]);
        NormalizeVec3(&rider->rot[1]);
        CrossVec(&rider->rot[1], &rider->rot[2], &rider->rot[0]);
        NormalizeVec3(&rider->rot[0]);
        ScaleAddVec(&rider->pos, &rider->rot[2], lbl_8029D454, &rider->pos);
        ScaleAddVec(&rider->pos, &rider->rot[1], lbl_8029D458, &rider->pos);
    }
    return 0;
}
