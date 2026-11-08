#include <dolphin/mtx.h>

#include "game/Actor.h"
#include "game/CatmullRomSpline.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/UnitAxes.h"
#include "game/DinoBird.h"
#include "game/Vec3Math.h"
#include "game/ShapeSkinning.h"
#include "game/BillboardNumberActor.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ResolvedCourseHandle.h"
#include "game/EasingAndBasis.h"
#include "game/Mtx44.h"
#include "game/DinoBirdExtraData.h"
#include "game/KeroVM.h"
#include "game/FrogMovement.h"
#include "game/fabsf.h"
#include "game/ModelExtraData.h"
#include "game/ActorCode.h"
#include "game/ActorTreeOps.h"
#include "game/DispatchActorHit.h"
#include "game/BuildSideBasisFromDirection.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/macros.h"
#include "game/SfxIds.h"
#include "game/ModelAnim.h"
#include <dolphin/types.h>

struct Actor;

/* The extra data of the actor a path camera (SCENE_VIEW_PATH_FOLLOW) follows
 * along: a looping Catmull-Rom path through `points`, with the time each
 * segment ends at in `keyTimes`. Only the fields the camera reads are named. */
typedef struct CameraPathExtra {
    u8 pad00[0x1C];
    struct Actor *lookAt;    /* +0x1C: what the camera looks at */
    u8 pad20[2];
    u8 count;                /* +0x22: number of points */
    s8 segment;              /* +0x23: segment it is on; negative when it is not on the path yet */
    u8 pad24[8];
    Vec points[12];          /* +0x2C: `count + 1` of them, the first repeated at the end */
    f32 keyTimes[60];        /* +0xBC: when each segment ends; the last is the loop time */
    f32 time;                /* +0x1AC */
} CameraPathExtra;

u16 g_actorCode0DAttachPoints[3] = {0, 1, 2};

static s32 CatchLevelPlayer(DinoBirdExtraData *self);

/* Adds a point to the polyline of `actor`, and the length up to it. The
 * point's coordinates are never set, so it gets whatever was left over. */
static inline void AppendPoint(Actor *actor) {
    DinoBirdExtraData *extra = actor->extraData;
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
 *
 * Turns `basis` toward the direction from `b` to `a`: does nothing (returns
 * `basis`) when they are closer than 1e-07f. Otherwise `basis->dir`
 * is set to `from` and then moved along the unit vector from `from` toward
 * that direction by kSceneViewCatchUpRate times its distance and `turn`, and
 * right and up are rebuilt from it (right the Y axis crossed with dir, up dir
 * crossed with right, both normalized). Returns `basis`.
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
    ScaleAddVec(&basis->dir, &toward, step * turn, &basis->dir);
    CrossVec(&g_unitAxes[1], &basis->dir, &basis->right);
    NormalizeVec3(&basis->right);
    CrossVec(&basis->dir, &basis->right, &basis->up);
    NormalizeVec3(&basis->up);
    return basis;
}

/**
 * @note Address: 0x80049ED0
 * @note Size: 0x1A4
 *
 * Makes a coded actor for `source` (flagging `source` 0x08000000) with extra
 * data ACTOR_CODE_DINO_BIRD: a polyline that starts with two points, remembering `target`
 * and `source`. Returns the actor. The points are added by AppendPoint,
 * which leaves their coordinates unset.
 */
Actor *InitDinoBird(Actor *source, Actor *target) {
    Actor *actor = AllocActor(ACTOR_TYPE_SHAPE, source, -1);
    DinoBirdExtraData *extra;

    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_DINO_BIRD);
    extra = actor->extraData;
    extra->lastSegment = 0xFF;
    extra->countB = 0;
    extra->segment = 0;
    extra->rider = NULL;
    extra->anchor = target;
    extra->carrier = source;
    extra->flags = 0;
    extra->state = DINO_BIRD_STATE_CATCH;
    AppendPoint(actor);
    AppendPoint(actor);
    return actor;
}

/**
 * @note Address: 0x80049E48
 * @note Size: 0x88
 *
 * Appends `point` to splineA and gives it the knot `knot` past the
 * previous one (the first point's knot is left alone, the second's is
 * `knot` itself). Sole caller: OpAppendDinoBirdPathPoint.
 */
void AppendDinoBirdPathPoint(Actor *actor, Vec *point, f32 knot) {
    DinoBirdExtraData *extraData = actor->extraData;
    u8 idx;

    extraData->splineA.points[extraData->countA].x = point->x;
    extraData->splineA.points[extraData->countA].y = point->y;
    extraData->splineA.points[extraData->countA].z = point->z;

    idx = extraData->countA;
    if (idx != 0) {
        if (idx == 1) {
            extraData->splineA.knots[idx] = knot;
        } else {
            extraData->splineA.knots[idx] = knot + extraData->splineA.knots[idx - 1];
        }
    }

    extraData->countA += 1;
}

/**
 * @note Address: 0x80049DC0
 * @note Size: 0x88
 *
 * Appends `point` to splineB and stores the knot after it: `knot` past the
 * previous knot, or `knot` itself while splineA is empty. Sole caller:
 * OpAppendDinoBirdSecondPathPoint.
 */
void AppendDinoBirdSecondPathPoint(Actor *actor, Vec *point, f32 knot) {
    DinoBirdExtraData *extraData = actor->extraData;
    u8 idx;

    extraData->splineB.points[extraData->countB].x = point->x;
    extraData->splineB.points[extraData->countB].y = point->y;
    extraData->splineB.points[extraData->countB].z = point->z;

    if (extraData->countA == 0) {
        extraData->splineB.knots[extraData->countB + 1] = knot;
    } else {
        idx = extraData->countB;
        extraData->splineB.knots[idx + 1] = knot + extraData->splineB.knots[idx];
    }

    extraData->countB += 1;
}

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 *
 * Makes `value` the bird's `lastSegment`, and also appends it to
 * `lastSegmentChoices`, counted by `choiceCount`.
 */
void AddDinoBirdLastSegmentChoice(Actor *actor, s32 value) {
    DinoBirdExtraData *extraData = actor->extraData;
    u8 idx;

    extraData->lastSegment = value;
    idx = extraData->choiceCount;
    extraData->choiceCount = idx + 1;
    extraData->lastSegmentChoices[idx] = value;
}

/**
 * @note Address: 0x80049D80
 * @note Size: 0x20
 *
 * Appends `bubble` to the bird's `parts`, then counts it in `partCount`.
 */
void AddDinoBirdBonusBubble(Actor *actor, Actor *bubble) {
    DinoBirdExtraData *extraData = actor->extraData;

    extraData->parts[extraData->partCount++] = bubble;
}

/* The spline parameter for `time` along a carrier spline of `count` segments:
 * whole segments passed plus the fraction through the current one. The
 * segment index counts up past each knot and wraps to 0 at the loop length,
 * taking that length off the time. A negative segment returns t unset. */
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

/* The carrier's position along its catch spline (spline B). */
static inline f32 GetCarrierSplineBParam(DinoBirdExtraData *ctx) {
    return GetCarrierSplineParam(ctx, &ctx->splineB, ctx->countB, ctx->time);
}

/**
 * @note Address: 0x800497D4
 * @note Size: 0x5AC
 *
 * The Dino-Bird's catching state. It waits for the level player,
 * standing (MOVEMENT_POSE_RESTING) and not MODEL_REWOUND, with a rise of at least 0.03f
 * in its field 0x10, to come within 4.0f (squared flat distance) of the
 * anchor actor: the player is then taken as the rider and its position becomes
 * the home position. On a catch the spline time is rewound to the first knot,
 * the rider goes to MOVEMENT_POSE_CARRIED, the carrier is turned to face the rider's
 * second control point (the flat direction from the rider to it) and given
 * its basis, the second control point is moved to the home position plus
 * the point turned by `pointMtx`, DINO_BIRD_EVENT_CATCH and a sound run, and one of the
 * three `lastSegmentChoices` is picked at random as `lastSegment`; the state
 * becomes 1. Without a catch the rider is dropped, the sound timer counts to
 * 10.0f for a repeating sound, the carrier is marked and the owner
 * flagged 0x10000000, and the carrier follows splineB.
 */
s32 UpdateDinoBirdCatchState(Scene *scene, Actor *actor, DinoBirdExtraData *ctx, ModelExtraData *owner) {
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
        SetMovementPose(ctx->rider, MOVEMENT_POSE_CARRIED);
        ctx->state = DINO_BIRD_STATE_HOOK;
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
        StartActorEvent(carrier, DINO_BIRD_EVENT_CATCH);
        PlaySfxAtPositionB(SFX_DINO_BIRD_CATCH, &ctx->carrier->pos, 50.0f);
        pick = MTRandomSmall() % 5;
        pick = ABS(pick);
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
            PlaySfxAtPositionB(SFX_DINO_BIRD_CALL, &ctx->carrier->pos, 40.0f);
            ctx->soundTimer = 0.0f;
        }
    }
    ctx->flags |= DINO_BIRD_FLAG_RIDE_STARTED;
    owner->flags |= MODEL_PIN_ROOT;
    t = GetCarrierSplineBParam(ctx);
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
 * ticks it starts carrying the rider (flag 2): the rider's FROG_ANIM_AWAY, a
 * sound whose voice is kept in `voice`, and DINO_BIRD_EVENT_TAKE_OFF. When the owner sets
 * 0x80000000 it hands back the flag and rewinds the spline to its start (the
 * first two control points become the home position and the carrier's own),
 * runs DINO_BIRD_EVENT_RIDE and ends in DINO_BIRD_STATE_RIDE with the owner's animSpeed at 1.1f.
 * Until then, if the owner's root moved vertically this frame (rootDelta.y at
 * least 1e-07f in size), the carrier is held at the home position plus the
 * owner's root position turned by `pointMtx`; a carried rider is put on the
 * carrier's attach points as in the other handlers. Returns 0.
 */
s32 UpdateDinoBirdWaitState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, ModelExtraData *owner) {
    Actor *carrier;
    Vec attach[3];
    Vec offset;
    Vec span;

    if (!(ctx->flags & DINO_BIRD_FLAG_LIFTED) && owner->animTime > 0x834) {
        ctx->flags |= DINO_BIRD_FLAG_LIFTED;
        SwitchAnimChannel(ctx->rider, FROG_ANIM_AWAY);
        ctx->voice = PlaySfx(SFX_DINO_BIRD_TAKE_OFF);
        carrier = ctx->carrier;
        StartActorEvent(carrier, DINO_BIRD_EVENT_TAKE_OFF);
    }
    if (owner->flags & MODEL_ANIM_DONE) {
        owner->flags &= ~MODEL_ANIM_HOLD;
        owner->pendingAnim = DINO_BIRD_ANIM_HOLD_FLY;
        ctx->splineA.points[0].x = ctx->home.x;
        ctx->splineA.points[0].y = ctx->home.y;
        ctx->splineA.points[0].z = ctx->home.z;
        ctx->splineA.points[1].x = ctx->carrier->pos.x;
        ctx->splineA.points[1].y = ctx->carrier->pos.y;
        ctx->splineA.points[1].z = ctx->carrier->pos.z;
        ctx->time = ctx->splineA.knots[1];
        ctx->segment = 0;
        carrier = ctx->carrier;
        StartActorEvent(carrier, DINO_BIRD_EVENT_RIDE);
        owner->animSpeed = 1.1f;
        ctx->state = DINO_BIRD_STATE_RIDE;
        return 1;
    }
    if (fabsf(owner->rootDelta.y) >= 1e-07f) {
        offset.x = owner->rootPos.x;
        offset.z = owner->rootPos.y;
        offset.y = owner->rootPos.z;
        RotatePoint(&offset, &offset, ctx->pointMtx);
        AddVec(&ctx->carrier->pos, &offset, &ctx->home);
    }
    if (ctx->flags & DINO_BIRD_FLAG_LIFTED) {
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

/* The carrier's position along its ride spline (spline A). */
static inline f32 GetCarrierSplineAParam(DinoBirdExtraData *ctx) {
    return GetCarrierSplineParam(ctx, &ctx->splineA, ctx->countA, ctx->time);
}

/**
 * @note Address: 0x80048FF4
 * @note Size: 0x4B0
 *
 * The other state handler of the Dino-Bird: while it has a rider and
 * the course has a hazard event slot, it counts 2.0f seconds at a time
 * toward that event (run with the value 4). Past the segment after which the
 * ride is over (`lastSegment`) it switches the carrier to DINO_BIRD_ANIM_HOLD_FLY_FREE, sets
 * the owner's animSpeed to 1.0f and ends in DINO_BIRD_STATE_FINISH_ANIM. Otherwise the spline time is
 * turned into a position as in UpdateDinoBirdState, the carrier is moved
 * there and turned along the move, and the rider (flag 2) is put on the
 * carrier's attach points. Returns 0.
 */
s32 UpdateDinoBirdRideState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, ModelExtraData *owner) {
    Actor *rider = ctx->rider;
    Actor *carrier = ctx->carrier;
    Vec *facing;
    f32 t;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;

    ctx->time += scene->frameDt;
    if (rider != NULL && g_resolvedCourseHandle.courseEventId != 0) {
        ctx->eventTimer += scene->frameDt;
        if (ctx->eventTimer >= 2.0f) {
            StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.courseEventId, COURSE_EVENT_DINO_BIRD_RIDE, 0);
            ctx->eventTimer -= 2.0f;
        }
    }
    t = GetCarrierSplineAParam(ctx);
    if (ctx->segment > ctx->lastSegment) {
        SwitchAnimChannel(ctx->carrier, DINO_BIRD_ANIM_HOLD_FLY_FREE);
        owner->animSpeed = 1.0f;
        owner->flags |= MODEL_ANIM_HOLD;
        ctx->state = DINO_BIRD_STATE_FINISH_ANIM;
        return 1;
    }
    EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, &spline, t);
    carrier->pos.x = spline.x;
    carrier->pos.y = spline.y;
    carrier->pos.z = spline.z;
    SubVec(&delta, &spline, &ctx->prevPos);
    if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
        facing = &carrier->rot[2];
        SubVec(facing, &spline, &ctx->prevPos);
        NormalizeVec3(facing);
        CrossVec(&g_unitAxes[1], facing, &carrier->rot[0]);
        NormalizeVec3(&carrier->rot[0]);
        CrossVec(facing, &carrier->rot[0], &carrier->rot[1]);
        NormalizeVec3(&carrier->rot[1]);
    }
    if (ctx->flags & DINO_BIRD_FLAG_LIFTED) {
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
 *
 * A state handler (returns 1 when the state is over) of a gadget that carries
 * an actor along a looping spline. It advances the spline time; when the
 * owner sets 0x80000000 it hands back the flag and ends in DINO_BIRD_STATE_RETURN. Once the
 * owner's timer passes 0x28A ticks it launches the rider (flag 2) at a speed
 * spread randomly either side of 2.0f, keys the voice off and plays a
 * sound. While still carrying, the rider is put on the gadget's attach points
 * and its basis follows them. The time is then turned into a position on the
 * spline (the segment index counts up as the knots are passed and wraps at
 * the loop length), the carrier is moved there, and its basis is turned to
 * face along the move once that is long enough. Returns 0.
 */
s32 UpdateDinoBirdState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, ModelExtraData *owner) {
    f32 t;
    Vec attach[3];
    Vec spline;
    Vec span;
    Vec delta;
    Vec *rot;

    ctx->time += scene->frameDt;
    if (owner->flags & MODEL_ANIM_DONE) {
        owner->flags &= ~MODEL_ANIM_HOLD;
        owner->pendingAnim = DINO_BIRD_ANIM_HOLD_FLY;
        ctx->state = DINO_BIRD_STATE_RETURN;
        return 1;
    }
    if (owner->animTime > 0x28A && (ctx->flags & DINO_BIRD_FLAG_LIFTED)) {
        f32 speed = 2.0f;

        ctx->flags &= ~DINO_BIRD_FLAG_LIFTED;
        speed += 0.5f * MTRandomFloat() * RandomSign();
        LaunchFrogAlong(ctx->rider, &ctx->carrier->rot[2], speed, -1.0f);
        if (ctx->voice != SND_ID_ERROR) {
            KeyOffSfxVoice(ctx->voice);
        }
        PlaySfxAtPositionB(SFX_FROG_LET_GO_BIRD_WHALE, &ctx->rider->pos, 50.0f);
        StartActorEvent(ctx->carrier, DINO_BIRD_EVENT_LET_GO);
    }
    if (ctx->flags & DINO_BIRD_FLAG_LIFTED) {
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
    t = GetCarrierSplineAParam(ctx);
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

/* DINO_BIRD_STATE_RETURN: moves the carrier back along the spline, letting the rider go at the start. */
static inline void TickDinoBirdReturn(Scene *scene, DinoBirdExtraData *ctx, Vec *spline) {
    f32 t;
    s32 wrapped;
    Vec delta;
    struct {
        Vec *prev;
        Vec *basis;
    } ends;

    wrapped = 0;
    ctx->time += (0, scene->frameDt);
    t = GetCarrierSplineParamWrapped(ctx, &ctx->splineA, CarrierOpenSegmentCount(ctx->countA), ctx->time, &wrapped);
    if (wrapped) {
        ctx->rider = NULL;
        ctx->time = 0.0f;
        ctx->segment = 0;
        SwitchAnimChannel(ctx->carrier, DINO_BIRD_ANIM_FLY);
        ctx->state = DINO_BIRD_STATE_CATCH;
        StartActorEvent(ctx->carrier, DINO_BIRD_EVENT_RESET);
        ctx->eventTimer = 0.0f;
    } else {
        EvaluateLoopingCatmullRomSpline(ctx->countA, ctx->splineA.points, spline, t);
        ctx->carrier->pos.x = spline->x;
        ctx->carrier->pos.y = spline->y;
        ctx->carrier->pos.z = spline->z;
        ends.basis = ctx->carrier->rot;
        ends.prev = &ctx->prevPos;
        SubVec(&delta, spline, ends.prev);
        if (!(ComputeDistance3D(&delta.x) < 1e-07f)) {
            SubVec(&ends.basis[2], spline, ends.prev);
            NormalizeVec3(&ends.basis[2]);
            CrossVec(&g_unitAxes[1], &ends.basis[2], &ends.basis[0]);
            NormalizeVec3(&ends.basis[0]);
            CrossVec(&ends.basis[2], &ends.basis[0], &ends.basis[1]);
            NormalizeVec3(&ends.basis[1]);
        }
    }
}

/**
 * @note Address: 0x8004869C
 * @note Size: 0x454
 *
 * Tick callback of a Dino-Bird (ACTOR_CODE_DINO_BIRD, Bottle Cap #22), which carries an actor along a
 * looping spline; its extra data is the DinoBirdExtraData the state
 * handlers below work on. The carrier actor's animation clock is advanced
 * first. The state picks the handler: DINO_BIRD_STATE_CATCH runs
 * UpdateDinoBirdCatchState; HOOK sets 0x50000000 on the carrier's owner
 * flags, switches it to DINO_BIRD_ANIM_AC and goes to WAIT; WAIT runs
 * UpdateDinoBirdWaitState, then (if that ends its state) RIDE runs
 * UpdateDinoBirdRideState, then (if that ends) FINISH_ANIM runs
 * UpdateDinoBirdState; RETURN moves the carrier back along the spline (two
 * control points short of the end), and on reaching the start lets go of the
 * rider, resets the spline, switches back to DINO_BIRD_ANIM_FLY, runs
 * DINO_BIRD_EVENT_RESET and goes to CATCH. While it holds a
 * rider, each of its `parts` that is closer to the rider than 0.5f
 * plus its own scaled radius hits it (HitBonusBubble). The carrier's position is
 * kept as `prevPos`.
 *
 * The `ends[2]` pointer pair holds the carrier's basis and the previous position.
*/
void TickDinoBird(Scene *scene, Actor *actor) {
    DinoBirdExtraData *ctx = actor->extraData;
    s32 i;
    ModelExtraData *owner = ctx->carrier->extraData;
    Vec spline;
    Vec diff;

    AdvanceAnimTimerAndEvaluate(ctx->carrier, scene->frameDt);
    switch (ctx->state) {
    case DINO_BIRD_STATE_CATCH:
        UpdateDinoBirdCatchState(scene, actor, ctx, owner);
        break;
    case DINO_BIRD_STATE_HOOK:
        owner->flags |= MODEL_ANIM_HOLD | MODEL_PIN_ROOT;
        SwitchAnimChannel(ctx->carrier, DINO_BIRD_ANIM_AC);
        ctx->state = DINO_BIRD_STATE_WAIT;
        break;
    case DINO_BIRD_STATE_WAIT:
        if (UpdateDinoBirdWaitState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case DINO_BIRD_STATE_RIDE:
        if (UpdateDinoBirdRideState(scene, actor, ctx, owner) == 0) {
            break;
        }
    case DINO_BIRD_STATE_FINISH_ANIM:
        UpdateDinoBirdState(scene, actor, ctx, owner);
        break;
    case DINO_BIRD_STATE_RETURN:
        TickDinoBirdReturn(scene, ctx, &spline);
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

/* Takes the level player as the rider if it is standing (MOVEMENT_POSE_RESTING), not MODEL_REWOUND and
 * rising enough, and close enough to the anchor: its position becomes the home position.
 * A player that is not there at all clears the rider; one that is there but not catchable
 * leaves it. */
static s32 CatchLevelPlayer(DinoBirdExtraData *self) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        ModelExtraData *playerExtra = player->extraData;

        if (playerExtra->flags & MODEL_REWOUND) {
            return 0;
        }
        if (playerExtra->pose == MOVEMENT_POSE_RESTING) {
            if (playerExtra->poseParam < 0.03f) {
                return 0;
            }
            if (SquareDistXZ(&self->anchor->pos, &player->pos) < 4.0f) {
                self->home.x = player->pos.x;
                self->home.y = player->pos.y;
                self->home.z = player->pos.z;
                self->rider = player;
                return 1;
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
 * unset, so the spline is evaluated at a leftover value (in practice the
 * frame time).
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
        path = view->followTarget->child->extraData;
        i = path->segment;
        if (((CameraPathExtra *) view->followTarget->child->extraData)->count > i) {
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
