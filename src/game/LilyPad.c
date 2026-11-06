#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/LilyPad.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/ActorMovement.h"
#include "game/AllocAnimationNode.h"
#include "game/KeroVM.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SoundPlayback.h"
#include "game/MathConstants.h"
#include "game/PsVec.h"
#include "game/LilyPadExtraData.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/CameraMatrices.h"
#include "game/EasingAndBasis.h"
#include "game/Mtx44.h"
#include "game/TrigPoly.h"
#include "game/AlignedMtx44.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x8005426C
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Makes `actor` a Lily Pad (ACTOR_CODE_LILY_PAD) with the given fling speed,
 * swing angle and the durations of the swing and the swing back; the state is
 * cleared, the actor is flagged 0x20, and its basis rows are saved in baseRot.
 */
void InitLilyPad(Actor *actor, f32 launchSpeed, f32 swingAngle, f32 duration, f32 settleDuration) {
    LilyPadExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_LILY_PAD);
    extra = actor->extraData;
    extra->state = LILY_PAD_STATE_IDLE;
    extra->launchSpeed = launchSpeed;
    extra->duration = duration;
    extra->settleDuration = settleDuration;
    extra->swingAngle = swingAngle;

    actor->flags |= ACTOR_FLAG_NO_FADE;

    extra->baseRot[0].x = actor->rot[0].x;
    extra->baseRot[0].y = actor->rot[0].y;
    extra->baseRot[0].z = actor->rot[0].z;
    extra->baseRot[1].x = actor->rot[1].x;
    extra->baseRot[1].y = actor->rot[1].y;
    extra->baseRot[1].z = actor->rot[1].z;
    extra->baseRot[2].x = actor->rot[2].x;
    extra->baseRot[2].y = actor->rot[2].y;
    extra->baseRot[2].z = actor->rot[2].z;
}

/**
 * @note Address: 0x80053FE0
 * @note Size: 0x28C
 * @note Match: 100%
 *
 * The Lily Pad's swing out (see HitLilyPad): the pad turns its
 * `rider` about `extra->axis` and Y by the eased fraction of the swing's
 * total angles, the rider's own basis and position following. Once the
 * timer reaches the duration it runs the actor's event 2, turns the
 * actor's saved basis and axis a final time by the whole Y turn, copies
 * the rider's basis and moves the rider's offset about the actor by the same
 * turn, and sets LILY_PAD_STATE_WOBBLE. Always returns 1.
 */
s32 TickLilyPadSwingOut(Scene *scene, Actor *actor, LilyPadExtraData *extra) {
    Actor *rider = extra->rider;
    AlignedMtx44 both;
    AlignedMtx44 turn;
    AlignedMtx44 shift;
    AlignedMtx44 axisMtx;
    AlignedMtx44 yMtx;
    Vec moved;
    Vec delta;
    f32 t;

    extra->timer += scene->frameDt;
    if (extra->timer >= extra->duration) {
        extra->timer = 0.0f;
        StartActorEvent(actor, LILY_PAD_EVENT_SWING_TURN);
        RotYToMtx44(turn.m, extra->turn);
        RotateVectors(turn.m, extra->riderStartRot, extra->baseRot, 3);
        extra->riderRot[0].x = rider->rot[0].x;
        extra->riderRot[0].y = rider->rot[0].y;
        extra->riderRot[0].z = rider->rot[0].z;
        extra->riderRot[1].x = rider->rot[1].x;
        extra->riderRot[1].y = rider->rot[1].y;
        extra->riderRot[1].z = rider->rot[1].z;
        extra->riderRot[2].x = rider->rot[2].x;
        extra->riderRot[2].y = rider->rot[2].y;
        extra->riderRot[2].z = rider->rot[2].z;
        RotYToMtx44(turn.m, extra->turn);
        RotatePoint(&extra->axis, &extra->axis, turn.m);
        Mtx44Identity(shift.m);
        shift.m[3][0] = -actor->pos.x;
        shift.m[3][1] = -actor->pos.y;
        shift.m[3][2] = -actor->pos.z;
        ConcatMtx44(turn.m, shift.m, turn.m);
        shift.m[3][0] = actor->pos.x;
        shift.m[3][1] = actor->pos.y;
        shift.m[3][2] = actor->pos.z;
        ConcatMtx44(turn.m, turn.m, shift.m);
        TransformPoint(&extra->riderOffset, &extra->riderOffset, turn.m);
        extra->state = LILY_PAD_STATE_WOBBLE;
        return 1;
    }
    t = EvaluateEasingCurve(1, extra->timer, extra->duration);
    AxisAngleToMtx44(axisMtx.m, &extra->axis, extra->swingAngle * t);
    RotYToMtx44(yMtx.m, extra->turn * t);
    ConcatMtx44(both.m, axisMtx.m, yMtx.m);
    RotateVectors(both.m, actor->rot, extra->riderStartRot, 3);
    actor->flags |= ACTOR_FLAG_ROTATED;
    SubVec(&delta, &extra->riderOffset, &actor->pos);
    TransformPoint(&moved, &delta, both.m);
    AddVec(&rider->pos, &actor->pos, &moved);
    RotateVectors(both.m, rider->rot, extra->riderRot, 3);
    rider->flags |= ACTOR_FLAG_ROTATED;
    return 1;
}

/**
 * @note Address: 0x80053D78
 * @note Size: 0x268
 * @note Match: 100%
 *
 * LILY_PAD_STATE_WOBBLE of TickLilyPad: the wobble after the swing. Returns 1 once
 * `timer` exceeds seven settle durations, after resetting it and moving to
 * LILY_PAD_STATE_SETTLE; otherwise returns 0.
 *
 * Once the wave's angle passes pi while the rider is still held (`flags`
 * bit 0), fires event 3, sets the rider's sweep anchor to its facing on the
 * ground plane, launches it (ResetWalkerForLaunch, at -pi/4) and lets it go.
 *
 * Every frame it rocks the actor about `axis` by a fading oscillation
 * (two nested SinPoly calls) scaled by `swingAngle`, turning the basis it
 * started with; while the rider is held, the rider's position and basis
 * turn with it about the actor's position. Then `timer` advances by the
 * frame time.
 */
s32 TickLilyPadWobble(Scene *scene, Actor *actor, LilyPadExtraData *rec) {
    Actor *linked;
    f32 threshold = 7.0f * rec->settleDuration;

    if (rec->timer > threshold) {
        rec->timer = 0.0f;
        rec->state = LILY_PAD_STATE_SETTLE;
        return 1;
    }

    {
        f32 t = rec->timer / rec->settleDuration;
        f32 angle = 3.1415927f * t / 2.0f + 1.5707964f;

        linked = rec->rider;

        if (angle > 3.1415927f && (rec->flags & LILY_PAD_FLAG_RIDER_ATTACHED) != 0) {
            MotionSweep *sub;

            StartActorEvent(actor, LILY_PAD_EVENT_RELEASE);

            sub = ((ModelExtraData *) rec->rider->extraData)->sweep;
            sub->anchor.x = linked->rot[2].x;
            sub->anchor.y = 0.0f;
            sub->anchor.z = linked->rot[2].z;
            ResetWalkerForLaunch(linked, 0, rec->launchSpeed, -0.7853982f);
            rec->flags &= ~LILY_PAD_FLAG_RIDER_ATTACHED;
            rec->rider = NULL;
        }
    }

    {
        AlignedMtx44 axisMtx;
        f32 t2 = rec->timer / rec->settleDuration;
        f32 s1 = SinPoly(t2);
        f32 s2 = SinPoly(3.1415927f * s1 / 2.0f + 1.5707964f);
        f32 progress = rec->timer / threshold;
        f32 rotAngle = 2.0f * (s2 - 0.5f);

        rotAngle *= 1.0f - progress;
        rotAngle = rec->swingAngle * rotAngle;

        AxisAngleToMtx44(axisMtx.m, &rec->axis, rotAngle);
        RotateVectors(axisMtx.m, actor->rot, rec->riderStartRot, 3);
        actor->flags |= ACTOR_FLAG_ROTATED;

        if (rec->flags & LILY_PAD_FLAG_RIDER_ATTACHED) {
            AlignedMtx44 negTranslate;
            AlignedMtx44 posTranslate;
            AlignedMtx44 combined;
            Mtx44Identity(negTranslate.m);
            Mtx44Identity(posTranslate.m);
            negTranslate.m[3][0] = -actor->pos.x;
            negTranslate.m[3][1] = -actor->pos.y;
            negTranslate.m[3][2] = -actor->pos.z;
            posTranslate.m[3][0] = actor->pos.x;
            posTranslate.m[3][1] = actor->pos.y;
            posTranslate.m[3][2] = actor->pos.z;

            ConcatMtx44(combined.m, negTranslate.m, axisMtx.m);
            ConcatMtx44(negTranslate.m, combined.m, posTranslate.m);

            TransformPoint(&linked->pos.x, &rec->riderOffset, negTranslate.m);
            RotateVectors(axisMtx.m, linked->rot, rec->riderRot, 3);
            linked->flags |= ACTOR_FLAG_ROTATED;
        }
    }

    rec->timer += ((Scene *) scene)->frameDt;
    return 0;
}

/* Seconds left before the lily pad's timer reaches its 3-second limit. */
inline f32 LilyPadRemainingTime(LilyPadExtraData *extra) {
    return 3.0f - extra->timer;
}

/* TickLilyPad, LILY_PAD_STATE_SWING_BACK. */
static inline void TickLilyPadSwingBack(Scene *scene, Actor *actor, LilyPadExtraData *extra) {
    Actor *rider;
    Mtx44 turn;
    Mtx44 negShift;
    Mtx44 posShift;
    Mtx44 both;

    rider = extra->rider;
    extra->timer += scene->frameDt;
    if (extra->timer >= extra->settleDuration) {
        StartActorEvent(actor, LILY_PAD_EVENT_SWING_TURN);
        extra->riderStartRot[0].x = actor->rot[0].x;
        extra->riderStartRot[0].y = actor->rot[0].y;
        extra->riderStartRot[0].z = actor->rot[0].z;
        extra->riderStartRot[1].x = actor->rot[1].x;
        extra->riderStartRot[1].y = actor->rot[1].y;
        extra->riderStartRot[1].z = actor->rot[1].z;
        extra->riderStartRot[2].x = actor->rot[2].x;
        extra->riderStartRot[2].y = actor->rot[2].y;
        extra->riderStartRot[2].z = actor->rot[2].z;
        extra->timer = 0.0f;
        extra->state = LILY_PAD_STATE_RELEASE;
        return;
    }
    AxisAngleToMtx44(turn, &extra->axis, -extra->swingAngle * EvaluateEasingCurve(2, extra->timer, extra->settleDuration));
    RotateVectors(turn, actor->rot, extra->riderStartRot, 3);
    actor->flags |= ACTOR_FLAG_ROTATED;
    Mtx44Identity(negShift);
    Mtx44Identity(posShift);
    negShift[3][0] = -actor->pos.x;
    negShift[3][1] = -actor->pos.y;
    negShift[3][2] = -actor->pos.z;
    posShift[3][0] = actor->pos.x;
    posShift[3][1] = actor->pos.y;
    posShift[3][2] = actor->pos.z;
    ConcatMtx44(both, negShift, turn);
    ConcatMtx44(negShift, both, posShift);
    TransformPoint(&rider->pos, &extra->riderOffset, negShift);
    RotateVectors(turn, rider->rot, extra->riderRot, 3);
    rider->flags |= ACTOR_FLAG_ROTATED;
}

/* TickLilyPad, LILY_PAD_STATE_RELEASE. */
static inline void TickLilyPadRelease(Scene *scene, Actor *actor, LilyPadExtraData *extra) {
    Actor *rider;
    Mtx44 oscillation;
    f32 remaining;
    f32 fade;
    f32 wave;

    rider = extra->rider;
    if (extra->flags & LILY_PAD_FLAG_RIDER_ATTACHED) {
        MotionSweep *riderRecord;

        StartActorEvent(actor, LILY_PAD_EVENT_RELEASE);
        riderRecord = ((ModelExtraData *) extra->rider->extraData)->sweep;
        riderRecord->anchor.x = rider->rot[2].x;
        riderRecord->anchor.y = 0.0f;
        riderRecord->anchor.z = rider->rot[2].z;
        ResetWalkerForLaunch(rider, 0, extra->launchSpeed, -0.7853982f);
        extra->flags &= 0xFFFE;
        extra->rider = NULL;
    }
    extra->timer += scene->frameDt;
    remaining = LilyPadRemainingTime(extra);
    if (remaining <= 0.0f) {
        extra->timer = 0.0f;
        extra->state = LILY_PAD_STATE_SETTLE;
        return;
    }
    fade = remaining / 3.0f;
    wave = SinPoly(5.0f * extra->timer);
    fade *= wave;
    AxisAngleToMtx44(oscillation, &extra->axis, -extra->swingAngle * fade);
    RotateVectors(oscillation, actor->rot, extra->riderStartRot, 3);
    actor->flags |= ACTOR_FLAG_ROTATED;
}

/* TickLilyPad, LILY_PAD_STATE_SETTLE. */
static inline void TickLilyPadSettle(Scene *scene, Actor *actor, LilyPadExtraData *extra) {
    Mtx44 back;

    extra->timer += scene->frameDt;
    if (extra->timer >= 1.5f) {
        actor->rot[0].x = extra->baseRot[0].x;
        actor->rot[0].y = extra->baseRot[0].y;
        actor->rot[0].z = extra->baseRot[0].z;
        actor->rot[1].x = extra->baseRot[1].x;
        actor->rot[1].y = extra->baseRot[1].y;
        actor->rot[1].z = extra->baseRot[1].z;
        actor->rot[2].x = extra->baseRot[2].x;
        actor->rot[2].y = extra->baseRot[2].y;
        actor->rot[2].z = extra->baseRot[2].z;
        extra->timer = 0.0f;
        extra->state = LILY_PAD_STATE_IDLE;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, LILY_PAD_EVENT_SETTLED);
            return;
        }
    } else {
        RotYToMtx44(back, extra->turn * (1.0f - extra->timer / 1.5f));
        RotateVectors(back, actor->rot, extra->baseRot, 3);
        actor->flags |= ACTOR_FLAG_ROTATED;
        return;
    }
}

/**
 * @note Address: 0x80053970
 * @note Size: 0x408
 * @note Match: 100%
 *
 * Per-frame update of a Lily Pad (code 0x04): it dips and swings under the
 * frog and flings it, by the state in its extra data, one helper per state
 * (as in the PS2 build). SWING_BACK swings the rider back
 * the other way until the settle time is up, then fires event 2 and goes to
 * RELEASE. RELEASE lets the rider go (event 3, ResetWalkerForLaunch), then rocks the
 * actor with a fading oscillation until its time is up and goes to SETTLE.
 * SETTLE turns the actor back to the basis it started with, fires event 4
 * and goes to IDLE.
 */
void TickLilyPad(Scene *scene, Actor *actor) {
    LilyPadExtraData *extra = actor->extraData;

    switch (extra->state) {
    case LILY_PAD_STATE_SWING_OUT:
        TickLilyPadSwingOut(scene, actor, extra);
        return;
    case LILY_PAD_STATE_WOBBLE:
        TickLilyPadWobble(scene, actor, extra);
        return;
    case LILY_PAD_STATE_SWING_BACK:
        TickLilyPadSwingBack(scene, actor, extra);
        return;
    case LILY_PAD_STATE_RELEASE:
        TickLilyPadRelease(scene, actor, extra);
        return;
    case LILY_PAD_STATE_SETTLE:
        TickLilyPadSettle(scene, actor, extra);
        return;
    }
}

/**
 * @note Address: 0x80053664
 * @note Size: 0x30C
 * @note Match: 100%
 *
 * A frog lands on a Lily Pad (code 0x04); `moverPos` is unused.
 *
 * Fails (returns 0) if `mover`'s own `extraData->0x0` bit `0x80` is
 * set, or `g_levelData->0x4` has bits `0x820` set, or `target`'s own
 * `extraData->0x34` is already non-zero, or `mover`'s own
 * `extraData->0x7a` state isn't 6, 14, or 15. Otherwise:
 * `SetMovementPose(mover, MOVEMENT_POSE_CARRIED)`, computes a normalized rotation axis (a real
 * Gekko paired-single cross-product shuffle between `mover`'s and
 * `target`'s own position deltas and `g_unitAxes[1]`, same idiom as
 * game/ActorMovement.c's own documented cross-product
 * block) into `target`'s own `+0x28/+0x2c/+0x30`, then picks a base
 * angle (+-pi/2, via a dot-product-style sign test against `target`'s
 * own `+0x44/+0x48/+0x4c` and the cross-product's own pre-normalize
 * value) and adds a random jitter (`(MTRandomSmall() % 5) *
 * RandomSign()` degrees, converted to radians) to it, storing the
 * result into `target->0x24`. Forwards event 1 to `target` (flags bit
 * `0x800000` gate), then overwrites a large block of `target`'s own
 * `extraData` fields (`+0x6c/+0x70/+0x74/+0x78/+0x7c/+0x80/+0x84/+0x88/
 * +0x8c` from `target`'s own pre-overwrite `+0x48/+0x4c/+0x50/+0x54/
 * +0x58/+0x5c/+0x60/+0x64/+0x68`, and `+0x90/+0x94/+0x98/+0x9c/+0xa0/
 * +0xa4/+0xa8/+0xac/+0xb0/+0xb4/+0xb8/+0xbc` from `mover`'s own
 * `+0x38..+0x64`), sets `target->0x20` to 0.0f, sets flag bit `0x1` on
 * `target->0x36`, caches `mover` into `target->0x1c`, sets
 * `target->0x34` to 1, plays SFX `0x11c` at `target`'s own
 * position (`+0x38`) with the fixed extra float `20.0f`, and returns 1.
 *
 * The axis is `g_unitAxes[1] x (mover - target)` (SubVec/CrossVec); the
 * base angle is +pi/2 when that vector's dot with `target`'s own +0x44 axis
 * is positive, -pi/2 otherwise.
 *
 */
s32 HitLilyPad(Actor *target, Actor *mover, Vec *moverPos) {
    ModelExtraData *moverExtra = mover->extraData;
    LilyPadExtraData *targetExtra;
    f32 zero;

    if (moverExtra->flags & MODEL_REWOUND) {
        return 0;
    }
    targetExtra = target->extraData;
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (targetExtra->state != LILY_PAD_STATE_IDLE) {
        return 0;
    }
    if (moverExtra->pose == MOVEMENT_POSE_RESTING || moverExtra->pose == MOVEMENT_POSE_LAND_PROBED || moverExtra->pose == MOVEMENT_POSE_LAND_PATH_END) {
        SetMovementPose(mover, MOVEMENT_POSE_CARRIED);

        {
            Vec diff;
            Vec axis;
            Vec heading;
            f32 baseAngle;
            f32 jitterDeg;

            SubVec(&diff, &mover->pos, &target->pos);
            CrossVec(&g_unitAxes[1], &diff, &axis);
            NormalizeVec3(&axis);
            targetExtra->axis.x = axis.x;
            targetExtra->axis.y = axis.y;
            targetExtra->axis.z = axis.z;
            zero = 0.0f;

            heading.x = target->rot[0].x;
            heading.y = target->rot[0].y;
            heading.z = target->rot[0].z;
            if (zero + DotVec(&heading, &diff) > zero) {
                baseAngle = (PI_F / 2.0f);
            } else {
                baseAngle = -(PI_F / 2.0f);
            }

            jitterDeg = ((MTRandomSmall() % 5) * RandomSign());
            targetExtra->turn = baseAngle + jitterDeg * 3.1415927410125732f / 180.0f;
        }

        StartActorEvent(target, LILY_PAD_EVENT_LANDED);

        targetExtra->riderStartRot[0] = targetExtra->baseRot[0];
        targetExtra->riderStartRot[1] = targetExtra->baseRot[1];
        targetExtra->riderStartRot[2] = targetExtra->baseRot[2];
        targetExtra->riderOffset = mover->pos;
        targetExtra->riderRot[0] = mover->rot[0];
        targetExtra->riderRot[1] = mover->rot[1];
        targetExtra->riderRot[2] = mover->rot[2];

        targetExtra->timer = zero;
        targetExtra->flags |= LILY_PAD_FLAG_RIDER_ATTACHED;
        targetExtra->rider = mover;
        targetExtra->state = LILY_PAD_STATE_SWING_OUT;
        PlaySfxAtPositionB(SFX_LILY_PAD_LAND, &target->pos, 20.0f);
        return 1;
    }
    return 0;
}
