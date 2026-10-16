#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/Actor.h"
#include "game/CameraPathExtra.h"
#include "game/CatmullRomSpline.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/UnitAxes.h"
#include "game/DinoBird.h"
#include "game/Vec3Math.h"
#include <dolphin/mtx.h>
#include <stdlib.h>
#include "game/ShapeSkinning.h"
#include "game/BillboardNumberActor.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorStateContext.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/SfxEmitters.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ResolvedCourseHandle.h"
#include "game/AllocMotionActor.h"
#include "game/RotatePoint.h"
#include "game/DinoBirdExtraData.h"
#include "game/KeroVM.h"
#include "game/ActorMovement.h"
#include "game/fabsf.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/RenderSlotExtraData.h"
#include "game/MTRandom.h"

#include "game/ActorCode.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

u16 g_actorCode0DAttachPoints[3] = {0, 1, 2};


typedef struct {
    s32 value;
} IntElem;

static s32 CatchLevelPlayer(DinoBirdExtraData *self);

/* Adds a point to the polyline of `actor`, and the length up to it. The
 * point's coordinates are never set: retail stores whatever its float
 * register held. */
static inline void AppendPoint(Actor *actor) {
    DinoBirdExtraData *extra = (DinoBirdExtraData *) actor->extraData;
    f32 unset;

    extra->splineA.points[extra->countA].x = unset;
    extra->splineA.points[extra->countA].y = unset;
    extra->splineA.points[extra->countA].z = unset;
    if (extra->countA != 0) {
        if (extra->countA == 1) {
            extra->splineA.knots[extra->countA] = 2.0f;
        } else {
            extra->splineA.knots[extra->countA] = 2.0f + extra->splineA.knots[extra->countA - 1];
        }
    }
    extra->countA++;
}

/**
 * @note Address: 0x8004A074
 * @note Size: 0x210
 * @note Match: 99.05% (fuzzy) 16 (objcmp) 16 (rawdiff)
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
    step *= turn;
    ScaleAddVec(&basis->dir, &toward, step, &basis->dir);
    CrossVec(&g_unitAxes[1], &basis->dir, &basis->right);
    NormalizeVec3(&basis->right);
    CrossVec(&basis->dir, &basis->right, &basis->up);
    NormalizeVec3(&basis->up);
    return basis;
}

/**
 * @note Address: 0x80049ED0
 * @note Size: 0x1A4
 * @note Match: 100%
 *
 * Makes a coded actor for `source` (flagging `source` 0x08000000) with extra
 * data code 0xD: a polyline that starts with two points, remembering `target`
 * and `source`. Returns the actor. The points are added by AppendPoint,
 * which leaves their coordinates unset.
 */
Actor *InitDinoBird(Actor *source, Actor *target) {
    Actor *actor = AllocActor(ACTOR_TYPE_CODED, (u32) source, -1);
    DinoBirdExtraData *extra;

    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_DINO_BIRD);
    extra = (DinoBirdExtraData *) actor->extraData;
    extra->lastSegment = 0xFF;
    extra->countB = 0;
    extra->segment = 0;
    extra->rider = NULL;
    extra->anchor = target;
    extra->carrier = source;
    extra->flags = 0;
    extra->state = 0;
    AppendPoint(actor);
    AppendPoint(actor);
    return actor;
}

/**
 * @note Address: 0x80049E48
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Byte-shape-related twin of this file's own AppendDinoBirdSecondPathPoint, but uses a
 * single shared counter at +0x22 for both arrays: appends `b` (a Vec3)
 * into a 0xc-byte-stride array at `a`'s own extra-data buffer +0x2C,
 * indexed by that counter. Then, into a 4-byte-stride array at +0xB4
 * (same index): if the counter is 0, does nothing to this 2nd array;
 * if the counter is 1, stores `c` directly; otherwise (>=2) adds `c`
 * to the value at the previous slot (+0xB4 relative to the current
 * entry). Finally increments the +0x22 counter. Was previously
 * unclaimed; sole real caller (KeroNatives_8002E934)
 * already used the pre-existing header's signature.
 */
void AppendDinoBirdPathPoint(s32 a, Vec *b, f32 c) {
    DinoBirdExtraData *extraData = ((Actor *) a)->extraData;
    u8 idx;

    extraData->splineA.points[extraData->countA].x = b->x;
    extraData->splineA.points[extraData->countA].y = b->y;
    extraData->splineA.points[extraData->countA].z = b->z;

    idx = extraData->countA;
    if (idx != 0) {
        if (idx == 1) {
            extraData->splineA.knots[idx] = c;
        } else {
            extraData->splineA.knots[idx] = c + extraData->splineA.knots[idx - 1];
        }
    }

    extraData->countA += 1;
}

/**
 * @note Address: 0x80049DC0
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Appends `b` (a Vec3) into a 0xc-byte-stride array at `a`'s own
 * extra-data buffer +0xEC, indexed by the byte counter at +0x21. Then,
 * into a 4-byte-stride array at +0x17C (same index): if the extra-
 * data's own +0x22 byte is set, adds `c` to the value at +0x178
 * relative to the current entry (i.e. the same index's own "previous"
 * slot); otherwise stores `c` directly. Finally increments the +0x21
 * counter. Was previously
 * unclaimed; sole real caller (KeroNatives_8002E934)
 * already used the pre-existing header's signature.
 */
void AppendDinoBirdSecondPathPoint(s32 a, Vec *b, f32 c) {
    DinoBirdExtraData *extraData = ((Actor *) a)->extraData;
    u8 idx;

    extraData->splineB.points[extraData->countB].x = b->x;
    extraData->splineB.points[extraData->countB].y = b->y;
    extraData->splineB.points[extraData->countB].z = b->z;

    if (extraData->countA == 0) {
        extraData->splineB.knots[extraData->countB + 1] = c;
    } else {
        idx = extraData->countB;
        extraData->splineB.knots[idx + 1] = c + extraData->splineB.knots[idx];
    }

    extraData->countB += 1;
}

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Writes `value` to the actor's own extra-data +0x25 byte, then also
 * appends it to a byte array at +0x28, indexed by the byte counter at
 * +0x27 (which is incremented afterward).
 */
void AddDinoBirdLastSegmentChoice(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    u8 idx;

    extraData[0x25] = value;
    idx = extraData[0x27];
    extraData[0x27] = idx + 1;
    extraData[0x28 + idx] = value;
}

/**
 * @note Address: 0x80049D80
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Appends `value` to a u32 array at the actor's own extra-data buffer
 * +0x22C, indexed by the byte counter at +0x26, then increments that
 * counter.
 */
void AddDinoBirdBonusBubble(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    IntElem *arr = (IntElem *) (extraData + 0x22C);

    arr[extraData[0x26]++].value = value;
}

/* The spline parameter for `time` along a carrier spline of `count` segments:
 * whole segments passed plus the fraction through the current one. The
 * segment index counts up past each knot and wraps to 0 at the loop length,
 * taking that length off the time. A negative segment returns t unset.
 * An inline in retail: the early return leaves the loop entered only from
 * a branch, so the loop's setup is placed after the function's last block. */
static inline f32 GetCarrierSplineParam(DinoBirdExtraData *ctx, CarrierSpline *spline, s32 count, f32 time) {
    f32 t;

    if (ctx->segment < 0) {
        return t;
    }
    while (time > spline->knots[ctx->segment + 1]) {
        ctx->segment += 1;
        if (ctx->segment >= count) {
            ctx->segment = 0;
            time -= spline->knots[count];
        }
    }
    if (ctx->segment == 0) {
        t = time / spline->knots[1];
    } else {
        t = (time - spline->knots[ctx->segment]) / (spline->knots[ctx->segment + 1] - spline->knots[ctx->segment]);
    }
    t += ctx->segment;
    return t;
}

/* GetCarrierSplineParam that also sets *wrapped when the segment wraps. */
/* The looping spline evaluator (CatmullRomSpline.c) reads the last two control points
 * across the wrap, so a rider on the open path stops two segments short of countA. */
static inline s32 CarrierOpenSegmentCount(s32 count) {
    return count - 2;
}

static inline f32 GetCarrierSplineParamWrapped(DinoBirdExtraData *ctx, CarrierSpline *spline, s32 count, f32 time, s32 *wrapped) {
    f32 t;

    if (ctx->segment < 0) {
        return t;
    }
    while (time > spline->knots[ctx->segment + 1]) {
        ctx->segment += 1;
        if (ctx->segment >= count) {
            ctx->segment = 0;
            *wrapped = 1;
            time -= spline->knots[count];
        }
    }
    if (ctx->segment == 0) {
        t = time / spline->knots[1];
    } else {
        t = (time - spline->knots[ctx->segment]) / (spline->knots[ctx->segment + 1] - spline->knots[ctx->segment]);
    }
    t += ctx->segment;
    return t;
}

/**
 * @note Address: 0x800497D4
 * @note Size: 0x5AC
 * @note Match: 99.27% (fuzzy) 31 (objcmp) 31 (rawdiff)
 *
 * The Dino-Bird's catching state. It waits for the level player,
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
 * NonMatching: the shared-pool conversion constant (as UpdateDinoBirdState); the catch test's float registers and abs() differ in numbering.
 */
s32 UpdateDinoBirdCatchState(Scene *scene, Actor *actor, DinoBirdExtraData *ctx, OwnerStateExtraData *owner) {
    DinoBirdExtraData *self;
    s32 caught;
    f32 t;
    f32 soundTimer;
    Vec spline;
    Vec dir;
    Vec delta;
    Vec *rot;

    ctx->time += scene->frameDt;
    self = actor->extraData;
    caught = CatchLevelPlayer(self);
    if (caught) {
        Actor *carrier;
        s32 pick;

        ctx->time = ctx->splineA.knots[1];
        SetMovementPose(ctx->rider, 8);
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
            StartKeroEvent(g_scene->vm, carrier->eventIndex, carrier, 1);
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
    if (soundTimer) {
        if (ctx->soundTimer >= 10.0f) {
            PlaySfxAtPositionB(0x11F, &ctx->carrier->pos, 40.0f);
            ctx->soundTimer = 0.0f;
        }
    }
    ctx->flags |= 4;
    owner->flags |= 0x10000000;
    t = GetCarrierSplineParam(ctx, &ctx->splineB, ctx->countB, ctx->time);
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
 * @note Address: 0x800494A4
 * @note Size: 0x330
 *
 * The Dino-Bird's waiting state. Once the owner's timer passes 0x834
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
 * @note Match: 100%
 */
s32 UpdateDinoBirdWaitState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner) {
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
            StartKeroEvent(g_scene->vm, carrier->eventIndex, carrier, 2);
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
            StartKeroEvent(g_scene->vm, carrier->eventIndex, carrier, 0xB);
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

/**
 * @note Address: 0x80048FF4
 * @note Size: 0x4B0
 * @note Match: 98.40% (fuzzy) 52 (objcmp) 52 (rawdiff)
 *
 * The other state handler of the Dino-Bird: while it has a rider and
 * the course has a hazard event slot, it counts 2.0f seconds at a time
 * toward that event (run with the value 4). Past the segment after which the
 * ride is over (`lastSegment`) it switches the carrier to animation 3, gives
 * the owner 1.0f and ends in state 5. Otherwise the spline time is
 * turned into a position as in UpdateDinoBirdState, the carrier is moved
 * there and turned along the move, and the rider (flag 2) is put on the
 * carrier's attach points. Returns 0.
 *
 * NonMatching: the spline parameter gets f31 where retail uses f22, which renumbers the facing math's float registers; the shared-pool conversion constant (as UpdateDinoBirdState); and the carrier's facing is addressed through a pointer in retail.
 */
s32 UpdateDinoBirdRideState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner) {
    Actor *rider = ctx->rider;
    Actor *carrier = ctx->carrier;
    Vec *facing;
    f32 t;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;

    ctx->time += scene->frameDt;
    if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
        ctx->eventTimer += scene->frameDt;
        if (ctx->eventTimer >= 2.0f) {
            StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, (void *) 4, 0);
            ctx->eventTimer -= 2.0f;
        }
    }
    t = GetCarrierSplineParam(ctx, &ctx->splineA, ctx->countA, ctx->time);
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
 * @note Address: 0x80048AF0
 * @note Size: 0x504
 * @note Match: 99.97% (fuzzy) 1 (objcmp) 1 (rawdiff)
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
 * NonMatching: the int conversion constant lives in the unit's shared pool (@324), the spline parameter gets f26 where retail uses f22, and one fmadds has its multiplicands swapped.
 *
 * SplineParamFromCtxs (the same four ctx arguments) and the `(0, scene->frameDt)`
 * comma expression are artificial register-allocator perturbations with no
 * confirmed basis in retail source; both are value-identical.
 */
inline f32 SplineParamFromCtxs(DinoBirdExtraData *arg0, DinoBirdExtraData *arg1, DinoBirdExtraData *arg2, DinoBirdExtraData *arg3)
{
    return GetCarrierSplineParam(arg0, &arg1->splineA, arg2->countA, arg3->time);
}

/**
 * @note Match: 99.97% (fuzzy) 1 (objcmp) 1 (rawdiff)
 */
s32 UpdateDinoBirdState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner) {
    f32 t;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;
    Vec *rot;

    ctx->time += scene->frameDt;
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
        sign = RandomSign();
        speed = 0.5f * MTRandomFloat() * sign + speed;
        StartWalkerLaunch(ctx->rider, &ctx->carrier->rot[2], speed, -1.0f);
        if (ctx->voice != SND_ID_ERROR) {
            KeyOffSfxVoice(ctx->voice);
        }
        PlaySfxAtPositionB(0x154, &ctx->rider->pos, 50.0f);
        if (ctx->carrier->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, ctx->carrier->eventIndex, ctx->carrier, 9);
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
    t = SplineParamFromCtxs(ctx, ctx, ctx, ctx);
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
 * @note Address: 0x8004869C
 * @note Size: 0x454
 * @note Match: 99.57% (fuzzy) 13 (objcmp) 13 (rawdiff)
 *
 * Tick callback of a Dino-Bird (actor code 0x0D, Bottle Cap #22), which carries an actor along a
 * looping spline; its extra data is the DinoBirdExtraData the state
 * handlers below work on. The carrier actor's animation clock is advanced
 * first. The state byte picks the handler: 0 UpdateDinoBirdCatchState;
 * 1 sets 0x50000000 on the carrier's owner flags, switches it to animation 1
 * and goes to 2; 2 UpdateDinoBirdWaitState, then (if that ends its state) 3
 * UpdateDinoBirdRideState, then (if that ends) 5 UpdateDinoBirdState;
 * 6 moves the carrier back along the spline (two control points short of the
 * end), and on reaching the start lets go of the rider, resets the spline,
 * switches back to animation 0, runs event 0xA and goes to 0. While it holds a
 * rider, each of its `parts` that is closer to the rider than 0.5f
 * plus its own scaled radius hits it (HitBonusBubble). The carrier's position is
 * kept as `prevPos`.
 *
 * NonMatching: register numbering in the wrap loop (retail copies the wrapped flag's zero for the segment instead of loading a second one), a different callee-saved register split (retail keeps the tick in r29 and the owner in r28), the retail jump table and the shared-pool conversion constant.
 *
 * The `ends[2]` pointer pair (the carrier's basis and the previous position) is an
 * artificial register-allocator perturbation with no confirmed basis in retail source;
 * it is value-identical.
*/
void TickDinoBird(Scene *scene, Actor *actor) {
    DinoBirdExtraData *ctx = actor->extraData;
    f32 t;
    s32 wrapped;
    s32 i;
    OwnerStateExtraData *owner = ctx->carrier->extraData;
    Vec spline;
    Vec diff;
    Vec delta;
    Vec *ends[2];

    AdvanceAnimTimerAndEvaluate(ctx->carrier, scene->frameDt);
    switch (ctx->state) {
    case 0:
        UpdateDinoBirdCatchState(scene, actor, ctx, owner);
        break;
    case 1:
        owner->flags |= 0x50000000;
        SwitchAnimChannel(ctx->carrier, 1);
        ctx->state = 2;
        break;
    case 2:
        if (UpdateDinoBirdWaitState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case 3:
        if (UpdateDinoBirdRideState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case 5:
        UpdateDinoBirdState(scene, actor, ctx, owner);
        break;
    case 6:
        wrapped = 0;
        ctx->time += (0, scene->frameDt);
        t = GetCarrierSplineParamWrapped(ctx, &ctx->splineA, CarrierOpenSegmentCount(ctx->countA), ctx->time, &wrapped);
        if (wrapped) {
            ctx->rider = NULL;
            ctx->time = 0.0f;
            ctx->segment = 0;
            SwitchAnimChannel(ctx->carrier, 0);
            ctx->state = 0;
            if (ctx->carrier->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, ctx->carrier->eventIndex, ctx->carrier, 0xA);
            }
            ctx->eventTimer = 0.0f;
        } else {
            EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
            ctx->carrier->pos.x = spline.x;
            ctx->carrier->pos.y = spline.y;
            ctx->carrier->pos.z = spline.z;
            ends[1] = ctx->carrier->rot;
            ends[0] = &ctx->prevPos;
            SubVec(&delta, &spline, ends[0]);
            if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
                SubVec(&ends[1][2], &spline, ends[0]);
                NormalizeVec3(&ends[1][2]);
                CrossVec(&g_unitAxes[1], &ends[1][2], &ends[1][0]);
                NormalizeVec3(&ends[1][0]);
                CrossVec(&ends[1][2], &ends[1][0], &ends[1][1]);
                NormalizeVec3(&ends[1][1]);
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
                HitBonusBubble(part, ctx->rider, &part->pos);
            }
        }
    }
    ctx->prevPos.x = ctx->carrier->pos.x;
    ctx->prevPos.y = ctx->carrier->pos.y;
    ctx->prevPos.z = ctx->carrier->pos.z;
}

/* Takes the level player as the rider if it is standing (pose 6), not in state 0x80 and
 * rising enough, and close enough to the anchor: its position becomes the home position.
 * A player that is not there at all clears the rider; one that is there but not catchable
 * leaves it. A plain static here, as retail's pool shows: compiled between
 * UpdateSceneViewPathFollow and TickDinoBird (deferred functions go in
 * reverse), then inlined; the linker strips the unused copy. */
static s32 CatchLevelPlayer(DinoBirdExtraData *self) {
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

/* The spline parameter for `t` along a camera path: as GetCarrierSplineParam,
 * on a local copy of the path's segment, which is never written back. */
static inline f32 GetPathParam(CameraPathExtra *path, f32 t) {
    f32 u;
    s8 i = path->segment;
    s32 count = path->count;

    if (i < 0) {
        return u;
    }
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
    u += i;
    return u;
}

/**
 * @note Address: 0x8004838C
 * @note Size: 0x310
 * @note Match: 99.52% (fuzzy) 17 (objcmp) 17 (rawdiff)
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
 * NonMatching: the path pointer and the segment swap r6 and r7.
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
        path = (CameraPathExtra *) view->followTarget->child->extraData;
        i = path->segment;
        if (path->count > i) {
            t = 1.0f + path->time;
            count = path->count;
            u = GetPathParam(path, t);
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
            AddVec(&look, &((CameraPathExtra *) view->followTarget->child->extraData)->lookAt->pos, &view->targetOffset);
            SubVec(&toLook, &look, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&toLook);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &toLook, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}
