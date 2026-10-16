/* Black holes: a linked pair of gadgets that swallow the frog at one end
 * and release it at the other, with the hooks the course scripts call. */
#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorAlloc.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/BlackHole.h"
#include "game/BlackHoleExtraData.h"
#include "game/MotionNodeState.h"
#include <stddef.h>
#include <string.h>
#include "game/PairedTimedEventLogs.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/Scene.h"
#include "game/ShapeSkinning.h"
#include "game/Vec3Math.h"
#include "game/ActorMovement.h"
#include "game/SfxEmitters.h"
#include "game/KeroVM.h"
#include "game/PsVec.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/PlainMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ActorStateContext.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/TransformPoints.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

PairedTimedEventLogs g_pairedTimedEventLogs;

/**
 * @note Address: 0x800776E8
 * @note Size: 0x130
 * @note Match: 100%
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
    MotionNodeState *firstLinked;
    MotionNodeState *secondLinked;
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
    first->flags |= 0x20;
    second->flags |= 0x20;
    firstAux->flags |= 0x20;
    secondAux->flags |= 0x20;
    firstExtra->logA = AllocChildActorWithShapeRecordBuffer(first);
    secondExtra->logA = AllocChildActorWithShapeRecordBuffer(second);
    firstExtra->logB = AllocChildActorWithShapeRecordBuffer(firstAux);
    secondExtra->logB = AllocChildActorWithShapeRecordBuffer(secondAux);
    firstExtra->partC = firstTag;
    secondExtra->partC = secondTag;
    secondLinked = (secondExtra->anim.shapeChild)->extraData;
    firstLinked = (firstExtra->anim.shapeChild)->extraData;
    firstLinked->u.frames.backLink = first;
    secondLinked->u.frames.backLink = second;
    firstExtra->next = second;
    secondExtra->next = first;
    firstExtra->state = 8;
    secondExtra->state = 8;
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Clears g_pairedTimedEventLogs (all but unk84).
 */
void ResetTimedEventLog(void) {
    memset(&g_pairedTimedEventLogs, 0, offsetof(PairedTimedEventLogs, unk84));
}

/**
 * @note Address: 0x8007767C
 * @note Size: 0x30
 * @note Match: 100%
 */
void AddBlackHoleIdleFramePair(Actor *idA, Actor *idB, f32 time) {
    int n = g_pairedTimedEventLogs.counts[0];

    g_pairedTimedEventLogs.log0.idsA[n] = idA;
    g_pairedTimedEventLogs.log0.idsB[n] = idB;
    g_pairedTimedEventLogs.log0.times[n] = time;
    g_pairedTimedEventLogs.counts[0]++;
}

/* One function per log of g_pairedTimedEventLogs: each appends
 * (idA, idB, time) at the log's counter. Sole caller
 * KeroNatives_8002D488. */

/**
 * @note Address: 0x8007764C
 * @note Size: 0x30
 * @note Match: 100%
 */
void AppendPairedTimedEvent1(Actor *idA, Actor *idB, f32 time) {
    int n = g_pairedTimedEventLogs.counts[1];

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
 * position, event 2 on it, its state 4) and this gadget goes to state 3
 * with nothing held. Before 1.0f seconds the object is moved from
 * `from` toward the dest actor along an easing curve, spun about the path
 * direction, and its basis re-orthogonalised. Throughout, the dest actor
 * turns about its own facing and its basis is re-orthogonalised; once the
 * object is within 2.25f (squared) of `actor` the arrival event 5
 * runs, once. Returns 0 until the handoff.
 *
 * NonMatching: retail keeps six callee-saved registers here (the tick and the actor in r26/r27, the basis pointers in r28/r29, the context in r30 and the object in r31) and ours five, so the saved-register numbering and the frame size differ.
 * @note Match: 98.50% (fuzzy) 57 (objcmp) 57 (rawdiff)
 */
s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    AlignedMtx44 settle;
    AlignedMtx44 tilt;
    Vec dir;
    Actor *object;
    Vec *basis;

    ctx->timer += scene->frameDt;
    object = ctx->object;
    if (ctx->timer >= 5.0f) {
        BlackHoleExtraData *next = ctx->next->extraData;

        next->object = object;
        object->pos = next->dest->pos;
        next->timer = 0.0f;
        if (next->dest->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, next->dest->eventIndex, next->dest, 2);
        }
        next->state = 4;
        ctx->object = NULL;
        ctx->timer = 0.0f;
        ctx->state = 3;
        return 1;
    }
    if (ctx->timer < 1.0f) {
        f32 ease = EvaluateEasingCurve(0, ctx->timer, 1.0f);
        f32 dist = ease * ComputeNormalizedDelta(&dir, &ctx->from, &ctx->dest->pos);
        /* Artificial register-allocator perturbation: declaration order only, with no
         * retail source basis. */
        Vec *facing;
        Vec *up;

        ScaleAddVec(&object->pos, &dir, dist, &ctx->from);
        AxisAngleToMtx44(tilt.m, &dir, 18.849556f * scene->frameDt);
        RotateVectors(tilt.m, &object->rot[0], &object->rot[0], 3);
        up = &object->rot[1];
        facing = &object->rot[2];
        NormalizeVec3(up);
        /* Artificial register-allocator perturbation: the same pointer stored again;
         * no retail source basis. */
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
    if (SquareDistVec(&object->pos, &actor->pos) <= 2.25f && !(ctx->flags & 2)) {
        if (ctx->dest->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, ctx->dest->eventIndex, ctx->dest, 5);
        }
        ctx->flags |= 2;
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
 * launched by ResetWalkerForLaunch at `launchSpeed` plus a random fraction
 * (Fmodf by 0.5f). The events 3 and 5 of the dest actor run, the
 * effect actor is released, a sound plays and the gadget goes to state 6.
 * Otherwise the dest actor turns about its own facing and its basis is
 * re-orthogonalised. Returns 0 until then.
 *
 * Byte-identical to retail; the unit stays NonMatching with UpdateBlackHoleTransfer.
 * @note Match: 100%
 */
s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx) {
    AlignedMtx44 turn;
    Actor *object;
    Vec *basis;

    object = ctx->object;
    ctx->timer += scene->frameDt;
    if (ctx->timer > 3.0f && object != NULL) {
        MotionSweep *part = ((RenderSlotExtraData *) object->extraData)->sweep;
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
        ResetWalkerForLaunch(object, 0, speed, -0.5235988f);
        ctx->object = NULL;
        if (ctx->dest->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, ctx->dest->eventIndex, ctx->dest, 3);
        }
        if (ctx->dest->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, ctx->dest->eventIndex, ctx->dest, 5);
        }
        if (ctx->effect != NULL) {
            ReleasePoolNode(g_scene->actorPool, ctx->effect);
            ctx->effect = NULL;
        }
        PlaySfxAtPositionB(0xD5, &actor->pos, 50.0f);
        ctx->timer = 0.0f;
        ctx->state = 6;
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

/**
 * @note Address: 0x80076B50
 * @note Size: 0x3F8
 * @note Match: 100%
 *
 * Tick callback of a code 0x2E actor, a gadget that takes the level player's
 * ball on to a second gadget (`next`) and then lets it go. The state byte picks
 * the step. 1 runs event 1 on the dest actor and starts the handoff (state 2,
 * UpdateBlackHoleTransfer); 3 waits for the level player to be gone (state 8);
 * 4 lowers flag 4 on the gadget's three parts and the next gadget's, starts a
 * sound emitter (kept in `effect`) and goes to 5, the release
 * (UpdateBlackHoleRelease); 6 counts to 1.0f seconds while the dest
 * actor turns down, then runs event 4 (state 7); 7 waits for the player to be
 * gone (state 8); 8 copies the paired event logs onto the two log actors,
 * raises flag 4 on all six parts again, clears flag 2 and the byte at +0x26
 * and goes back to state 0.
 */
void TickBlackHole(Scene *scene, Actor *actor) {
    BlackHoleExtraData *ctx = actor->extraData;

    switch (ctx->state) {
    case 1:
        if (ctx->dest->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, ctx->dest->eventIndex, ctx->dest, 1);
        }
        ctx->timer = 0.0f;
        ctx->state = 2;
        break;
    case 2:
        UpdateBlackHoleTransfer(scene, actor, ctx);
        break;
    case 3:
        if (g_levelData->player == NULL) {
            ctx->state = 8;
        }
        break;
    case 4: {
        BlackHoleExtraData *next;

        ctx->timer = 0.0f;
        ctx->state = 5;
        ctx->dest->flags &= ~4;
        ctx->partB->flags &= ~4;
        ctx->partC->flags &= ~4;
        next = ctx->next->extraData;
        next->dest->flags &= ~4;
        next->partB->flags &= ~4;
        next->partC->flags &= ~4;
        ctx->effect = SpawnSfxEmitterActor(0xD3, actor, 20.0f);
        break;
    }
    case 5:
        UpdateBlackHoleRelease(scene, actor, ctx);
        break;
    case 6: {
        PlainMtx44 turn;
        Vec *basis;

        ctx->timer += scene->frameDt;
        if (ctx->timer >= 1.0f) {
            if (ctx->dest->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, ctx->dest->eventIndex, ctx->dest, 4);
            }
            ctx->state = 7;
            break;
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
        break;
    }
    case 7:
        if (g_levelData->player == NULL) {
            ctx->timer = 0.0f;
            ctx->state = 8;
        }
        break;
    case 8: {
        BlackHoleExtraData *next;
        s32 i;
        PairedTimedEventLogs *logs;
        PairedTimedEventLog *log;

        ResetMotionPlayback(ctx->logA);
        ResetMotionPlayback(ctx->logB);
        logs = &g_pairedTimedEventLogs;
        log = &logs->log0;
        for (i = 0; i < logs->counts[0]; i++) {
            AppendMotionFrame(ctx->logA, log->idsA[0]->shapeIndex, log->times[0], 0);
            AppendMotionFrame(ctx->logB, log->idsB[0]->shapeIndex, log->times[0], 0);
            log = (PairedTimedEventLog *) ((u8 *) log + 4);
        }
        SetMotionFramesRepeats(ctx->logA, -1);
        SetMotionFramesRepeats(ctx->logB, -1);
        ctx->dest->flags |= 4;
        ctx->partB->flags |= 4;
        ctx->partC->flags |= 4;
        next = ctx->next->extraData;
        next->dest->flags |= 4;
        next->partB->flags |= 4;
        next->partC->flags |= 4;
        ctx->flags &= ~2;
        ctx->unk26 = 0;
        ctx->timer = 0.0f;
        ctx->state = 0;
        break;
    }
    }
}

/**
 * @note Match: 100%
 */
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
 * SetMovementPose(mover, 8) and SwitchAnimChannel(mover, 0x10).
 *
 * Computes 2 normalized direction vectors from the cached mover
 * position: one to the linked node's own +0x44 "other" actor's
 * position, one to `mover`'s own extraData +0xEC/0xF0/0xF4 field
 * (each normalized in place), stores their cross product at
 * linkedExtra+0x28, then normalizes that too.
 *
 * Plays a fixed sound effect (id 0xD4, volume 50.0f) at
 * `target`'s own position, and if the "other" actor's own flags word
 * has bit 0x800000 set, dispatches an event via StartKeroEvent. Finally
 * marks the linked node's own extraData as "done" (+0x24 bit 1,
 * +0x25 = 1) and returns 1.
 *
 * Only confirmed caller: game/DispatchActorHit.c (subtype 0x2F dispatch).
 *
 * @note Match: 100%
 */
s32 HitBlackHoleTag(Actor *target, Actor *mover, Vec *moverPos) {
    BlackHoleTagExtraData *targetExtra = target->extraData;
    Actor *linkedNode = targetExtra->hole;
    BlackHoleExtraData *linkedExtra = linkedNode->extraData;

    if (g_levelData->flags & 0x820) {
        return 0;
    }

    if (linkedExtra->state == 0) {
        RenderSlotExtraData *moverExtra = mover->extraData;

        if (!(moverExtra->flags & 0x80)) {
            Actor *other;
            Vec delta1;
            Vec delta2;

            linkedExtra->object = mover;
            linkedExtra->from = ((Actor *) mover)->pos;

            SetMovementPose((Actor *) mover, 8);
            SwitchAnimChannel(linkedExtra->object, 0x10);

            other = linkedExtra->dest;
            SubVec(&delta1, &linkedExtra->from, &other->pos);
            NormalizeVec3(&delta1);

            SubVec(&delta2, &linkedExtra->from, &moverExtra->prevPos);
            NormalizeVec3(&delta2);

            CrossVec(&delta1, &delta2, &linkedExtra->axis);

            NormalizeVec3(&linkedExtra->axis);

            PlaySfxAtPositionB(0xD4, &target->pos, 50.0f);

            {
                Actor *other2 = linkedExtra->dest;
                if (other2->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, other2->eventIndex, (void *) other2, 0);
                }
            }

            linkedExtra->flags |= 1;
            linkedExtra->state = 1;
            return 1;
        }
    }
    return 0;
}
