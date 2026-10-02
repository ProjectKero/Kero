#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/TickActorCode2E.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/PlainMtx44.h"
#include "game/PairedTimedEventLogs.h"
#include "game/GameState.h"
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
#include "game/PsVec.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/UpdateGadgetHandoffState.h"
#include "game/Vec3NormalizeH.h"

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
 * (UpdateGadgetReleaseState); 6 counts to lbl_8029E264 seconds while the dest
 * actor turns down, then runs event 4 (state 7); 7 waits for the player to be
 * gone (state 8); 8 copies the paired event logs onto the two log actors,
 * raises flag 4 on all six parts again, clears flag 2 and the byte at +0x26
 * and goes back to state 0.
 *
 * NonMatching: its jump table is retail's (jumptable_8016CCF0, in sweep_data_8016C628), and in state 6 retail loads the timer and lbl_8029E264 in a different order.
 */
void TickActorCode2E(ActorTick *tick, Actor *actor) {
    GadgetHandoffContext *ctx = actor->extraData;

    switch (ctx->state) {
    case 1:
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 1);
        }
        ctx->timer = lbl_8029E25C;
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

        ctx->timer = lbl_8029E25C;
        ctx->state = 5;
        ctx->dest->flags &= ~4;
        ctx->partB->flags &= ~4;
        ctx->partC->flags &= ~4;
        next = ctx->next->extraData;
        next->dest->flags &= ~4;
        next->partB->flags &= ~4;
        next->partC->flags &= ~4;
        ctx->effect = SpawnSfxEmitterActor(0xD3, actor, lbl_8029E260);
        break;
    }
    case 5:
        UpdateGadgetReleaseState(tick, actor, ctx);
        break;
    case 6: {
        PlainMtx44 turn;
        Vec *basis;

        ctx->timer = ctx->timer + tick->dt;
        if (ctx->timer >= lbl_8029E264) {
            if (ctx->dest->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 4);
            }
            ctx->state = 7;
            break;
        }
        AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], lbl_8029E268 * (lbl_8029E264 - ctx->timer) * tick->dt);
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
            ctx->timer = lbl_8029E25C;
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
        ctx->timer = lbl_8029E25C;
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
 * state has run lbl_8029E26C seconds with an object held, the object is let
 * go: its drop point is the dest actor's facing turned around, its basis is
 * the dest actor's with the first and third rows turned around, and it is
 * launched by ResetWalkerForLaunch at `launchSpeed` plus a random fraction
 * (Fmodf by lbl_8029E270). The events 3 and 5 of the dest actor run, the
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
    if (ctx->timer > lbl_8029E26C && object != NULL) {
        CarriedPart *part = ((CarriedExtraData0x110 *) object->extraData)->part;
        f32 speed;

        part->dropPoint = ctx->dest->rot[2];
        part->dropPoint.x = -part->dropPoint.x;
        part->dropPoint.y = -part->dropPoint.y;
        part->dropPoint.z = -part->dropPoint.z;
        speed = ctx->launchSpeed + Fmodf(MTRandomFloat(), lbl_8029E270);
        object->rot[0] = ctx->dest->rot[0];
        object->rot[0].x = -object->rot[0].x;
        object->rot[0].y = -object->rot[0].y;
        object->rot[0].z = -object->rot[0].z;
        object->rot[1] = ctx->dest->rot[1];
        object->rot[2] = ctx->dest->rot[2];
        object->rot[2].x = -object->rot[2].x;
        object->rot[2].y = -object->rot[2].y;
        object->rot[2].z = -object->rot[2].z;
        ResetWalkerForLaunch(object, 0, speed, lbl_8029E274);
        ctx->object = NULL;
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 3);
        }
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 5);
        }
        if (ctx->effect != NULL) {
            ReleasePoolNode(g_scene->actorPool, ctx->effect);
            ctx->effect = NULL;
        }
        PlaySfxAtPositionB(0xD5, &actor->pos, lbl_8029E258);
        ctx->timer = lbl_8029E25C;
        ctx->state = 6;
        return 1;
    }
    AxisAngleToMtx44(turn.m, &ctx->dest->rot[2], lbl_8029E268 * tick->dt);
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
 * the actor it holds on to the next gadget. Past lbl_8029E278 seconds the
 * object is given to the next gadget's context (put at the dest actor's
 * position, event 2 on it, its state 4) and this gadget goes to state 3
 * with nothing held. Before lbl_8029E264 seconds the object is moved from
 * `from` toward the dest actor along an easing curve, spun about the path
 * direction, and its basis re-orthogonalised. Throughout, the dest actor
 * turns about its own facing and its basis is re-orthogonalised; once the
 * object is within lbl_8029E284 (squared) of `actor` the arrival event 5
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
    if (ctx->timer >= lbl_8029E278) {
        GadgetHandoffContext *next = ctx->next->extraData;

        next->object = object;
        object->pos = next->dest->pos;
        next->timer = lbl_8029E25C;
        if (next->dest->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, next->dest->unk18, next->dest, 2);
        }
        next->state = 4;
        ctx->object = NULL;
        ctx->timer = lbl_8029E25C;
        ctx->state = 3;
        return 1;
    }
    if (ctx->timer < lbl_8029E264) {
        f32 ease = EvaluateEasingCurve(0, ctx->timer, lbl_8029E264);
        f32 dist = ease * ComputeNormalizedDelta(&dir, &ctx->from, &ctx->dest->pos);
        Vec *up;
        Vec *facing;

        ScaleAddVec(&object->pos, &dir, dist, &ctx->from);
        AxisAngleToMtx44(tilt.m, &dir, lbl_8029E27C * tick->dt);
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
    AxisAngleToMtx44(settle.m, &ctx->dest->rot[2], lbl_8029E280 * tick->dt);
    RotateVectors(settle.m, &ctx->dest->rot[0], &ctx->dest->rot[0], 3);
    basis = ctx->dest->rot;
    NormalizeVec3(&basis[1]);
    NormalizeVec3(&basis[2]);
    CrossVec(&basis[1], &basis[2], &basis[0]);
    NormalizeVec3(&basis[0]);
    CrossVec(&basis[2], &basis[0], &basis[1]);
    NormalizeVec3(&basis[1]);
    if (SquareDistVec(&object->pos, &actor->pos) <= lbl_8029E284 && !(ctx->flags & 2)) {
        if (ctx->dest->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, ctx->dest->unk18, ctx->dest, 5);
        }
        ctx->flags |= 2;
    }
    return 0;
}
