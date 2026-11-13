#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/MammothEventExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/DispatchActorHit.h"
#include <stddef.h>
#include "game/MammothEvent.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/ShapeSkinning.h"
#include "game/SoundPlayback.h"
#include "game/FrogMovement.h"
#include "game/FastSqrt.h"
#include "game/SfxIds.h"
#include "game/ModelAnim.h"

/**
 * @note Address: 0x8004E184
 * @note Size: 0x158
 *
 * Makes a coded actor that copies `source`'s vectors (position, basis
 * rows, scale and the two unnamed ones), its shapeIndex, and flags it as a copy
 * (bit 0x40, low six bits of byte 0x1B cleared). `source` gets
 * flag bit 0x08000000. The copy's extra data (ACTOR_CODE_MAMMOTH_EVENT) remembers `source`
 * `nearActor` and `eventIndex`. Returns the copy.
 */
Actor *SpawnMammothEvent(Actor *source, Actor *nearActor, s32 eventIndex) {
    Actor *copy = AllocActor(ACTOR_TYPE_SHAPE, source, -1);
    MammothEventExtraData *extra;

    copy->extentMin = source->extentMin;
    copy->extentMax = source->extentMax;
    copy->pos = source->pos;
    copy->rot[0] = source->rot[0];
    copy->rot[1] = source->rot[1];
    copy->rot[2] = source->rot[2];
    copy->scale = source->scale;
    copy->flags |= ACTOR_FLAG_HIDDEN;
    copy->drawKindByte = DRAW_KIND_DEFAULT;
    copy->shapeIndex = source->shapeIndex;
    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(copy, ACTOR_CODE_MAMMOTH_EVENT);
    extra = copy->extraData;
    extra->state = MAMMOTH_EVENT_STATE_WAITING;
    extra->source = source;
    extra->nearActor = nearActor;
    extra->eventIndex = eventIndex;
    return copy;
}

/**
 * @note Address: 0x8004E170
 * @note Size: 0x14
 *
 * Increments the actor's `paused` counter. Pairs with ResumeMammothEvent;
 * reached through g_keroNatives.
 */
void PauseMammothEvent(Actor *actor) {
    MammothEventExtraData *extraData = actor->extraData;
    extraData->paused += 1;
}

/**
 * @note Address: 0x8004E15C
 * @note Size: 0x14
 *
 * Decrements the actor's `paused` counter. Pairs with PauseMammothEvent;
 * reached through g_keroNatives.
 */
void ResumeMammothEvent(Actor *actor) {
    MammothEventExtraData *extraData = actor->extraData;
    extraData->paused -= 1;
}

/* True when `nearActor` exists and `target` is within 6.0 units of it on the
 * ground plane. Used by MAMMOTH_EVENT_STATE_WAITING and _WAITING_AGAIN. */
static inline BOOL IsNearCompareActor(MammothEventExtraData *sub, Actor *target) {
    Actor *cmp = sub->nearActor;
    f32 dx, dz;

    if (target == NULL) {
        return FALSE;
    }
    if (cmp == NULL) {
        return FALSE;
    }
    dx = target->pos.x - cmp->pos.x;
    dz = target->pos.z - cmp->pos.z;
    if (FastSqrt(dx * dx + dz * dz) < 6.0f) {
        return TRUE;
    }
    return FALSE;
}

/* Puts the mammoth in MAMMOTH_EVENT_STATE_RECOVER and points the player's launch direction along the ground
 * from the owner to the player (unchanged when they coincide). */
static inline void AimMammothLaunch(MammothEventExtraData *sub, Actor *target, Actor *owner, MotionSweep *ctx) {
    f32 dz;
    f32 dx;
    f32 distSq;

    sub->state = MAMMOTH_EVENT_STATE_RECOVER;
    dx = target->pos.x - owner->pos.x;
    dz = target->pos.z - owner->pos.z;
    distSq = dx * dx + dz * dz;
    if (distSq != 0.0f) {
        f32 inv = FastInvSqrt(distSq);

        ctx->anchor.x = dx * inv;
        ctx->anchor.y = 0.0f;
        ctx->anchor.z = dz * inv;
    }
}

/* Aims the player away from the owner and launches it. */
static inline void LaunchPlayerFromMammoth(Actor *target, MammothEventExtraData *sub, Actor *owner) {
    ModelExtraData *targetExtra = target->extraData;
    MotionSweep *ctx = targetExtra->sweep;

    AimMammothLaunch(sub, target, owner, ctx);
    LaunchFrog(target, 0, 4.5f, -1.3f);
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_WAITING. */
static inline void TickMammothEventWaiting(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *target = g_levelData->player;

    if (target == NULL) {
        return;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return;
    }
    if (((ModelExtraData *) target->extraData)->pose != MOVEMENT_POSE_RESTING) {
        return;
    }
    if (IsNearCompareActor(sub, target)) {
        Actor *owner = sub->source;

        ((ModelExtraData *) owner->extraData)->flags |= MODEL_ANIM_HOLD;
        ((ModelExtraData *) target->extraData)->pose = MOVEMENT_POSE_CARRIED;
        sub->state = MAMMOTH_EVENT_STATE_GRABBED;
        sub->holdPlayer = 1;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_GRAB);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_WAITING_AGAIN. */
static inline void TickMammothEventWaitingAgain(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *target = g_levelData->player;

    if (target == NULL) {
        return;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        sub->state = MAMMOTH_EVENT_STATE_WAITING;
        return;
    }
    if (((ModelExtraData *) target->extraData)->pose != MOVEMENT_POSE_RESTING) {
        return;
    }
    if (IsNearCompareActor(sub, target)) {
        Actor *owner = sub->source;

        ((ModelExtraData *) owner->extraData)->flags |= MODEL_ANIM_HOLD;
        ((ModelExtraData *) target->extraData)->pose = MOVEMENT_POSE_CARRIED;
        sub->state = MAMMOTH_EVENT_STATE_GRABBED;
        sub->holdPlayer = 1;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_GRAB);
    } else {
        sub->state = MAMMOTH_EVENT_STATE_WAITING;
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_GRABBED. */
static inline void TickMammothEventGrabbed(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    sub->state = MAMMOTH_EVENT_STATE_ANIM_START;
    PlaySfxAtPositionB(SFX_MAMMOTH_STATE_2, &actor->pos, 50.0f);
    StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_ANIM_START);
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_START. */
static inline void TickMammothEventAnimStart(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    ownerExtra->flags |= MODEL_ANIM_HOLD;
    SwitchAnimChannel(owner, MAMMOTH_ANIM_AC);
    sub->sfxPlayed = 0;
    sub->state = MAMMOTH_EVENT_STATE_ANIM_1;
    StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_ANIM_1);
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_1. */
static inline void TickMammothEventAnim1(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    if (sub->sfxPlayed == 0 && ownerExtra->animTime > 0x14a) {
        sub->sfxPlayed = 1;
        PlaySfxAtPositionB(SFX_MAMMOTH_ANIM_MARK, &actor->pos, 50.0f);
    }
    if (ownerExtra->animTime >= 0x3e8) {
        sub->state = MAMMOTH_EVENT_STATE_ANIM_2;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_ANIM_2);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_2. */
static inline void TickMammothEventAnim2(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    if (ownerExtra->animTime >= 0x7d0) {
        sub->state = MAMMOTH_EVENT_STATE_ANIM_3;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_ANIM_3);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_3. */
static inline void TickMammothEventAnim3(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    if (ownerExtra->animTime >= 0xbb8) {
        PlaySfxAtPositionB(SFX_HOLD_RELEASE, &actor->pos, 50.0f);
        sub->countdown = 0.5f;
        sub->state = MAMMOTH_EVENT_STATE_RELEASE_WAIT;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_RELEASE);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_RELEASE_WAIT. */
static inline void TickMammothEventReleaseWait(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    sub->countdown = sub->countdown - scene->frameDt;
    if (!(sub->countdown > 0.0f)) {
        sub->state = MAMMOTH_EVENT_STATE_LAUNCH;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_LAUNCH);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_LAUNCH. */
static inline void TickMammothEventLaunch(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    Actor *target = g_levelData->player;
    LaunchPlayerFromMammoth(target, sub, owner);
    sub->recoverTime = 0.0f;
    owner->flags &= ~ACTOR_FLAG_SOLID;
    sub->holdPlayer = 0;
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_RECOVER. */
static inline void TickMammothEventRecover(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *target = g_levelData->player;
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra;

    if (target != NULL) {
        return;
    }
    ownerExtra = owner->extraData;
    if (ownerExtra->flags & MODEL_ANIM_DONE) {
        ownerExtra->flags &= ~MODEL_ANIM_HOLD;
        SwitchAnimChannel(owner, MAMMOTH_ANIM_STAND);
    }
    sub->recoverTime += scene->frameDt;
    if (ownerExtra->pose == MOVEMENT_POSE_IDLE && sub->recoverTime > 2.0f) {
        owner->flags |= ACTOR_FLAG_SOLID;
        sub->state = MAMMOTH_EVENT_STATE_WAITING;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, KERO_VALUE_FROM_PTR(actor), MAMMOTH_EVENT_MSG_RECOVERED);
    }
}

/**
 * @note Address: 0x8004DB6C
 * @note Size: 0x5F0
 *
 * Tick of the mammoth event. Unless it is paused, runs the step for its
 * state (MammothEventState): it waits for a resting player near `nearActor`
 * and holds it, plays the mammoth's animation (MAMMOTH_ANIM_AC) through
 * its marks with a sound at each, lets go, launches the player away from
 * the mammoth after half a second, and once the player is gone and the
 * mammoth is idle again for two seconds goes back to waiting. Each step
 * sends its MammothEventMessage to the event script. Every frame it then
 * advances the mammoth's animation, clears `touched`, and keeps the player
 * in MOVEMENT_POSE_CARRIED while `holdPlayer` is set.
 */
s32 TickMammothEvent(Scene *scene, Actor *actor) {
    MammothEventExtraData *sub = actor->extraData;

    if (sub->paused == 0) {
        switch (sub->state) {
        case MAMMOTH_EVENT_STATE_WAITING:
            TickMammothEventWaiting(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_WAITING_AGAIN:
            TickMammothEventWaitingAgain(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_GRABBED:
            TickMammothEventGrabbed(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_ANIM_START:
            TickMammothEventAnimStart(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_ANIM_1:
            TickMammothEventAnim1(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_ANIM_2:
            TickMammothEventAnim2(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_ANIM_3:
            TickMammothEventAnim3(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_RELEASE_WAIT:
            TickMammothEventReleaseWait(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_LAUNCH:
            TickMammothEventLaunch(scene, actor, sub);
            break;
        case MAMMOTH_EVENT_STATE_RECOVER:
            TickMammothEventRecover(scene, actor, sub);
            break;
        }
    }

    AdvanceAnimTimerAndEvaluate(sub->source, scene->frameDt);
    sub->touched = 0;
    if (sub->holdPlayer != 0) {
        ((ModelExtraData *) g_levelData->player->extraData)->pose = MOVEMENT_POSE_CARRIED;
    }
    return 0;
}

/**
 * @note Address: 0x8004DB58
 * @note Size: 0x14
 *
 * Sets the event's `touched` flag and returns it.
 */
s32 MarkMammothEventTouched(Actor *actor) {
    MammothEventExtraData *extra = actor->extraData;
    extra->touched = 1;
    return extra->touched;
}
