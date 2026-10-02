#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>
#include "game/Actor.h"
#include "game/RenderSlotAnim.h"
#include "game/fn_80062350.h"
#include "game/TickActorCode0D.h"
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
#include "game/SplineCarrier.h"
#include "game/Vec3NormalizeH.h"
#include "game/FireActorMovementEvent.h"
#include "game/fn_8004281C.h"
#include "game/RenderSlotExtraData.h"
#include "game/MTRandom.h"

/**
 * @note Address: 0x8004869C
 * @note Size: 0x454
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
 * rider, each of its `parts` that is closer to the rider than lbl_8029D444
 * plus its own scaled radius hits it (fn_80062350). The carrier's position is
 * kept as `prevPos`.
 *
 * NonMatching: the same loop-setup placement as the carrier states, a different callee-saved register split (retail keeps the tick in r29 and the owner in r28), the retail jump table and the shared-pool conversion constant.
 */
void TickActorCode0D(ActorTick *tick, Actor *actor) {
    SplineCarrierContext *ctx = actor->extraData;
    OwnerStateExtraData *owner = ctx->carrier->extraData;
    f32 t;
    f32 time;
    s32 wrapped;
    s32 count;
    s32 i;
    Vec spline;
    Vec diff;
    Vec delta;
    Vec *rot;

    AdvanceAnimTimerAndEvaluate(ctx->carrier, tick->dt);
    switch (ctx->state) {
    case 0:
        UpdateSplineCarrierCatchState(tick, actor, ctx, owner);
        break;
    case 1:
        owner->flags |= 0x50000000;
        SwitchAnimChannel(ctx->carrier, 1);
        ctx->state = 2;
        break;
    case 2:
        if (UpdateSplineCarrierWaitState(tick, actor, ctx, owner) == 0) {
            break;
        }
    case 3:
        if (UpdateSplineCarrierRideState(tick, actor, ctx, owner) == 0) {
            break;
        }
    case 5:
        UpdateSplineCarrierState(tick, actor, ctx, owner);
        break;
    case 6:
        wrapped = 0;
        ctx->time = ctx->time + tick->dt;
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
            ctx->time = lbl_8029D440;
            ctx->segment = 0;
            SwitchAnimChannel(ctx->carrier, 0);
            ctx->state = 0;
            if (ctx->carrier->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, ctx->carrier->unk18, ctx->carrier, 0xA);
            }
            ctx->eventTimer = lbl_8029D440;
        } else {
            EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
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
        }
        break;
    }
    if (ctx->rider != NULL) {
        f32 reach = lbl_8029D444;

        for (i = 0; i < ctx->partCount; i++) {
            Actor *part = ctx->parts[i];
            f32 radius = part->vecA.y * part->scale.x;

            SubVec(&diff, &ctx->rider->pos, &part->pos);
            if (ComputeDistance3D(&diff.x) < reach + radius) {
                fn_80062350(part, ctx->rider, &part->pos);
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
        owner->unkC4 = lbl_8029D428;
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
        ctx->splineA.points[0].x = ctx->home.x;
        ctx->splineA.points[0].y = ctx->home.y;
        ctx->splineA.points[0].z = ctx->home.z;
        ctx->splineA.points[1].x = ctx->carrier->pos.x;
        ctx->splineA.points[1].y = ctx->carrier->pos.y;
        ctx->splineA.points[1].z = ctx->carrier->pos.z;
        ctx->time = ctx->splineA.knots[1];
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
            if (playerExtra->unk10 < lbl_8029D438) {
                return 0;
            }
            {
                f32 dx = self->anchor->pos.x - player->pos.x;
                f32 dz = self->anchor->pos.z - player->pos.z;

                if (dz * dz + dx * dx < lbl_8029D43C) {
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
 * standing (pose 6) and not in state 0x80, with a rise of at least lbl_8029D438
 * in its field 0x10, to come within lbl_8029D43C (squared flat distance) of the
 * anchor actor: the player is then taken as the rider and its position becomes
 * the home position. On a catch the spline time is rewound to the first knot,
 * the rider gets movement event 8, the carrier is turned to face the rider's
 * second control point (the flat direction from the rider to it) and given
 * its basis, the second control point is moved to the home position plus
 * the point turned by `pointMtx`, event 1 and a sound run, and one of the
 * three `lastSegmentChoices` is picked at random as `lastSegment`; the state
 * becomes 1. Without a catch the rider is dropped, the sound timer counts to
 * lbl_8029D468 for a repeating sound, the carrier is marked and the owner
 * flagged 0x10000000, and the carrier follows splineB.
 *
 * NonMatching: same loop-setup placement and shared-pool conversion constant as UpdateSplineCarrierState; the catch test's float registers and abs() differ in numbering.
 */
s32 UpdateSplineCarrierCatchState(ActorTick *tick, Actor *actor, SplineCarrierContext *ctx, OwnerStateExtraData *owner) {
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

    ctx->time = ctx->time + tick->dt;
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
        dir.y = lbl_8029D440;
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
        dir.x = lbl_8029D440;
        dir.y = lbl_8029D460;
        dir.z = lbl_8029D464;
        RotatePoint(&ctx->splineA.points[1], &dir, ctx->pointMtx);
        AddVec(&ctx->splineA.points[1], &ctx->splineA.points[1], &ctx->home);
        carrier = ctx->carrier;
        if (carrier->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, carrier->unk18, carrier, 1);
        }
        PlaySfxAtPositionB(0x11E, &ctx->carrier->pos, lbl_8029D450);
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
    soundTimer = ctx->soundTimer + tick->dt;
    ctx->soundTimer = soundTimer;
    if (soundTimer != lbl_8029D440) {
        if (ctx->soundTimer >= lbl_8029D468) {
            PlaySfxAtPositionB(0x11F, &ctx->carrier->pos, lbl_8029D46C);
            ctx->soundTimer = lbl_8029D440;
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
