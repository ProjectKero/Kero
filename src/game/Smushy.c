#include <dolphin/types.h>
#include <stddef.h>

#include "game/ParticleEmitter.h"
#include "game/Actor.h"
#include "game/ActorTreeOps.h"
#include "game/FollowAnimation.h"
#include "game/Smushy.h"
#include "game/DrawPlayerMarkerBillboard.h"
#include "game/SmushyExtraData.h"
#include "game/FastSqrt.h"
#include "game/ActorAlloc.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/LevelPlayerProximity.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ModelExtraData.h"
#include "game/FrogMovement.h"
#include "game/Scene.h"
#include "game/ChampionLevel.h"
#include "game/TrigPoly.h"
#include "game/KeroVM.h"
#include "game/ActorCode.h"
#include "game/DolphinRuntimeState.h"
#include "game/DispatchActorHit.h"
#include "game/MotionSweep.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/AnimationNodeState.h"

static void ThrowFrogFromSmushy(Scene *scene, Actor *actor, SmushyState *sub);

/**
 * @note Address: 0x80042580
 * @note Size: 0x180
 *
 * Sets up a smushy gadget (ACTOR_CODE_SMUSHY) on `actor`: marks it (flag 0x100000 set, 0x60000040
 * cleared, low six bits of byte 0x1B cleared, FlagAncestorGroups with mask 4), gives it extra data with a child actor and the shape indices of the
 * six actors whose render slot ids `slotIds` lists, keeps `eventCode`, starts its
 * timers, and queues history entries on the child for the first, fifth and
 * sixth of them. Returns `actor`.
 */
Actor *InitSmushy(Actor *actor, s32 *slotIds, s32 eventCode) {
    SmushyExtraData *extra;
    Actor *child;

    actor->flags = (actor->flags & ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) | ACTOR_FLAG_DYNAMIC;
    actor->drawKindByte = DRAW_KIND_DEFAULT;
    FlagAncestorGroups(actor, 4);
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SMUSHY);
    child = AllocShapeFramesAnimation(actor);
    extra = actor->extraData;
    extra->state.phase = SMUSHY_PHASE_WAITING;
    extra->state.log = child;
    extra->state.ids[0] = (g_actorTable[slotIds[0] - 1])->shapeIndex;
    extra->state.ids[1] = (g_actorTable[slotIds[1] - 1])->shapeIndex;
    extra->state.ids[2] = (g_actorTable[slotIds[2] - 1])->shapeIndex;
    extra->state.ids[3] = (g_actorTable[slotIds[3] - 1])->shapeIndex;
    extra->state.ids[4] = (g_actorTable[slotIds[4] - 1])->shapeIndex;
    extra->state.ids[5] = (g_actorTable[slotIds[5] - 1])->shapeIndex;
    extra->state.eventCode = eventCode;
    extra->state.launchSpeed = 3.0f;
    extra->state.launchAngle = -0.8f;
    extra->state.spreadDir = 0.0f;
    extra->state.spreadSpeed = 0.0f;
    extra->state.spreadAngle = 0.0f;
    ResetAnimationPlayback(child);
    AppendAnimationFrame(child, extra->state.ids[0], 0.5f, 0);
    AppendAnimationFrame(child, extra->state.ids[4], 0.8333333f, 0);
    AppendAnimationFrame(child, extra->state.ids[5], 0.6666667f, 0);
    SetAnimationFramesRepeats(child, -1);
    return actor;
}

/**
 * @note Address: 0x8004256C
 * @note Size: 0x14
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeSmushy;
 * reached through g_keroNatives.
 */
void PauseSmushy(Actor *actor) {
    SmushyExtraData *extraData = actor->extraData;
    extraData->state.busy += 1;
}

/**
 * @note Address: 0x80042558
 * @note Size: 0x14
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseSmushy;
 * reached through g_keroNatives.
 */
void ResumeSmushy(Actor *actor) {
    SmushyExtraData *extraData = actor->extraData;
    extraData->state.busy -= 1;
}

/**
 * @note Address: 0x80042290
 * @note Size: 0x2C8
 *
 * SMUSHY_PHASE_THROW: throws the player. The phase becomes
 * SMUSHY_PHASE_RECOVER with 0.46666667f seconds on the clock, the sequence is logged on the `log` actor and a sound
 * plays. The player is pushed away from the gadget: the direction from the
 * gadget to it on the ground (straight along z when they coincide), turned by
 * a random fraction of `spreadDir`, becomes the drop point of the player
 * walker, and the player is launched with `launchSpeed` and `launchAngle`
 * plus random fractions of their spreads. Then `grabbed` is cleared and
 * script SMUSHY_EVENT_THROWN runs.
 */
static void ThrowFrogFromSmushy(Scene *scene, Actor *actor, SmushyState *sub) {
    Actor *log = sub->log;
    Actor *player = g_levelData->player;
    MotionSweep *part;
    f32 dx;
    f32 dz;
    f32 cosTurn;
    f32 sinTurn;
    f32 speedKick;
    f32 angleKick;

    sub->phase = SMUSHY_PHASE_RECOVER;
    sub->timer = 0.46666667f;
    ResetAnimationPlayback(log);
    AppendAnimationFrame(log, sub->ids[1], 0.06666667f, 0);
    AppendAnimationFrame(log, sub->ids[0], 0.06666667f, 0);
    AppendAnimationFrame(log, sub->ids[3], 0.13333334f, 0);
    AppendAnimationFrame(log, sub->ids[1], 0.2f, 0);
    AppendAnimationFrame(log, sub->ids[0], 0.0f, 0);
    SetAnimationFramesRepeats(log, 1);
    PlaySfxAtPositionB(SFX_SMUSHY_THROW, &actor->pos, 20.0f);
    dx = player->pos.x - actor->pos.x;
    part = ((ModelExtraData *) player->extraData)->sweep;
    dz = player->pos.z - actor->pos.z;
    if (0.0f == dx && 0.0f == dz) {
        dz = 0.0f;
        dx = 1.0f;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx *= inv;
        dz *= inv;
    }
    SinCosPoly(&sinTurn, &cosTurn, RANDOM_SPREAD(sub->spreadDir));
    part->anchor.x = dx * cosTurn - dz * sinTurn;
    part->anchor.y = 0.0f;
    part->anchor.z = dz * cosTurn + dx * sinTurn;
    speedKick = RANDOM_SPREAD(sub->spreadSpeed);
    angleKick = RANDOM_SPREAD(sub->spreadAngle);
    GrantActivePlayerLaunchBoost();
    LaunchFrog(player, 0, sub->launchSpeed + speedKick, sub->launchAngle + angleKick);
    sub->grabbed = 0;
    StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_THROWN);
}

/* Whether `player` is there and within `reach` of `actor` on the ground. */
static inline s32 IsPlayerFlatNear(Actor *player, Actor *actor, f32 reach) {
    if (player == NULL) {
        return 0;
    }
    if (actor == NULL) {
        return 0;
    }
    {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;

        if (FastSqrt(dx * dx + dz * dz) < reach) {
            return 1;
        }
        return 0;
    }
}

/* SMUSHY_PHASE_WAITING: grabs a standing level player that comes close. */
static inline void GrabNearbyPlayer(SmushyState *sub, Actor *actor) {
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        if (((ModelExtraData *) player->extraData)->pose == MOVEMENT_POSE_RESTING) {
            if (IsPlayerFlatNear(player, actor, 3.0f)) {
                ModelExtraData *playerExtra = player->extraData;

                playerExtra->pose = MOVEMENT_POSE_CARRIED;
                sub->phase = SMUSHY_PHASE_GRAB;
                sub->grabbed = 1;
                StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_GRAB);
            }
        }
    }
}

/* SMUSHY_PHASE_RELEASE_WAIT: lets go once the level player is gone or has
 * moved away. */
static inline void ReleaseLeavingPlayer(SmushyState *sub, Actor *actor) {
    Actor *player = g_levelData->player;

    if (player == NULL) {
        sub->phase = SMUSHY_PHASE_GONE_WAIT;
        StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_PLAYER_GONE);
    } else if (!IsPlayerFlatNear(player, actor, 3.0f)) {
        sub->phase = SMUSHY_PHASE_GONE_WAIT;
        StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_PLAYER_GONE);
    }
}

/* TickSmushy, SMUSHY_PHASE_GRAB. */
static inline void TickSmushyGrab(Scene *scene, Actor *actor, SmushyState *sub) {
    Actor *log = sub->log;

    ResetAnimationPlayback(log);
    AppendAnimationFrame(log, sub->ids[0], 2.0f, 0);
    AppendAnimationFrame(log, sub->ids[1], 0.46666667f, 0);
    AppendAnimationFrame(log, sub->ids[1], 0.06666667f, 0);
    AppendAnimationFrame(log, sub->ids[3], 0.06666667f, 0);
    AppendAnimationFrame(log, sub->ids[2], 0.26666668f, 0);
    AppendAnimationFrame(log, sub->ids[2], 0.13333334f, 0);
    AppendAnimationFrame(log, sub->ids[1], 0.0f, 0);
    SetAnimationFramesRepeats(log, 1);
    sub->timer = 3.0f;
    sub->phase = SMUSHY_PHASE_SQUISH_1;
    PlaySfxAtPositionB(SFX_SMUSHY, &actor->pos, 20.0f);
    StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_SQUISH);
}

/* TickSmushy, SMUSHY_PHASE_SQUISH_1. */
static inline void TickSmushySquish1(Scene *scene, Actor *actor, SmushyState *sub) {
    sub->timer = sub->timer - scene->frameDt;
    if (!(sub->timer > 2.0f)) {
        sub->phase = SMUSHY_PHASE_SQUISH_2;
        StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_SQUISH_2);
    }
}

/* TickSmushy, SMUSHY_PHASE_SQUISH_2. */
static inline void TickSmushySquish2(Scene *scene, Actor *actor, SmushyState *sub) {
    sub->timer = sub->timer - scene->frameDt;
    if (!(sub->timer > 1.0f)) {
        sub->phase = SMUSHY_PHASE_SQUISH_3;
        StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_SQUISH_3);
    }
}

/* TickSmushy, SMUSHY_PHASE_SQUISH_3. */
static inline void TickSmushySquish3(Scene *scene, Actor *actor, SmushyState *sub) {
    sub->timer = sub->timer - scene->frameDt;
    if (!(sub->timer > 0.0f)) {
        sub->phase = SMUSHY_PHASE_THROW;
        StartKeroFiberAt(g_scene->vm, sub->eventCode, KERO_VALUE_FROM_PTR(actor), SMUSHY_EVENT_THROW);
    }
}

/* TickSmushy, SMUSHY_PHASE_RECOVER. */
static inline void TickSmushyRecover(Scene *scene, Actor *actor, SmushyState *sub) {
    Actor *log = sub->log;

    sub->timer = sub->timer - scene->frameDt;
    if (!(sub->timer > 0.0f)) {
        ResetAnimationPlayback(log);
        AppendAnimationFrame(log, sub->ids[0], 0.5f, 0);
        AppendAnimationFrame(log, sub->ids[4], 0.8333333f, 0);
        AppendAnimationFrame(log, sub->ids[5], 0.6666667f, 0);
        SetAnimationFramesRepeats(log, -1);
        sub->phase = SMUSHY_PHASE_RELEASE_WAIT;
    }
}

/* TickSmushy, SMUSHY_PHASE_AWAY. */
static inline void TickSmushyAway(Scene *scene, Actor *actor, SmushyState *sub) {
    if (g_levelData->player == NULL) {
        sub->phase = SMUSHY_PHASE_WAITING;
    } else if (!IsLevelPlayerNear(actor, 0.8f, 0.3f)) {
        sub->phase = SMUSHY_PHASE_WAITING;
    }
}

/* TickSmushy, SMUSHY_PHASE_GONE_WAIT. */
static inline void TickSmushyGoneWait(Scene *scene, Actor *actor, SmushyState *sub) {
    if (g_levelData->player == NULL) {
        sub->phase = SMUSHY_PHASE_WAITING;
    }
}

/**
 * @note Address: 0x80041CD4
 * @note Size: 0x5BC
 *
 * Tick callback of a Smushy (ACTOR_CODE_SMUSHY, Bottle Cap #33), which grabs the level player, plays
 * a scripted sequence and throws it. While `busy` is set nothing runs.
 * By SmushyPhase: WAITING waits for a standing (MOVEMENT_POSE_RESTING) player within 3.0f
 * of the gadget on the ground and takes it (MOVEMENT_POSE_CARRIED, `grabbed`, script event
 * 1, GRAB). GRAB logs the squish sequence on the `log` actor and plays a
 * sound (SMUSHY_EVENT_SQUISH, SQUISH_1); SQUISH_1, SQUISH_2 and SQUISH_3 count the
 * timer down to 2.0f, 1.0f and 0.0f seconds, each ending with the next
 * script event; THROW throws the player (ThrowFrogFromSmushy, which goes
 * to RECOVER); RECOVER counts out its timer and logs the idle loop
 * (RELEASE_WAIT). RELEASE_WAIT waits for the player to be gone or away
 * (SMUSHY_EVENT_PLAYER_GONE, GONE_WAIT); AWAY and GONE_WAIT go back to WAITING once the
 * player is away or gone. Whenever `grabbed` is set the player is kept in
 * MOVEMENT_POSE_CARRIED. Returns 0.
 */
s32 TickSmushy(Scene *scene, Actor *actor) {
    SmushyExtraData *extra = actor->extraData;
    SmushyState *sub = &extra->state;

    if (sub->busy == 0) {
        switch (sub->phase) {
        case SMUSHY_PHASE_WAITING:
            GrabNearbyPlayer(sub, actor);
            break;
        case SMUSHY_PHASE_GRAB:
            TickSmushyGrab(scene, actor, sub);
            break;
        case SMUSHY_PHASE_SQUISH_1:
            TickSmushySquish1(scene, actor, sub);
            break;
        case SMUSHY_PHASE_SQUISH_2:
            TickSmushySquish2(scene, actor, sub);
            break;
        case SMUSHY_PHASE_SQUISH_3:
            TickSmushySquish3(scene, actor, sub);
            break;
        case SMUSHY_PHASE_THROW:
            ThrowFrogFromSmushy(scene, actor, sub);
            break;
        case SMUSHY_PHASE_RECOVER:
            TickSmushyRecover(scene, actor, sub);
            break;
        case SMUSHY_PHASE_RELEASE_WAIT:
            ReleaseLeavingPlayer(sub, actor);
            break;
        case SMUSHY_PHASE_AWAY:
            TickSmushyAway(scene, actor, sub);
            break;
        case SMUSHY_PHASE_GONE_WAIT:
            TickSmushyGoneWait(scene, actor, sub);
            break;
        }
    }
    if (sub->grabbed != 0) {
        ((ModelExtraData *) g_levelData->player->extraData)->pose = MOVEMENT_POSE_CARRIED;
    }
    return 0;
}

/**
 * @note Address: 0x80041C88
 * @note Size: 0x4C
 *
 * Pauses the owner's child's first two particle tasks (PARTICLE_TASK_PAUSED).
 */
s32 PauseEmitterTasks(Actor *node, AnimationFollow *follow) {
    Actor *emitter = node->child;
    ParticleEmitter *item;

    if (emitter == NULL) {
        return 0;
    }
    item = emitter->particleTasks[0];
    if (item != NULL) {
        item->header.flags |= PARTICLE_TASK_PAUSED;
    }
    item = emitter->particleTasks[1];
    if (item != NULL) {
        item->header.flags |= PARTICLE_TASK_PAUSED;
    }
    return 0;
}

/**
 * @note Address: 0x80041C40
 * @note Size: 0x48
 *
 * Sums how many particles the owner's child's first two tasks (the shadow's
 * two particleTasks) still have live. Returns 1 if there is no child or the
 * total is 0, else 0.
 */
s32 AreEmitterTasksIdle(Actor *node, AnimationFollow *follow) {
    Actor *emitter = node->child;
    ParticleEmitter *a;
    ParticleEmitter *b;
    s32 total = 0;

    if (emitter == NULL) {
        return 1;
    }
    a = emitter->particleTasks[0];
    if (a != NULL) {
        total = a->liveCount;
    }
    b = emitter->particleTasks[1];
    if (b != NULL) {
        total += b->liveCount;
    }
    return !total;
}

/**
 * @note Address: 0x80041B44
 * @note Size: 0x120
 *
 * Creates the actor SpawnFollowAnimation makes from `a` at (0, 1, 0), clears its
 * 0x20000040 flags and sets 0x100000, gives it a particle actor whose two
 * scale words (+0x68, +0x6C) are the tasks AllocParticleTaskFromPreset makes for kinds 0
 * (size 0x20) and 1 (size 0x40) from the actor's position, marks that
 * actor the same way, and installs PauseEmitterTasks and AreEmitterTasksIdle as the first
 * actor's sub-state callbacks with `value`. Returns the first actor.
 */
Actor *SpawnSmushyEmitter(Actor *owner, f32 value) {
    f32 zero = 0.0f;
    Actor *actor = SpawnFollowAnimation(owner, zero, 1.0f, 0.0f);
    Actor *shadow;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= ACTOR_FLAG_DYNAMIC;
    shadow = AllocActor(ACTOR_TYPE_PARTICLE, actor, -1);
    shadow->particleTasks[0] = AllocParticleTaskFromPreset(shadow, 0, 0x20, &actor->pos, actor);
    shadow->particleTasks[1] = AllocParticleTaskFromPreset(shadow, 1, 0x40, &actor->pos, actor);
    shadow->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    shadow->flags |= ACTOR_FLAG_DYNAMIC;
    StartFollowLimitTimer(actor, value, PauseEmitterTasks, AreEmitterTasksIdle);
    return actor;
}

/**
 * @note Address: 0x80041B28
 * @note Size: 0x1C
 *
 * Sets the Smushy's throw: its launch speed, and its launch angle from
 * `angleDeg` (degrees, negated and stored in radians).
 */
void SetSmushyLaunch(Actor *actor, f32 launchSpeed, f32 angleDeg) {
    f32 launchAngle = DEG_TO_RAD(1.0f) * -angleDeg;
    SmushyExtraData *extraData = actor->extraData;

    extraData->state.launchSpeed = launchSpeed;
    extraData->state.launchAngle = launchAngle;
}

/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 *
 * Sets actor's extra-data buffer's own +0x44/+0x48/+0x4C fields to
 * `pitchDeg` in radians, `value`, and `yawDeg` in radians.
 */
void SetSmushySpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    SmushyExtraData *sub = ctx->extraData;

    sub->state.spreadDir = DEG_TO_RAD(1.0f) * pitchDeg;
    sub->state.spreadSpeed = value;
    sub->state.spreadAngle = DEG_TO_RAD(1.0f) * yawDeg;
}
