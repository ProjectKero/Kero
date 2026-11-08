/* Black holes: a linked pair of gadgets that swallow the frog at one end
 * and release it at the other, with the hooks the course scripts call. */
#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include <dolphin/mtx.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorAlloc.h"
#include "game/DispatchActorHit.h"
#include "game/BlackHole.h"
#include "game/BlackHoleExtraData.h"
#include "game/AnimationNodeState.h"
#include "game/PairedTimedEventLogs.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/ShapeSkinning.h"
#include "game/Vec3Math.h"
#include "game/FrogMovement.h"
#include "game/SoundPlayback.h"
#include "game/PsVec.h"
#include "game/AlignedMtx44.h"
#include "game/PlainMtx44.h"
#include "game/CameraMatrices.h"
#include "game/EasingAndBasis.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorPool.h"
#include "game/Mtx44.h"
#include "game/MotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"

PairedTimedEventLogs g_pairedTimedEventLogs;

/**
 * @note Address: 0x800776E8
 * @note Size: 0x130
 *
 * Sets up a pair of linked Black Holes (Bottle Cap #28), two mirrored sides: `first` (with helper `firstAux` and
 * the actor `firstTag`) and `second` (with `secondAux` and `secondTag`).
 * `first` and `second` get extraData subtype 0x2E, both sides and their
 * helpers the 0x20 flag, and each side's extra data keeps itself (+0x44),
 * its helper (+0x48), the other side (+0x4C), a child actor per side and
 * helper (+0x50, +0x54), its tag (+0x58), 8 at +0x25 and a float at +0x40.
 * The tags get subtype 0x2F and point back at their side (+0x1C), and the
 * actors each side's extra data names at +0x18 get the other side (+0xD0).
 */
void InitBlackHolePair(Actor *first, Actor *firstAux, Actor *firstTag, Actor *second, Actor *secondAux, Actor *secondTag) {
    BlackHoleExtraData *firstExtra;
    BlackHoleExtraData *secondExtra;
    AnimationNodeState *firstLinked;
    AnimationNodeState *secondLinked;
    BlackHoleTagExtraData *firstTagExtra;
    BlackHoleTagExtraData *secondTagExtra;

    InitCtxSubtypeAndAllocExtraData(first, ACTOR_CODE_BLACK_HOLE);
    InitCtxSubtypeAndAllocExtraData(second, ACTOR_CODE_BLACK_HOLE);
    firstExtra = first->extraData;
    secondExtra = second->extraData;
    firstExtra->dest = first;
    secondExtra->dest = second;
    firstExtra->partB = firstAux;
    secondExtra->partB = secondAux;
    first->flags |= ACTOR_FLAG_NO_FADE;
    second->flags |= ACTOR_FLAG_NO_FADE;
    firstAux->flags |= ACTOR_FLAG_NO_FADE;
    secondAux->flags |= ACTOR_FLAG_NO_FADE;
    firstExtra->logA = AllocShapeFramesAnimation(first);
    secondExtra->logA = AllocShapeFramesAnimation(second);
    firstExtra->logB = AllocShapeFramesAnimation(firstAux);
    secondExtra->logB = AllocShapeFramesAnimation(secondAux);
    firstExtra->partC = firstTag;
    secondExtra->partC = secondTag;
    secondLinked = (secondExtra->anim.shapeChild)->extraData;
    firstLinked = (firstExtra->anim.shapeChild)->extraData;
    firstLinked->u.frames.backLink = first;
    secondLinked->u.frames.backLink = second;
    firstExtra->next = second;
    secondExtra->next = first;
    firstExtra->state = BLACK_HOLE_STATE_RESET;
    secondExtra->state = BLACK_HOLE_STATE_RESET;
    InitCtxSubtypeAndAllocExtraData(firstTag, ACTOR_CODE_BLACK_HOLE_TAG);
    InitCtxSubtypeAndAllocExtraData(secondTag, ACTOR_CODE_BLACK_HOLE_TAG);
    secondTagExtra = secondTag->extraData;
    firstTagExtra = firstTag->extraData;
    firstTagExtra->hole = first;
    secondTagExtra->hole = second;
    firstExtra->launchSpeed = 2.0f;
    secondExtra->launchSpeed = 2.0f;
}

/**
 * @note Address: 0x800776DC
 * @note Size: 0xC
 *
 * Sets the launch speed of the handoff gadget `gadget` (InitBlackHolePair
 * starts it at 2.0).
 */
void SetBlackHoleLaunchSpeed(Actor *gadget, f32 speed) {
    ((BlackHoleExtraData *) gadget->extraData)->launchSpeed = speed;
}

/**
 * @note Address: 0x800776AC
 * @note Size: 0x30
 *
 * Clears g_pairedTimedEventLogs (all but its last word).
 */
void ResetTimedEventLog(void) {
    memset(&g_pairedTimedEventLogs, 0, offsetof(PairedTimedEventLogs, pad84));
}

/**
 * @note Address: 0x8007767C
 * @note Size: 0x30
 *
 * Appends (idA, idB, time) to log 0 of g_pairedTimedEventLogs. Called by
 * OpAddBlackHoleIdleFramePair.
 */
void AddBlackHoleIdleFramePair(Actor *idA, Actor *idB, f32 time) {
    s32 n = g_pairedTimedEventLogs.counts[0];

    g_pairedTimedEventLogs.log0.idsA[n] = idA;
    g_pairedTimedEventLogs.log0.idsB[n] = idB;
    g_pairedTimedEventLogs.log0.times[n] = time;
    g_pairedTimedEventLogs.counts[0]++;
}

/**
 * @note Address: 0x8007764C
 * @note Size: 0x30
 *
 * Appends (idA, idB, time) to log 1 of g_pairedTimedEventLogs. Called by
 * OpAppendPairedTimedEvent1.
 */
void AppendPairedTimedEvent1(Actor *idA, Actor *idB, f32 time) {
    s32 n = g_pairedTimedEventLogs.counts[1];

    g_pairedTimedEventLogs.log1.idsA[n] = idA;
    g_pairedTimedEventLogs.log1.idsB[n] = idB;
    g_pairedTimedEventLogs.log1.times[n] = time;
    g_pairedTimedEventLogs.counts[1]++;
}

/**
 * @note Address: 0x80077274
 * @note Size: 0x3D8
 *
 * A state handler (returns 1 when the state is over) of a gadget that hands
 * the actor it holds on to the next gadget. Past 5.0f seconds the
 * object is given to the next gadget's context (put at the dest actor's
 * position, BLACK_HOLE_EVENT_RECEIVE on it, and it goes to
 * BLACK_HOLE_STATE_RECEIVE) and this gadget goes to BLACK_HOLE_STATE_SENT_WAIT
 * with nothing held. Before 1.0f seconds the object is moved from
 * `from` toward the dest actor along an easing curve, spun about the path
 * direction, and its basis re-orthogonalised. Throughout, the dest actor
 * turns about its own facing and its basis is re-orthogonalised; once the
 * object is within 2.25f (squared) of `actor` the arrival BLACK_HOLE_EVENT_BURST
 * runs, once. Returns 0 until the handoff.
 */
s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    AlignedMtx44 settle;
    AlignedMtx44 tilt;
    Vec dir;
    BlackHoleExtraData *next;
    Vec *basis;
    Vec *facing;
    Vec *up;
    Actor *object;

    ctx->timer += scene->frameDt;
    object = ctx->object;
    if (ctx->timer >= 5.0f) {
        next = ctx->next->extraData;
        next->object = object;
        object->pos = next->dest->pos;
        next->timer = 0.0f;
        StartActorEvent(next->dest, BLACK_HOLE_EVENT_RECEIVE);
        next->state = BLACK_HOLE_STATE_RECEIVE;
        ctx->object = NULL;
        ctx->timer = 0.0f;
        ctx->state = BLACK_HOLE_STATE_SENT_WAIT;
        return 1;
    }
    if (ctx->timer < 1.0f) {
        f32 ease = EvaluateEasingCurve(0, ctx->timer, 1.0f);
        f32 length = ComputeNormalizedDelta(&dir, &ctx->from, &ctx->dest->pos);

        ScaleAddVec(&object->pos, &dir, ease * length, &ctx->from);
        AxisAngleToMtx44(tilt.m, &dir, 18.849556f * scene->frameDt);
        RotateVectors(tilt.m, &object->rot[0], &object->rot[0], 3);
        up = &object->rot[1];
        NormalizeVec3(up);
        facing = &object->rot[2];
        NormalizeVec3(facing);
        CrossVec(up, facing, &object->rot[0]);
        NormalizeVec3(&object->rot[0]);
        CrossVec(facing, &object->rot[0], up);
        NormalizeVec3(up);
    }
    AxisAngleToMtx44(settle.m, &ctx->dest->rot[2], 25.132742f * scene->frameDt);
    RotateVectors(settle.m, &ctx->dest->rot[0], &ctx->dest->rot[0], 3);
    basis = ctx->dest->rot;
    NormalizeVec3(&basis[1]);
    NormalizeVec3(&basis[2]);
    CrossVec(&basis[1], &basis[2], &basis[0]);
    NormalizeVec3(&basis[0]);
    CrossVec(&basis[2], &basis[0], &basis[1]);
    NormalizeVec3(&basis[1]);
    if (SquareDistVec(&object->pos, &actor->pos) <= 2.25f && !(ctx->flags & BLACK_HOLE_FLAG_ARRIVAL_RAN)) {
        StartActorEvent(ctx->dest, BLACK_HOLE_EVENT_BURST);
        ctx->flags |= BLACK_HOLE_FLAG_ARRIVAL_RAN;
    }
    return 0;
}

/**
 * @note Address: 0x80076F48
 * @note Size: 0x2FC
 *
 * The gadget's releasing state (returns 1 when the state is over). Once the
 * state has run 3.0f seconds with an object held, the object is let
 * go: its drop point is the dest actor's facing turned around, its basis is
 * the dest actor's with the first and third rows turned around, and it is
 * launched by LaunchFrog at `launchSpeed` plus a random fraction
 * (Fmodf by 0.5f). The dest actor's BLACK_HOLE_EVENT_LAUNCH and
 * BLACK_HOLE_EVENT_BURST run, the
 * effect actor is released, a sound plays and the gadget goes to BLACK_HOLE_STATE_CLOSING.
 * Otherwise the dest actor turns about its own facing and its basis is
 * re-orthogonalised. Returns 0 until then.
 */
s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    AlignedMtx44 turn;
    Actor *object;
    Vec *basis;

    object = ctx->object;
    ctx->timer += scene->frameDt;
    if (ctx->timer > 3.0f && object != NULL) {
        MotionSweep *part = ((ModelExtraData *) object->extraData)->sweep;
        f32 speed;

        part->anchor = ctx->dest->rot[2];
        part->anchor.x = -part->anchor.x;
        part->anchor.y = -part->anchor.y;
        part->anchor.z = -part->anchor.z;
        speed = ctx->launchSpeed + Fmodf(MTRandomFloat(), 0.5f);
        object->rot[0] = ctx->dest->rot[0];
        object->rot[0].x = -object->rot[0].x;
        object->rot[0].y = -object->rot[0].y;
        object->rot[0].z = -object->rot[0].z;
        object->rot[1] = ctx->dest->rot[1];
        object->rot[2] = ctx->dest->rot[2];
        object->rot[2].x = -object->rot[2].x;
        object->rot[2].y = -object->rot[2].y;
        object->rot[2].z = -object->rot[2].z;
        LaunchFrog(object, 0, speed, -DEG_TO_RAD(30.0f));
        ctx->object = NULL;
        StartActorEvent(ctx->dest, BLACK_HOLE_EVENT_LAUNCH);
        StartActorEvent(ctx->dest, BLACK_HOLE_EVENT_BURST);
        if (ctx->effect != NULL) {
            ReleaseActor(g_scene->actorPool, ctx->effect);
            ctx->effect = NULL;
        }
        PlaySfxAtPositionB(SFX_BLACK_HOLE_EXIT, &actor->pos, 50.0f);
        ctx->timer = 0.0f;
        ctx->state = BLACK_HOLE_STATE_CLOSING;
        return 1;
    }
    AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], -25.132742f * scene->frameDt);
    RotateVectors(turn.m, &ctx->dest->rot[0], &ctx->dest->rot[0], 3);
    basis = ctx->dest->rot;
    NormalizeVec3(&basis[1]);
    NormalizeVec3(&basis[2]);
    CrossVec(&basis[1], &basis[2], &basis[0]);
    NormalizeVec3(&basis[0]);
    CrossVec(&basis[2], &basis[0], &basis[1]);
    NormalizeVec3(&basis[1]);
    return 0;
}

/* Hides the destination and both other parts (flag 4). */
static inline void HideBlackHoleParts(BlackHoleExtraData *ctx) {
    ctx->dest->flags |= ACTOR_FLAG_SOLID;
    ctx->partB->flags |= ACTOR_FLAG_SOLID;
    ctx->partC->flags |= ACTOR_FLAG_SOLID;
}

/* Shows the destination and both other parts again. */
static inline void ShowBlackHoleParts(BlackHoleExtraData *ctx) {
    ctx->dest->flags &= ~ACTOR_FLAG_SOLID;
    ctx->partB->flags &= ~ACTOR_FLAG_SOLID;
    ctx->partC->flags &= ~ACTOR_FLAG_SOLID;
}

/* TickBlackHole, BLACK_HOLE_STATE_ENTER. */
static inline void TickBlackHoleEnter(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    StartActorEvent(ctx->dest, BLACK_HOLE_EVENT_ENTER);
    ctx->timer = 0.0f;
    ctx->state = BLACK_HOLE_STATE_TRANSFER;
}

/* TickBlackHole, BLACK_HOLE_STATE_SENT_WAIT. */
static inline void TickBlackHoleSentWait(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    if (g_levelData->player == NULL) {
        ctx->state = BLACK_HOLE_STATE_RESET;
    }
}

/* TickBlackHole, BLACK_HOLE_STATE_RECEIVE. */
static inline void TickBlackHoleReceive(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    BlackHoleExtraData *next;

    ctx->timer = 0.0f;
    ctx->state = BLACK_HOLE_STATE_RELEASE;
    ShowBlackHoleParts(ctx);
    next = ctx->next->extraData;
    ShowBlackHoleParts(next);
    ctx->effect = SpawnSfxEmitterActor(SFX_BLACK_HOLE_ACTIVE, actor, 20.0f);
}

/* TickBlackHole, BLACK_HOLE_STATE_CLOSING. */
static inline void TickBlackHoleClosing(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    Vec *basis;
    PlainMtx44 turn;

    ctx->timer += scene->frameDt;
    if (ctx->timer >= 1.0f) {
        StartActorEvent(ctx->dest, BLACK_HOLE_EVENT_CLOSED);
        ctx->state = BLACK_HOLE_STATE_CLOSED_WAIT;
        return;
    }
    AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], -25.132742f * (1.0f - ctx->timer) * scene->frameDt);
    RotateVectors(turn.m, &ctx->dest->rot[0], &ctx->dest->rot[0], 3);
    basis = ctx->dest->rot;
    NormalizeVec3(&basis[1]);
    NormalizeVec3(&basis[2]);
    CrossVec(&basis[1], &basis[2], &basis[0]);
    NormalizeVec3(&basis[0]);
    CrossVec(&basis[2], &basis[0], &basis[1]);
    NormalizeVec3(&basis[1]);
}

/* TickBlackHole, BLACK_HOLE_STATE_CLOSED_WAIT. */
static inline void TickBlackHoleClosedWait(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    if (g_levelData->player == NULL) {
        ctx->timer = 0.0f;
        ctx->state = BLACK_HOLE_STATE_RESET;
    }
}

/* TickBlackHole, BLACK_HOLE_STATE_RESET. */
static inline void TickBlackHoleReset(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    PairedTimedEventLog *log;
    PairedTimedEventLogs *logs;
    s32 i;
    BlackHoleExtraData *next;

    ResetAnimationPlayback(ctx->logA);
    ResetAnimationPlayback(ctx->logB);
    logs = &g_pairedTimedEventLogs;
    log = &logs->log0;
    for (i = 0; i < logs->counts[0]; i++) {
        AppendAnimationFrame(ctx->logA, log->idsA[0]->shapeIndex, log->times[0], 0);
        AppendAnimationFrame(ctx->logB, log->idsB[0]->shapeIndex, log->times[0], 0);
        log = (PairedTimedEventLog *) ((u8 *) log + 4);
    }
    SetAnimationFramesRepeats(ctx->logA, -1);
    SetAnimationFramesRepeats(ctx->logB, -1);
    HideBlackHoleParts(ctx);
    next = ctx->next->extraData;
    HideBlackHoleParts(next);
    ctx->flags &= ~BLACK_HOLE_FLAG_ARRIVAL_RAN;
    ctx->resetValue = 0;
    ctx->timer = 0.0f;
    ctx->state = BLACK_HOLE_STATE_IDLE;
}

/**
 * @note Address: 0x80076B50
 * @note Size: 0x3F8
 *
 * Tick callback of an ACTOR_CODE_BLACK_HOLE actor, a gadget that takes the level player's
 * ball on to a second gadget (`next`) and then lets it go. The state picks
 * the step. ENTER runs BLACK_HOLE_EVENT_ENTER on the dest actor and starts
 * the handoff (TRANSFER, UpdateBlackHoleTransfer); SENT_WAIT waits for the
 * level player to be gone (RESET); RECEIVE lowers flag 4 on the gadget's
 * three parts and the next gadget's, starts a sound emitter (kept in
 * `effect`) and goes to RELEASE (UpdateBlackHoleRelease); CLOSING counts to
 * 1.0f seconds while the dest actor turns down, then runs
 * BLACK_HOLE_EVENT_CLOSED (CLOSED_WAIT); CLOSED_WAIT waits for the player to
 * be gone (RESET); RESET copies the paired event logs onto the two log actors,
 * raises flag 4 on all six parts again, clears flag 2 and `resetValue`
 * and goes back to BLACK_HOLE_STATE_IDLE.
 */
void TickBlackHole(Scene *scene, Actor *actor) {
    BlackHoleExtraData *ctx = actor->extraData;

    switch (ctx->state) {
    case BLACK_HOLE_STATE_ENTER:
        TickBlackHoleEnter(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_TRANSFER:
        UpdateBlackHoleTransfer(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_SENT_WAIT:
        TickBlackHoleSentWait(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_RECEIVE:
        TickBlackHoleReceive(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_RELEASE:
        UpdateBlackHoleRelease(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_CLOSING:
        TickBlackHoleClosing(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_CLOSED_WAIT:
        TickBlackHoleClosedWait(scene, actor, ctx);
        break;
    case BLACK_HOLE_STATE_RESET:
        TickBlackHoleReset(scene, actor, ctx);
        break;
    }
}

s32 HitBlackHole(Actor *target, Actor *mover, Vec *moverPos) {

    return 0;

}

/**
 * @note Address: 0x80076994
 * @note Size: 0x1B4
 *
 * Subtype 0x2F hit handler. No-op (returns 0) if g_levelData's own
 * +0x4 flags word has bits 0x820 set, or `target`'s own linked node
 * (extraData->0x1c) is already "done" (linkedExtra->0x25 != 0), or
 * `mover`'s own extraData has flag bit 0x80 set.
 *
 * Links `mover` into the linked node's own extraData (+0x1c) and
 * caches `mover`'s position into +0x34/+0x38/+0x3c, then calls
 * SetMovementPose(mover, MOVEMENT_POSE_CARRIED) and SwitchAnimChannel(mover, FROG_ANIM_AWAY).
 *
 * Computes 2 normalized direction vectors from the cached mover
 * position: one to the linked node's own +0x44 "other" actor's
 * position, one to `mover`'s own extraData +0xEC/0xF0/0xF4 field
 * (each normalized in place), stores their cross product at
 * linkedExtra+0x28, then normalizes that too.
 *
 * Plays SFX_BLACK_HOLE_ENTER (range 50.0f) at
 * `target`'s own position, and if the "other" actor's own flags word
 * has bit 0x800000 set, dispatches an event via StartKeroEvent. Finally
 * marks the linked node's own extraData as "done" (+0x24 bit 1,
 * +0x25 = 1) and returns 1.
 *
 * Called by game/DispatchActorHit.c (subtype 0x2F dispatch).
 */
s32 HitBlackHoleTag(Actor *target, Actor *mover, Vec *moverPos) {
    BlackHoleTagExtraData *targetExtra = target->extraData;
    Actor *linkedNode = targetExtra->hole;
    BlackHoleExtraData *linkedExtra = linkedNode->extraData;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }

    if (linkedExtra->state == BLACK_HOLE_STATE_IDLE) {
        ModelExtraData *moverExtra = mover->extraData;

        if (!(moverExtra->flags & MODEL_REWOUND)) {
            Actor *other;
            Vec delta1;
            Vec delta2;

            linkedExtra->object = mover;
            linkedExtra->from = mover->pos;

            SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
            SwitchAnimChannel(linkedExtra->object, FROG_ANIM_AWAY);

            other = linkedExtra->dest;
            SubVec(&delta1, &linkedExtra->from, &other->pos);
            NormalizeVec3(&delta1);

            SubVec(&delta2, &linkedExtra->from, &moverExtra->prevPos);
            NormalizeVec3(&delta2);

            CrossVec(&delta1, &delta2, &linkedExtra->axis);

            NormalizeVec3(&linkedExtra->axis);

            PlaySfxAtPositionB(SFX_BLACK_HOLE_ENTER, &target->pos, 50.0f);

            {
                Actor *other2 = linkedExtra->dest;
                StartActorEvent(other2, BLACK_HOLE_EVENT_TOUCHED);
            }

            linkedExtra->flags |= BLACK_HOLE_FLAG_PARTNER_STARTED;
            linkedExtra->state = BLACK_HOLE_STATE_ENTER;
            return 1;
        }
    }
    return 0;
}
