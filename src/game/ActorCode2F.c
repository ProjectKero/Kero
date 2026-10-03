#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/RenderSlotAnim.h"
#include "game/Vec3NormalizeH.h"
#include "game/FireActorMovementEvent.h"
#include "game/HitActorCode2F.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/StartActorEvent.h"
#include "game/PsVec.h"
/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/TickActorCode2E.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/PlainMtx44.h"
#include "game/PairedTimedEventLogs.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/ActorStateContext.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Fmodf.h"
#include "game/MTRandomFloat.h"
#include "game/PoolNodeList.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/GadgetHandoffContext.h"
#include "game/RotateVectors.h"
#include "game/SharedConstants.h"
#include "game/UpdateGadgetHandoffState.h"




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
 * FireActorMovementEvent(mover, 8) and SwitchAnimChannel(mover, 0x10).
 *
 * Computes 2 normalized direction vectors from the cached mover
 * position: one to the linked node's own +0x44 "other" actor's
 * position, one to `mover`'s own extraData +0xEC/0xF0/0xF4 field
 * (each normalized in place), stores their cross product at
 * linkedExtra+0x28, then normalizes that too.
 *
 * Plays a fixed sound effect (id 0xD4, volume 50.0f) at
 * `target`'s own position, and if the "other" actor's own flags word
 * has bit 0x800000 set, dispatches an event via StartActorEvent. Finally
 * marks the linked node's own extraData as "done" (+0x24 bit 1,
 * +0x25 = 1) and returns 1.
 *
 * Only confirmed caller: game/DispatchActorHit.c (subtype 0x2F dispatch).
 *
 * @note Match: 100% (TRUE)
 */
s32 HitActorCode2F(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *targetExtra = *(u8 **) ((u8 *) target + 0x74);
    void *linkedNode = *(void **) (targetExtra + 0x1c);
    u8 *linkedExtra = *(u8 **) ((u8 *) linkedNode + 0x74);

    if (g_levelData->flags & 0x820) {
        return 0;
    }

    if (linkedExtra[0x25] == 0) {
        u8 *moverExtra = *(u8 **) ((u8 *) mover + 0x74);

        if (!(*(u32 *) moverExtra & 0x80)) {
            Actor *other;
            Vec delta1;
            Vec delta2;

            *(void **) (linkedExtra + 0x1c) = mover;
            *(Vec *) (linkedExtra + 0x34) = ((Actor *) mover)->pos;

            FireActorMovementEvent((Actor *) mover, 8);
            SwitchAnimChannel((Actor *) *(void **) (linkedExtra + 0x1c), 0x10);

            other = *(Actor **) (linkedExtra + 0x44);
            SubVec(&delta1, (Vec *) (linkedExtra + 0x34), &other->pos);
            NormalizeVec3(&delta1);

            SubVec(&delta2, (Vec *) (linkedExtra + 0x34), (Vec *) (moverExtra + 0xEC));
            NormalizeVec3(&delta2);

            CrossVec(&delta1, &delta2, (Vec *) (linkedExtra + 0x28));

            NormalizeVec3(linkedExtra + 0x28);

            PlaySfxAtPositionB(0xD4, (u8 *) target + 0x38, 50.0f);

            {
                Actor *other2 = *(Actor **) (linkedExtra + 0x44);
                if (other2->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, other2->unk18, (void *) other2, 0);
                }
            }

            linkedExtra[0x24] |= 1;
            linkedExtra[0x25] = 1;
            return 1;
        }
    }
    return 0;
}

s32 HitActorCode2E(Actor *target, Actor *mover, Vec *moverPos) {

    return 0;

}

/**
 * @note Address: 0x80076B50
 * @note Size: 0x3F8
 *
 * Tick callback of a code 0x2E actor, a gadget that takes the level player's
 * ball on to a second gadget (`next`) and then lets it go. The state byte picks
 * the step. 1 runs event 1 on the dest actor and starts the handoff (state 2,
 * UpdateGadgetHandoffState); 3 waits for the level player to be gone (state 8);
 * 4 lowers flag 4 on the gadget's three parts and the next gadget's, starts a
 * sound emitter (kept in `effect`) and goes to 5, the release
 * (UpdateGadgetReleaseState); 6 counts to 1.0f seconds while the dest
 * actor turns down, then runs event 4 (state 7); 7 waits for the player to be
 * gone (state 8); 8 copies the paired event logs onto the two log actors,
 * raises flag 4 on all six parts again, clears flag 2 and the byte at +0x26
 * and goes back to state 0.
 *
 * NonMatching: its jump table is retail's (jumptable_8016CCF0, in sweep_data_8016C628), and in state 6 retail loads the timer and 1.0f in a different order.
 */
void TickActorCode2E(ActorTick *tick, Actor *actor) {
    GadgetHandoffContext *ctx = actor->extraData;

    switch (ctx->state) {
    case 1:
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 1);
        }
        ctx->timer = 0.0f;
        ctx->state = 2;
        break;
    case 2:
        UpdateGadgetHandoffState(tick, actor, ctx);
        break;
    case 3:
        if (g_levelData->player == NULL) {
            ctx->state = 8;
        }
        break;
    case 4: {
        GadgetHandoffContext *next;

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
        UpdateGadgetReleaseState(tick, actor, ctx);
        break;
    case 6: {
        PlainMtx44 turn;
        Vec *basis;

        ctx->timer = ctx->timer + tick->dt;
        if (ctx->timer >= 1.0f) {
            if (ctx->dest->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 4);
            }
            ctx->state = 7;
            break;
        }
        AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], -25.132742f * (1.0f - ctx->timer) * tick->dt);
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
        GadgetHandoffContext *next;
        s32 i;
        PairedTimedEventLogs *logs = &g_pairedTimedEventLogs;
        PairedTimedEventLog *log = &logs->log0;

        fn_8002F588(ctx->logA);
        fn_8002F588(ctx->logB);
        for (i = 0; i < logs->counts[0]; i++) {
            AppendActorHistoryEntry(ctx->logA, log->idsA[0]->param2, 0, log->times[0]);
            AppendActorHistoryEntry(ctx->logB, log->idsB[0]->param2, 0, log->times[0]);
            log = (PairedTimedEventLog *) ((u8 *) log + 4);
        }
        SetActorExtraDataShortField0x28(ctx->logA, -1);
        SetActorExtraDataShortField0x28(ctx->logB, -1);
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
 * Byte-identical to retail; the unit stays NonMatching with UpdateGadgetHandoffState.
 */
s32 UpdateGadgetReleaseState(ActorTick *tick, Actor *actor, GadgetHandoffContext *ctx) {
    AlignedMtx44 turn;
    Actor *object;
    Vec *basis;

    object = ctx->object;
    ctx->timer = ctx->timer + tick->dt;
    if (ctx->timer > 3.0f && object != NULL) {
        CarriedPart *part = ((CarriedExtraData0x110 *) object->extraData)->part;
        f32 speed;

        part->dropPoint = ctx->dest->rot[2];
        part->dropPoint.x = -part->dropPoint.x;
        part->dropPoint.y = -part->dropPoint.y;
        part->dropPoint.z = -part->dropPoint.z;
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
            StartActorEvent(g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 3);
        }
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 5);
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
    AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], -25.132742f * tick->dt);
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
 */
s32 UpdateGadgetHandoffState(ActorTick *tick, Actor *actor, GadgetHandoffContext *ctx) {
    AlignedMtx44 settle;
    AlignedMtx44 tilt;
    Vec dir;
    Actor *object;
    Vec *basis;

    ctx->timer = ctx->timer + tick->dt;
    object = ctx->object;
    if (ctx->timer >= 5.0f) {
        GadgetHandoffContext *next = ctx->next->extraData;

        next->object = object;
        object->pos = next->dest->pos;
        next->timer = 0.0f;
        if (next->dest->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, next->dest->unk18, next->dest, 2);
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
        Vec *up;
        Vec *facing;

        ScaleAddVec(&object->pos, &dir, dist, &ctx->from);
        AxisAngleToMtx44(tilt.m, &dir, 18.849556f * tick->dt);
        RotateVectors(tilt.m, &object->rot[0], &object->rot[0], 3);
        up = &object->rot[1];
        facing = &object->rot[2];
        NormalizeVec3(up);
        NormalizeVec3(facing);
        CrossVec(up, facing, &object->rot[0]);
        NormalizeVec3(&object->rot[0]);
        CrossVec(facing, &object->rot[0], up);
        NormalizeVec3(up);
    }
    AxisAngleToMtx44(settle.m, &ctx->dest->rot[2], 25.132742f * tick->dt);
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
            StartActorEvent(g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 5);
        }
        ctx->flags |= 2;
    }
    return 0;
}
