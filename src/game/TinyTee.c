#include <dolphin/types.h>
#include <stddef.h>

#include "game/Actor.h"

/*
 * UNDEFINED BEHAVIOUR, MWCC ONLY - read before touching.
 *
 * Retail's InitTinyTee passes its s32 shape indices to AppendMotionFrame
 * unchanged (`mr r4, rN`), where every other caller zero-extends a u16
 * (`clrlwi r4, rN, 16`). The original TinyTee unit must have called it
 * through a prototype taking an int frame, or with no prototype at all,
 * while ActorAlloc (and Cloud, BlizzardMonster, Chomp, ...) used u16. The
 * shapes really are words here: E-G are read off the stack with lwz, so
 * u16 parameters are wrong too.
 *
 * To reproduce that, MWCC builds hide ActorAlloc.h's u16 prototype behind a
 * macro and declare an s32 one for this file only. Calling a function
 * through a prototype that does not match its definition is undefined
 * behaviour in C; on PowerPC it is harmless (the callee stores the low
 * half). Other compilers see the real u16 prototype.
 */
#ifdef __MWERKS__
#define AppendMotionFrame AppendMotionFrame_u16Prototype
#include "game/ActorAlloc.h"
#undef AppendMotionFrame
void AppendMotionFrame(Actor *actor, s32 frame, f32 duration, s32 mode);
#endif

#include "dolphin/mtx.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/TinyTee.h"
#include "game/RenderSlotExtraData.h"
#include "game/TinyTeeExtraData.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/MotionSweep.h"
#include "game/ReleasePoolNode.h"
#include "game/ShapeSkinning.h"
#include "game/ActorMovement.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/KeroVM.h"
#include "game/ActorCode.h"
#include "game/MotionNodeState.h"
#include "game/ActorAlloc.h"
#include "game/ActorTreeOps.h"
#include "game/OctreeCollision.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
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
 * The shape indices are full words: retail loads the stacked ones with lwz.
 *
 * The direction is normalized in place (`dx *= inv`) for retail's float
 * registers.
 *
 * The seven AppendMotionFrame calls pass the shapes unextended through this
 * file's s32 prototype (see the UNDEFINED BEHAVIOUR note at the top).
 */
Actor *InitTinyTee(Actor *actor, Actor *link, s32 event, s32 childKind, s32 shapeA, s32 shapeB, s32 shapeC,
                       s32 shapeD, s32 shapeE, s32 shapeF, s32 shapeG) {
    Actor *child;
    MotionNodeState *childExtra;
    TinyTeeBody *body;
    f32 groundY;

    FindNearestNodeAndStoreResult(g_scene->octree, &actor->pos, &groundY);
    actor->pos.y = groundY;
    actor->unk1B_lo = 0;
    actor->scale.z = 1.0f;
    actor->scale.y = 1.0f;
    actor->scale.x = 1.0f;
    actor->flags = (actor->flags & ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) | (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC);
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_TINY_TEE);
    child = AllocChildActorWithShapeRecordBuffer(actor);
    body = &((TinyTeeExtraData *) actor->extraData)->body;
    childExtra = (MotionNodeState *) child->extraData;
    body->unk24 = 0.0f;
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
    body->state = 0;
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
    SetMotionFramesRepeats(child, -1);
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
    u8 *extraData = actor->extraData;
    extraData[0x32] += 1;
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
    u8 *extraData = actor->extraData;
    extraData[0x32] -= 1;
}

/* The tee linked after this one. */
static inline Actor *GetNextTee(TinyTeeBody *body) {
    return body->next;
}

/**
 * @note Address: 0x80037710
 * @note Size: 0x38C
 * @note Match: 99.52% (fuzzy) 17 (objcmp) 17 (rawdiff) equivalent
 *
 * State 1 of a code 7 actor: the player is held (its state 7) and eased
 * towards the actor (or, while the actor's child is in its state 3, towards
 * the next actor of the list). When it gets near the next actor the actor
 * hands it on (state 4, the next actor goes to its state 1). With no next
 * actor the player is eased in until it is within a tenth of a unit and the
 * actor goes to state 2.
 *
 * NonMatching: register numbering only.
 */
void TickTinyTeeHolding(Scene *scene, Actor *actor, TinyTeeBody *body) {
    Actor *player = g_levelData->player;
    u8 *childExtra = body->child->extraData;
    f32 dt = scene->frameDt;
    Actor *next = GetNextTee(body);

    ((RenderSlotExtraData *) player->extraData)->pose = 7;
    SwellActorCode7(scene, actor, body, IsNearActorCode7(g_levelData->player, actor, 0.09f));
    if (next != NULL) {
        TinyTeeBody *nextBody = &((TinyTeeExtraData *) next->extraData)->body;

        if (IsNearActorCode7(player, next, 0.09f)) {
            body->state = 4;
            nextBody->state = 1;
            nextBody->armed = 1;
            StartKeroFiberAt(g_scene->vm, body->event, actor, (void *) 2);
            if (g_actorCode07Sfx == NULL) {
                g_actorCode07Sfx = SpawnSfxEmitterActor(0x124, player, 20.0f);
            }
        } else if (childExtra[0x24] != 3) {
            player->pos.x += dt * (6.0f * (actor->pos.x - player->pos.x));
            player->pos.z += dt * (6.0f * (actor->pos.z - player->pos.z));
            player->pos.y += dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y));
        } else {
            player->pos.x += dt * (6.0f * (next->pos.x - player->pos.x));
            player->pos.z += dt * (6.0f * (next->pos.z - player->pos.z));
            player->pos.y += dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y));
        }
        AdvanceAnimTimerAndEvaluate(player, scene->frameDt);
    } else {
        f32 dz = actor->pos.z - player->pos.z;
        f32 dx = actor->pos.x - player->pos.x;

        if (FastSqrt(dx * dx + dz * dz) > 0.1f) {
            player->pos.x = dt * (6.0f * dx) + player->pos.x;
            player->pos.z += dt * (6.0f * (actor->pos.z - player->pos.z));
            player->pos.y += dt * (6.0f * ((0.4f * actor->scale.y + actor->pos.y) - player->pos.y));
            return;
        }
        body->state = 2;
    }
}

/**
 * @note Address: 0x80037240
 * @note Size: 0x4D0
 * @note Match: 99.25% (fuzzy) 46 (objcmp) 46 (rawdiff) equivalent
 *
 * Per-frame update of a Tiny Tee (actor code 7, Bottle Cap #26), one of a list of them that hand the
 * player on. `state` runs 0 waiting (the actor swells while the player is
 * near and takes it, once armed, into state 1), 1 holding it
 * (TickTinyTeeHolding), 2 throwing it (a walker launch along the actor's
 * direction turned by a random spread), 3 a one second rest, 4 waiting for
 * the player to leave before it can take it again. While it is the
 * current one of the list its own clock starts the next event every second.
 *
 * Case 2's declaration order, `dirZ` read before `dirX` and the sweep read
 * after the pose store give retail's schedule.
 *
 * NonMatching: `body` and case 2's `player` trade r30/r31; no order of the
 * case 2 declarations or of `body`'s declaration changes it.
 */
s32 TickTinyTee(Scene *scene, Actor *actor) {
    f32 sinV;
    f32 cosV;
    TinyTeeBody *body = &((TinyTeeExtraData *) actor->extraData)->body;

    if (body->paused == 0) {
        switch (body->state) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
                SwellActorCode7(scene, actor, body, IsNearActorCode7(player, actor, 0.09f));
                if (body->armed != 0) {
                    RenderSlotExtraData *playerExtra = player->extraData;

                    if (playerExtra->pose != 4 && body->used == 0) {
                        body->state = 1;
                        playerExtra->pose = 7;
                        body->used = 1;
                        PlaySfxAtPositionB(0x123, &actor->pos, 20.0f);
                        g_actorCode07ActiveBody = body;
                        body->unk1C = 0.0f;
                        StartKeroFiberAt(g_scene->vm, body->event, actor, (void *) 1);
                    }
                }
            }
            break;
        }
        case 1:
            TickTinyTeeHolding(scene, actor, body);
            break;
        case 2: {
            RenderSlotExtraData *playerExtra;
            Actor *player;
            MotionSweep *sweep;
            f32 spreadA;
            f32 spreadB;

            player = g_levelData->player;
            playerExtra = player->extraData;
            playerExtra->pose = 7;
            sweep = playerExtra->sweep;
            if (0.0f != body->unk24) {
                body->unk24 = body->unk24 - 2.0f * scene->frameDt;
            }
            SinCosPoly(&sinV, &cosV, RANDOM_SPREAD(body->aimSpread));
            {
                f32 dirZ = body->dirZ;
                f32 dirX = body->dirX;

                sweep->anchor.x = dirX * cosV - dirZ * sinV;
                sweep->anchor.y = 0.0f;
                sweep->anchor.z = dirZ * cosV + dirX * sinV;
            }
            spreadA = RANDOM_SPREAD(body->speedSpread);
            spreadB = RANDOM_SPREAD(body->angleSpread);
            ResetWalkerForLaunch(player, 0, body->launchSpeed + spreadA, body->launchAngle + spreadB);
            body->state = 3;
            body->unk20 = 1.0f;
            actor->flags &= ~ACTOR_FLAG_SOLID;
            if (g_actorCode07Sfx != NULL) {
                ReleaseActor(g_scene->actorPool, g_actorCode07Sfx);
                g_actorCode07Sfx = NULL;
            }
            g_actorCode07ActiveBody = NULL;
            StartKeroFiberAt(g_scene->vm, body->event, actor, (void *) 3);
            break;
        }
        case 3:
            body->unk20 = body->unk20 - scene->frameDt;
            if (!(body->unk20 > 0.0f)) {
                body->state = 4;
                StartKeroFiberAt(g_scene->vm, body->event, actor, (void *) 4);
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
        body->unk1C += scene->frameDt;
        if (body->unk1C >= 1.0f) {
            body->unk1C -= 1.0f;
            StartKeroFiberAt(g_scene->vm, body->event, actor, (void *) 5);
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
 * in pose 7, and returns the (now 1) +0x33 byte fresh-read.
 */
s32 HitTinyTee(Actor *target, Actor *mover, Vec *moverPos) {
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

/**
 * @note Address: 0x80037184
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Address-contiguous with SetTinyTeeLaunchSpread (same degrees to radians
 * constant, same +0x74 "sub" sub-object pattern). Called by
 * OpAimTinyTeeLaunch's own `OpAimTinyTeeLaunch` (actor-event opcode 264),
 * which unpacks `ctx`/`targetX`/`targetZ`/`value`/`angleDeg` from its own
 * bytecode request block. Computes a 2D delta `(dx,dz) = (targetX-ctx->0x38,
 * targetZ-ctx->0x40)`, normalizes it via `kRsqrtNRCoeffs`'s standard
 * Newton-Raphson rsqrt refinement formula applied 3 TIMES in a row (unlike
 * every other rsqrt use, which only refines once - a genuine,
 * confirmed-via-disasm higher-precision variant, not a mistake), and stores
 * the normalized `(dx,dz)` into the sub- object's own +0x48/+0x4C fields,
 * `value` unchanged into +0x50, and `angleDeg` turned to radians and negated
 * into +0x54. Gekko paired-single SIMD, hand-transcribed from disasm. `ctx`'s
 * real type is a pointer despite the `s32`-typed bytecode word it's unpacked
 * from at the call site (same "raw-offset-cast" convention as this cluster's
 * other `SetActorSubState*` siblings).
 *
 * The degrees-to-radians factor is a C register variable holding the
 * literal, so it shares SetTinyTeeLaunchSpread's pool slot and the
 * compiler schedules its load (and the coefficient address) as retail did.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
void AimTinyTeeLaunch(register void *ctx, register f32 targetX, register f32 targetZ, register f32 value, register f32 angleDeg) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;
    register f32 degToRad = 0.017453292f;
    register void *sub;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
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
 * @note Address: 0x80037164
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Byte-identical shape to SetFrogTeleporterLaunchSpread,
 * offset group +0x58/+0x5C/+0x60 instead. Called from
 * KeroNatives_8002BE8C's OpSetTinyTeeLaunchSpread.
 */
void SetTinyTeeLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    TinyTeeExtraData *sub = ctx->extraData;

    sub->body.aimSpread = 0.017453292f * pitchDeg;
    sub->body.speedSpread = value;
    sub->body.angleSpread = 0.017453292f * yawDeg;
}
