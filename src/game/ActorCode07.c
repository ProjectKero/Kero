#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/HitActorCode07.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorCode7ExtraData.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/PoolNodeList.h"
#include "game/RenderSlotAnim.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TickActorCode07.h"
#include "game/BindActorEventRecord.h"
#include "game/ActorCode.h"
#include "game/ActorType8ExtraData.h"
#include "game/AppendMotionFrame.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/FlagAncestorGroups.h"
#include "game/InitActorCode07.h"
#include "game/MTRandomFloat.h"
#include "game/OctreeCollision.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/ActorCounterByte0x32.h"
#include "game/SetActorSubStateAnglesAt0x58.h"
#include "game/SetActorSubStateDirAndAngleAt0x48.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
Actor *g_actorCode07Sfx;
ActorCode7Body *g_actorCode07ActiveBody;

/**
 * @note Address: 0x80037164
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to game/SetActorSubStateAnglesAt0x6C.c,
 * offset group +0x58/+0x5C/+0x60 instead. Called from
 * game/ActorEventHandlerCluster_8002BE8C.c's OpSetActorSubStateAnglesAt0x58.
 */
void SetActorSubStateAnglesAt0x58(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = ctx->extraData;

    *(f32 *) ((u8 *) sub + 0x58) = 0.017453292f * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x5C) = value;
    *(f32 *) ((u8 *) sub + 0x60) = 0.017453292f * yawDeg;
}

/**
 * @note Address: 0x80037184
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Address-contiguous with SetActorSubStateAnglesAt0x58 (same degrees to
 * radians constant, same +0x74 "sub" sub-object
 * pattern). Called by game/ForwardSpawnEffectParams2.c's own
 * `OpSetActorSubStateDirAndAngleAt0x48` (actor-event opcode 264), which unpacks
 * `ctx`/`targetX`/`targetZ`/`value`/`angleDeg` from its own bytecode
 * request block. Computes a 2D delta `(dx,dz) = (targetX-ctx->0x38,
 * targetZ-ctx->0x40)`, normalizes it via `kRsqrtNRCoeffs`'s standard
 * Newton-Raphson rsqrt refinement formula applied 3 TIMES in a row
 * (unlike every other rsqrt use in this project, which only refines
 * once - a genuine, confirmed-via-disasm higher-precision variant, not
 * a mistake), and stores the normalized `(dx,dz)` into the sub-
 * object's own +0x48/+0x4C fields, `value` unchanged into +0x50, and
 * `angleDeg` turned to radians and negated into +0x54. Real Gekko paired-single
 * SIMD (m2c can't decode it), hand-transcribed directly from disasm
 * matching this project's existing asm-block idiom. `ctx`'s real type
 * is a pointer despite the `s32`-typed bytecode word it's unpacked
 * from at the call site (same "raw-offset-cast" convention as this
 * cluster's other `SetActorSubState*` siblings); real struct/field
 * names beyond the offsets this function itself touches are
 * unconfirmed.
 *
 * The degrees-to-radians factor is a C register variable holding the
 * literal, so it shares SetActorSubStateAnglesAt0x58's pool slot and the
 * compiler schedules its load (and the coefficient address) as retail did.
 */
void SetActorSubStateDirAndAngleAt0x48(register void *ctx, register f32 targetX, register f32 targetZ, register f32 value, register f32 angleDeg) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 degToRad = 0.017453292f;
    register void *sub;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_5, 0x40(ctx)
        lfs        ps_6, 0x38(ctx)
        fneg       ps_0, angleDeg
        fsubs      ps_5, targetZ, ps_5
        fsubs      ps_6, targetX, ps_6
        psq_l      ps_4, 0(pNRCoef), 0, 0
        lwz        sub, 0x74(ctx)
        fmuls      ps_1, ps_5, ps_5
        fmuls      ps_0, degToRad, ps_0
        fmadds     ps_7, ps_6, ps_6, ps_1
        ps_rsqrte  ps_1, ps_7
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_1, ps_2, ps_1
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_1, ps_2, ps_1
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_2, ps_2, ps_1
        fmuls      ps_6, ps_6, ps_2
        fmuls      ps_5, ps_5, ps_2
        stfs       ps_6, 0x48(sub)
        stfs       ps_5, 0x4c(sub)
        stfs       value, 0x50(sub)
        stfs       ps_0, 0x54(sub)
    }
#endif // clang-format on
}

/**
 * @note Address: 0x80037204
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * If the target's extra data byte +0x33 is already set, returns 0 (no-op
 * guard). Otherwise sets it to 1, clears the byte at +0x34, puts the mover
 * in pose 7, and returns the (now 1) +0x33 byte fresh-read.
 */
s32 HitActorCode07(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *sub1 = target->extraData;
    RenderSlotExtraData *sub2 = mover->extraData;

    if (sub1[0x33] != 0) {
        return 0;
    }
    sub1[0x33] = 1;
    sub1[0x34] = 0;
    sub2->pose = 7;
    return sub1[0x33];
}

/* Whether `player` is within `radiusSq` (squared) of `actor` in the ground
 * plane. */
static inline s32 IsNearActorCode7(Actor *player, Actor *actor, f32 radiusSq) {
    if (player == NULL) {
        return 0;
    } else if (actor == NULL) {
        return 0;
    } else {
        f32 dz = player->pos.z - actor->pos.z;
        f32 dx = player->pos.x - actor->pos.x;

        if (dx * dx + dz * dz < radiusSq) {
            return 1;
        }
        return 0;
    }
}

/* The actor swells while the player stays near it and shrinks back once it
 * leaves. */
static inline void SwellActorCode7(Scene *scene, Actor *actor, ActorCode7Body *body, s32 near) {
    if (near) {
        if (body->unk24 < 1.0f) {
            body->unk24 = 2.0f * scene->frameDt + body->unk24;
            if (body->unk24 > 1.0f) {
                body->unk24 = 1.0f;
            }
            actor->scale.y = 1.0f + body->unk24 * body->unk24;
        }
    } else if (1.0f != actor->scale.y) {
        if (actor->scale.y < 1.0f) {
            actor->scale.y = 1.0f;
        } else {
            actor->scale.y = actor->scale.y - scene->frameDt;
        }
        body->unk24 = 0.0f;
    }
}

/**
 * @note Address: 0x80037240
 * @note Size: 0x4D0
 * @note Match: 97.33% (fuzzy)
 *
 * Per-frame update of a code 7 actor, one of a list of them that hand the
 * player on. `state` runs 0 waiting (the actor swells while the player is
 * near and takes it, once armed, into state 1), 1 holding it
 * (TickActorCode07State1), 2 throwing it (a walker launch along the actor's
 * direction turned by a random spread), 3 a one second rest, 4 waiting for
 * the player to leave before it can take it again. While it is the
 * current one of the list its own clock starts the next event every second.
 */
s32 TickActorCode07(Scene *scene, Actor *actor) {
    f32 sinV;
    f32 cosV;
    u8 *extra;
    ActorCode7Body *body = (ActorCode7Body *) (extra + 0x1C);

    extra = (u8 *) actor->extraData;
    if (extra[0x32] == 0) {
        switch (body->state) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                SwellActorCode7(scene, actor, body, IsNearActorCode7(player, actor, 0.09f));
                if (body->armed != 0) {
                    u8 *playerExtra = (u8 *) player->extraData;

                    if (playerExtra[0x7A] != 4 && body->used == 0) {
                        body->state = 1;
                        playerExtra[0x7A] = 7;
                        body->used = 1;
                        PlaySfxAtPositionB(0x123, &actor->pos, 20.0f);
                        g_actorCode07ActiveBody = body;
                        body->unk1C = 0.0f;
                        BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 1);
                    }
                }
            }
            break;
        }
        case 1:
            TickActorCode07State1(scene, actor, body);
            break;
        case 2: {
            Actor *player = g_levelData->player;
            u8 *playerExtra = (u8 *) player->extraData;
            MotionSweep *sweep = *(MotionSweep **) (playerExtra + 0x110);
            f32 spreadA;
            f32 spreadB;

            playerExtra[0x7A] = 7;
            if (0.0f != body->unk24) {
                body->unk24 = body->unk24 - 2.0f * scene->frameDt;
            }
            SinCosPoly(&sinV, &cosV, RANDOM_SPREAD(body->unk3C));
            sweep->anchor.x = body->dirX * cosV - body->dirZ * sinV;
            sweep->anchor.y = 0.0f;
            sweep->anchor.z = body->dirZ * cosV + body->dirX * sinV;
            spreadA = RANDOM_SPREAD(body->unk40);
            spreadB = RANDOM_SPREAD(body->unk44);
            ResetWalkerForLaunch(player, 0, body->unk34 + spreadA, body->unk38 + spreadB);
            body->state = 3;
            body->unk20 = 1.0f;
            actor->flags &= ~ACTOR_FLAG_SOLID;
            if (g_actorCode07Sfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, g_actorCode07Sfx);
                g_actorCode07Sfx = NULL;
            }
            g_actorCode07ActiveBody = NULL;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 3);
            break;
        }
        case 3:
            body->unk20 = body->unk20 - scene->frameDt;
            if (!(body->unk20 > 0.0f)) {
                body->state = 4;
                BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 4);
            }
            break;
        case 4: {
            Actor *player = g_levelData->player;

            if (player == NULL) {
                body->armed = 0;
                actor->flags |= ACTOR_FLAG_SOLID;
                body->state = 0;
            }
            if (!IsNearActorCode7(player, actor, 1.0f)) {
                body->armed = 0;
                actor->flags |= ACTOR_FLAG_SOLID;
                body->state = 0;
            }
            break;
        }
        }
    }
    if (body == g_actorCode07ActiveBody) {
        body->unk1C = body->unk1C + scene->frameDt;
        if (body->unk1C >= 1.0f) {
            body->unk1C = body->unk1C - 1.0f;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 5);
        }
    }
    return 0;
}

/**
 * @note Address: 0x80037710
 * @note Size: 0x38C
 * @note Match: 96.41% (fuzzy)
 *
 * State 1 of a code 7 actor: the player is held (its state 7) and eased
 * towards the actor (or, while the actor's child is in its state 3, towards
 * the next actor of the list). When it gets near the next actor the actor
 * hands it on (state 4, the next actor goes to its state 1). With no next
 * actor the player is eased in until it is within a tenth of a unit and the
 * actor goes to state 2.
 */
void TickActorCode07State1(Scene *scene, Actor *actor, ActorCode7Body *body) {
    Actor *player = g_levelData->player;
    Actor *next = body->next;
    f32 dt = scene->frameDt;

    ((u8 *) player->extraData)[0x7A] = 7;
    SwellActorCode7(scene, actor, body, IsNearActorCode7(g_levelData->player, actor, 0.09f));
    if (next != NULL) {
        ActorCode7Body *nextBody = (ActorCode7Body *) ((u8 *) next->extraData + 0x1C);

        if (IsNearActorCode7(player, next, 0.09f)) {
            body->state = 4;
            nextBody->state = 1;
            nextBody->armed = 1;
            BindActorEventRecord(g_scene->eventRecords, body->event, actor, (void *) 2);
            if (g_actorCode07Sfx == NULL) {
                g_actorCode07Sfx = SpawnSfxEmitterActor(0x124, player, 20.0f);
            }
        } else if (((u8 *) body->child->extraData)[0x24] != 3) {
            player->pos.x = dt * (6.0f * (actor->pos.x - player->pos.x)) + player->pos.x;
            player->pos.z = dt * (6.0f * (actor->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
        } else {
            player->pos.x = dt * (6.0f * (next->pos.x - player->pos.x)) + player->pos.x;
            player->pos.z = dt * (6.0f * (next->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
        }
        AdvanceAnimTimerAndEvaluate(player, scene->frameDt);
    } else {
        f32 dz = actor->pos.z - player->pos.z;
        f32 dx = actor->pos.x - player->pos.x;

        if (FastSqrt(dx * dx + dz * dz) > 0.1f) {
            player->pos.x = dt * (6.0f * dx) + player->pos.x;
            player->pos.z = dt * (6.0f * (actor->pos.z - player->pos.z)) + player->pos.z;
            player->pos.y = dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y)) + player->pos.y;
            return;
        }
        body->state = 2;
    }
}

/**
 * @note Address: 0x80037A9C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1,
 * at a different actor extra-data byte offset (+0x32 instead of
 * +0x1D): decrements the actor's own extra-data +0x32 byte counter
 * by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002C040.c.
 */
void DecrementActorCounterByte0x32(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x32] -= 1;
}

/**
 * @note Address: 0x80037AB0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x32 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002C040.c.
 */
void IncrementActorCounterByte0x32(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x32] += 1;
}

/**
 * @note Address: 0x80037AC4
 * @note Size: 0x290
 * @note Match: 92.68% (fuzzy)
 *
 * Makes `actor` a code 7 actor: it is dropped on the ground, resized to
 * 1, flagged and given a child with a shape record buffer, linked into the
 * list after `link` (the direction from `link` to it is kept, or its own
 * facing when it is first) and its child is given seven history entries
 * with the shape indices `shapeA` to `shapeG`. `event` is the event index it
 * starts at each phase and `childKind` a byte of the child's extra data.
 */
Actor *InitActorCode07(Actor *actor, Actor *link, s32 event, s32 childKind, s32 shapeA, s32 shapeB, s32 shapeC,
                       s32 shapeD, s32 shapeE, s32 shapeF, s32 shapeG) {
    f32 groundY;
    ActorCode7Body *body;
    ActorType8Kind12Data *childExtra;
    Actor *child;

    FindNearestNodeAndStoreResult(g_scene->field0x1C, &actor->pos, &groundY);
    actor->pos.y = groundY;
    actor->unk1B_lo = 0;
    actor->scale.z = 1.0f;
    actor->scale.y = 1.0f;
    actor->scale.x = 1.0f;
    actor->flags = (actor->flags & ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) | (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC);
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_07);
    child = AllocChildActorWithShapeRecordBuffer(actor);
    body = (ActorCode7Body *) ((u8 *) actor->extraData + 0x1C);
    childExtra = (ActorType8Kind12Data *) child->extraData;
    body->unk24 = 0.0f;
    FlagAncestorGroups(actor, 4);
    body->child = child;
    body->prev = link;
    if (link != NULL) {
        ActorCode7Body *linkBody = (ActorCode7Body *) ((u8 *) link->extraData + 0x1C);
        f32 dz;
        f32 dx;
        f32 inv;

        if (linkBody->next != NULL) {
            linkBody->prev = actor;
        }
        body->next = linkBody->next;
        linkBody->next = actor;
        dx = actor->pos.x - link->pos.x;
        dz = actor->pos.z - link->pos.z;
        inv = FastInvSqrt(dx * dx + dz * dz);
        body->dirX = dx * inv;
        body->dirZ = dz * inv;
    } else {
        body->dirX = actor->rot[2].x;
        body->dirZ = actor->rot[2].z;
    }
    body->unk34 = 2.0f;
    body->unk38 = -0.6f;
    body->unk44 = 0.0f;
    body->unk40 = 0.0f;
    body->state = 0;
    body->unk3C = 0.0f;
    body->unk15 = 0;
    body->used = 0;
    body->event = event;
    body->unk28 = 120.0f * MTRandomFloat();
    ResetMotionPlayback(child);
    AppendMotionFrame(child, shapeA, 0.23333333f, 3);
    AppendMotionFrame(child, shapeB, 0.3f, 3);
    AppendMotionFrame(child, shapeC, 0.2f, 3);
    AppendMotionFrame(child, shapeD, 0.2f, 3);
    AppendMotionFrame(child, shapeE, 0.23333333f, 3);
    AppendMotionFrame(child, shapeF, 0.36666667f, 3);
    AppendMotionFrame(child, shapeG, 0.23333333f, 3);
    SetActorExtraDataShortField0x28(child, -1);
    childExtra->callbackArg = actor;
    childExtra->unkC4 = 0.0f;
    childExtra->unk24 = (u8) childKind;
    return actor;
}
