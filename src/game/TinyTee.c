#include <dolphin/types.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/TinyTee.h"
#include "game/TinyTeeExtraData.h"

/*
 * UNDEFINED BEHAVIOUR - read before touching.
 *
 * InitTinyTee passes its s32 shape indices to AppendAnimationFrame
 * unextended, through a prototype taking an s32 frame, where ActorAlloc.h
 * (and Cloud, BlizzardMonster, Chomp, ...) use u16. On __MWERKS__ builds
 * ActorAlloc.h's u16 prototype is hidden behind a macro and an s32 one is
 * declared for this file only. Calling a function through a prototype that
 * does not match its definition is undefined behaviour in C; on PowerPC it
 * is harmless (the callee stores the low half). Other compilers see the
 * u16 prototype.
 */
#ifdef __MWERKS__
#define AppendAnimationFrame AppendAnimationFrame_u16Prototype
#include "game/ActorAlloc.h"
#undef AppendAnimationFrame
void AppendAnimationFrame(Actor *actor, s32 frame, f32 duration, s32 mode);
#endif

#include "dolphin/mtx.h"
#include "game/MathConstants.h"

#include "game/AsmQualifier.h"
#include "game/ModelExtraData.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/MotionSweep.h"
#include "game/ActorPool.h"
#include "game/ShapeSkinning.h"
#include "game/FrogMovement.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/KeroVM.h"
#include "game/ActorCode.h"
#include "game/AnimationNodeState.h"
#include "game/ActorTreeOps.h"
#include "game/OctreeCollision.h"
#include "game/DispatchActorHit.h"
#include "game/SfxIds.h"

Actor *g_actorCode07Sfx;
TinyTeeBody *g_actorCode07ActiveBody;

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
static inline void SwellActorCode7(Scene *scene, Actor *actor, TinyTeeBody *body, s32 near) {
    if (near) {
        if (body->swell < 1.0f) {
            body->swell = 2.0f * scene->frameDt + body->swell;
            if (body->swell > 1.0f) {
                body->swell = 1.0f;
            }
            actor->scale.y = 1.0f + body->swell * body->swell;
        }
    } else if (1.0f != actor->scale.y) {
        if (actor->scale.y < 1.0f) {
            actor->scale.y = 1.0f;
        } else {
            actor->scale.y = actor->scale.y - scene->frameDt;
        }
        body->swell = 0.0f;
    }
}

/**
 * @note Address: 0x80037AC4
 * @note Size: 0x290
 * @note Match: 100%
 *
 * Makes `actor` a code 7 actor: it is dropped on the ground, resized to
 * 1, flagged and given a child with a shape record buffer, linked into the
 * list after `link` (the direction from `link` to it is kept, or its own
 * facing when it is first) and its child is given seven history entries
 * with the shape indices `shapeA` to `shapeG`. `event` is the event index it
 * starts at each phase and `childKind` a byte of the child's extra data.
 * The shape indices are full words.
 *
 * The seven AppendAnimationFrame calls pass the shapes unextended through this
 * file's s32 prototype (see the UNDEFINED BEHAVIOUR note at the top).
 */
Actor *InitTinyTee(Actor *actor, Actor *link, s32 event, s32 childKind, s32 shapeA, s32 shapeB, s32 shapeC,
                       s32 shapeD, s32 shapeE, s32 shapeF, s32 shapeG) {
    Actor *child;
    AnimationNodeState *childExtra;
    TinyTeeBody *body;
    f32 groundY;

    FindNearestNodeAndStoreResult(g_scene->octree, &actor->pos, &groundY);
    actor->pos.y = groundY;
    actor->drawKindByte = 0;
    actor->scale.z = 1.0f;
    actor->scale.y = 1.0f;
    actor->scale.x = 1.0f;
    actor->flags = (actor->flags & ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) | (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC);
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_TINY_TEE);
    child = AllocShapeFramesAnimation(actor);
    body = &((TinyTeeExtraData *) actor->extraData)->body;
    childExtra = child->extraData;
    body->swell = 0.0f;
    FlagAncestorGroups(actor, 4);
    body->child = child;
    body->prev = link;
    if (link != NULL) {
        TinyTeeBody *linkBody = &((TinyTeeExtraData *) link->extraData)->body;
        f32 dz;
        f32 dx;
        f32 inv;

        if (((TinyTeeExtraData *) link->extraData)->body.next != NULL) {
            ((TinyTeeExtraData *) link->extraData)->body.prev = actor;
        }
        body->next = linkBody->next;
        linkBody->next = actor;
        dx = actor->pos.x - link->pos.x;
        dz = actor->pos.z - link->pos.z;
        inv = FastInvSqrt(dx * dx + dz * dz);
        dx *= inv;
        dz *= inv;
        body->dirX = dx;
        body->dirZ = dz;
    } else {
        body->dirX = actor->rot[2].x;
        body->dirZ = actor->rot[2].z;
    }
    body->launchSpeed = 2.0f;
    body->launchAngle = -0.6f;
    body->angleSpread = 0.0f;
    body->speedSpread = 0.0f;
    body->aimSpread = 0.0f;
    body->state = TINY_TEE_STATE_WAITING;
    body->unused15 = 0;
    body->used = 0;
    body->event = event;
    body->unused28 = 120.0f * MTRandomFloat();
    ResetAnimationPlayback(child);
    AppendAnimationFrame(child, shapeA, 0.23333333f, 3);
    AppendAnimationFrame(child, shapeB, 0.3f, 3);
    AppendAnimationFrame(child, shapeC, 0.2f, 3);
    AppendAnimationFrame(child, shapeD, 0.2f, 3);
    AppendAnimationFrame(child, shapeE, 0.23333333f, 3);
    AppendAnimationFrame(child, shapeF, 0.36666667f, 3);
    AppendAnimationFrame(child, shapeG, 0.23333333f, 3);
    SetAnimationFramesRepeats(child, -1);
    childExtra->u.frames.onFrameArg = actor;
    childExtra->u.frames.pause = 0.0f;
    childExtra->u.frames.index = childKind;
    return actor;
}

/**
 * @note Address: 0x80037AB0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Increments the actor's extra-data +0x32 pause counter. Pairs with ResumeTinyTee;
 * reached through g_keroNatives.
 */
void PauseTinyTee(Actor *actor) {
    TinyTeeExtraData *extraData = actor->extraData;
    extraData->body.paused += 1;
}

/**
 * @note Address: 0x80037A9C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the actor's extra-data +0x32 pause counter. Pairs with PauseTinyTee;
 * reached through g_keroNatives.
 */
void ResumeTinyTee(Actor *actor) {
    TinyTeeExtraData *extraData = actor->extraData;
    extraData->body.paused -= 1;
}

/* The tee linked after this one. */
static inline Actor *GetNextTee(TinyTeeBody *body) {
    return body->next;
}

/* Pulls the player toward `target` on the ground plane and toward 0.4 of
 * `tee`'s height above it, at six times the distance per second. */
static inline void PullPlayerOntoTee(Actor *player, f32 dt, Actor *target, Actor *tee) {
    player->pos.x += dt * (6.0f * (target->pos.x - player->pos.x));
    player->pos.z += dt * (6.0f * (target->pos.z - player->pos.z));
    player->pos.y += dt * (6.0f * ((0.4f * tee->scale.y + tee->pos.y) - player->pos.y));
}

/**
 * @note Address: 0x80037710
 * @note Size: 0x38C
 * @note Match: 100%
 *
 * TINY_TEE_STATE_HOLDING of a code 7 actor: the player is held (in
 * MOVEMENT_POSE_GRABBED) and eased towards the actor (or, while the actor's
 * child is in REST, towards the next actor of the list). When it gets near the
 * next actor the actor hands it on (WAIT_LEAVE, the next actor goes to
 * HOLDING). With no next actor the player is eased in until it is within a
 * tenth of a unit and the actor goes to THROW.
 */
void TickTinyTeeHolding(Scene *scene, Actor *actor, TinyTeeBody *body) {
    Actor *player = g_levelData->player;
    AnimationNodeState *childExtra = body->child->extraData;
    f32 dt = scene->frameDt;
    Actor *next = GetNextTee(body);

    ((ModelExtraData *) player->extraData)->pose = MOVEMENT_POSE_GRABBED;
    SwellActorCode7(scene, actor, body, IsNearActorCode7(g_levelData->player, actor, 0.09f));
    if (next != NULL) {
        TinyTeeBody *nextBody = &((TinyTeeExtraData *) next->extraData)->body;

        if (IsNearActorCode7(player, next, 0.09f)) {
            body->state = TINY_TEE_STATE_WAIT_LEAVE;
            nextBody->state = TINY_TEE_STATE_HOLDING;
            nextBody->armed = 1;
            StartKeroFiberAt(g_scene->vm, body->event, (s32) actor, TINY_TEE_EVENT_PASS_ON);
            if (g_actorCode07Sfx == NULL) {
                g_actorCode07Sfx = SpawnSfxEmitterActor(SFX_TINY_TEE_HOLD_LOOP, player, 20.0f);
            }
        } else if (childExtra->u.frames.index != 3) {
            PullPlayerOntoTee(player, dt, actor, actor);
        } else {
            PullPlayerOntoTee(player, dt, next, actor);
        }
        AdvanceAnimTimerAndEvaluate(player, scene->frameDt);
    } else {
        f32 dx = actor->pos.x - player->pos.x;
        f32 dz = actor->pos.z - player->pos.z;

        if (FastSqrt(dx * dx + dz * dz) > 0.1f) {
            PullPlayerOntoTee(player, dt, actor, actor);
            return;
        }
        body->state = TINY_TEE_STATE_THROW;
    }
}

/* TINY_TEE_STATE_THROW: throws the held player along the tee's direction, turned by a
 * random spread, and rests the tee. */
static inline void ThrowTinyTeePlayer(Scene *scene, Actor *actor, TinyTeeBody *body) {
    f32 cosV;
    f32 sinV;
    ModelExtraData *playerExtra;
    Actor *player;
    MotionSweep *sweep;
    f32 spreadA;
    f32 spreadB;

    player = g_levelData->player;
    playerExtra = player->extraData;
    playerExtra->pose = MOVEMENT_POSE_GRABBED;
    sweep = playerExtra->sweep;
    if (0.0f != body->swell) {
        body->swell = body->swell - 2.0f * scene->frameDt;
    }
    SinCosPoly(&sinV, &cosV, RANDOM_SPREAD(body->aimSpread));
    {
        f32 dirX = body->dirX;
        f32 dirZ = body->dirZ;

        sweep->anchor.x = dirX * cosV - dirZ * sinV;
        sweep->anchor.y = 0.0f;
        sweep->anchor.z = dirZ * cosV + dirX * sinV;
    }
    spreadA = RANDOM_SPREAD(body->speedSpread);
    spreadB = RANDOM_SPREAD(body->angleSpread);
    LaunchFrog(player, 0, body->launchSpeed + spreadA, body->launchAngle + spreadB);
    body->state = TINY_TEE_STATE_REST;
    body->restTimer = 1.0f;
    actor->flags &= ~ACTOR_FLAG_SOLID;
    if (g_actorCode07Sfx != NULL) {
        ReleaseActor(g_scene->actorPool, g_actorCode07Sfx);
        g_actorCode07Sfx = NULL;
    }
    g_actorCode07ActiveBody = NULL;
    StartKeroFiberAt(g_scene->vm, body->event, (s32) actor, TINY_TEE_EVENT_THROWN);
}

/**
 * @note Address: 0x80037240
 * @note Size: 0x4D0
 * @note Match: 100%
 *
 * Per-frame update of a Tiny Tee (actor code 7, Bottle Cap #26), one of a list of them that hand the
 * player on. `state` runs WAITING (the actor swells while the player is
 * near and takes it, once armed, into HOLDING), HOLDING
 * (TickTinyTeeHolding), THROW (a walker launch along the actor's
 * direction turned by a random spread), REST (a one second rest) and
 * WAIT_LEAVE (waits for the player to leave before it can take it again). While it is the
 * current one of the list its own clock starts the next event every second.
 *
 * The throw (THROW) is ThrowTinyTeePlayer.
 */
s32 TickTinyTee(Scene *scene, Actor *actor) {
    TinyTeeBody *body = &((TinyTeeExtraData *) actor->extraData)->body;

    if (body->paused == 0) {
        switch (body->state) {
        case TINY_TEE_STATE_WAITING: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
                SwellActorCode7(scene, actor, body, IsNearActorCode7(player, actor, 0.09f));
                if (body->armed != 0) {
                    ModelExtraData *playerExtra = player->extraData;

                    if (playerExtra->pose != MOVEMENT_POSE_RESTED && body->used == 0) {
                        body->state = TINY_TEE_STATE_HOLDING;
                        playerExtra->pose = MOVEMENT_POSE_GRABBED;
                        body->used = 1;
                        PlaySfxAtPositionB(SFX_TINY_TEE_STEP_ON, &actor->pos, 20.0f);
                        g_actorCode07ActiveBody = body;
                        body->eventClock = 0.0f;
                        StartKeroFiberAt(g_scene->vm, body->event, (s32) actor, TINY_TEE_EVENT_STEP_ON);
                    }
                }
            }
            break;
        }
        case TINY_TEE_STATE_HOLDING:
            TickTinyTeeHolding(scene, actor, body);
            break;
        case TINY_TEE_STATE_THROW:
            ThrowTinyTeePlayer(scene, actor, body);
            break;
        case TINY_TEE_STATE_REST:
            body->restTimer = body->restTimer - scene->frameDt;
            if (!(body->restTimer > 0.0f)) {
                body->state = TINY_TEE_STATE_WAIT_LEAVE;
                StartKeroFiberAt(g_scene->vm, body->event, (s32) actor, TINY_TEE_EVENT_REST_OVER);
            }
            break;
        case TINY_TEE_STATE_WAIT_LEAVE: {
            Actor *player = g_levelData->player;

            if (player == NULL) {
                body->armed = 0;
                actor->flags |= ACTOR_FLAG_SOLID;
                body->state = TINY_TEE_STATE_WAITING;
            }
            if (!IsNearActorCode7(player, actor, 1.0f)) {
                body->armed = 0;
                actor->flags |= ACTOR_FLAG_SOLID;
                body->state = TINY_TEE_STATE_WAITING;
            }
            break;
        }
        }
    }
    if (body == g_actorCode07ActiveBody) {
        body->eventClock += scene->frameDt;
        if (body->eventClock >= 1.0f) {
            body->eventClock -= 1.0f;
            StartKeroFiberAt(g_scene->vm, body->event, (s32) actor, TINY_TEE_EVENT_TICK);
        }
    }
    return 0;
}

/**
 * @note Address: 0x80037204
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * If the target's extra data byte +0x33 is already set, returns 0 (no-op
 * guard). Otherwise sets it to 1, clears the byte at +0x34, puts the mover
 * in MOVEMENT_POSE_GRABBED, and returns the (now 1) +0x33 byte fresh-read.
 */
s32 HitTinyTee(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *sub1 = target->extraData;
    ModelExtraData *sub2 = mover->extraData;

    if (sub1[0x33] != 0) {
        return 0;
    }
    sub1[0x33] = 1;
    sub1[0x34] = 0;
    sub2->pose = MOVEMENT_POSE_GRABBED;
    return sub1[0x33];
}

/**
 * @note Address: 0x80037184
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Uses the same degrees to radians constant and +0x74 "sub" sub-object as
 * SetTinyTeeLaunchSpread. Called by `OpAimTinyTeeLaunch` (actor-event
 * opcode 264), which unpacks `ctx`/`targetX`/`targetZ`/`value`/`angleDeg`
 * from its own bytecode request block. Computes a 2D delta
 * `(dx,dz) = (targetX-ctx->0x38, targetZ-ctx->0x40)`, normalizes it with
 * `kRsqrtNRCoeffs`'s Newton-Raphson rsqrt refinement applied 3 times in a
 * row (every other rsqrt use refines once), and stores the normalized
 * `(dx,dz)` into the sub-object's own +0x48/+0x4C fields, `value`
 * unchanged into +0x50, and `angleDeg` turned to radians and negated into
 * +0x54. `ctx` is a pointer, unpacked from an `s32` bytecode word at the
 * call site.
 *
 * Asm: paired-single code has no C form. It takes the ps_rsqrte estimate.
 */
void AimTinyTeeLaunch(register void *ctx, register f32 targetX, register f32 targetZ, register f32 value, register f32 angleDeg) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;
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
#else // clang-format on
    Actor *actor = ctx;
    TinyTeeExtraData *tee = actor->extraData;
    f32 dz = targetZ - actor->pos.z;
    f32 dx = targetX - actor->pos.x;
    f32 invLength = 1.0f / __builtin_sqrtf(dx * dx + dz * dz);

    tee->body.dirX = dx * invLength;
    tee->body.dirZ = dz * invLength;
    tee->body.launchSpeed = value;
    tee->body.launchAngle = degToRad * -angleDeg;
#endif
}

/**
 * @note Address: 0x80037164
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Same as SetFrogTeleporterLaunchSpread, on fields
 * +0x58/+0x5C/+0x60 instead. Called from OpSetTinyTeeLaunchSpread.
 */
void SetTinyTeeLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    TinyTeeExtraData *sub = ctx->extraData;

    sub->body.aimSpread = 0.017453292f * pitchDeg;
    sub->body.speedSpread = value;
    sub->body.angleSpread = 0.017453292f * yawDeg;
}

/**
 * @note Address: 0x80037138
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Counts the tiny tees chained after `actor` through their extra data's
 * body.next (TinyTeeExtraData).
 */
s32 CountActorChainLength(void *actor) {
    TinyTeeExtraData *cur = ((Actor *) actor)->extraData;
    s32 count = 0;
    Actor **ptr = &cur->body.next;
    Actor *node;

    while ((node = *ptr) != NULL) {
        cur = node->extraData;
        count++;
        ptr = &cur->body.next;
    }

    return count;
}
