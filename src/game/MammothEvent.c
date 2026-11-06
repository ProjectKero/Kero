#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/MammothEventExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include <stddef.h>
#include "game/MammothEvent.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/ShapeSkinning.h"
#include "game/SoundPlayback.h"
#include "game/ActorMovement.h"
#include "game/FastSqrt.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x8004E184
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Makes a coded actor that copies `source`'s vectors (position, basis
 * rows, scale and the two unnamed ones), its shapeIndex, and flags it as a copy
 * (bit 0x40, low six bits of byte 0x1B cleared). `source` gets
 * flag bit 0x08000000. The copy's extra data (code 0xA) remembers `source`
 * and the two values `nearActor` and `eventIndex`. Returns the copy.
 */
Actor *SpawnMammothEvent(Actor *source, s32 nearActor, s32 eventIndex) {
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
    copy->drawKindByte = 0;
    copy->shapeIndex = source->shapeIndex;
    source->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(copy, ACTOR_CODE_MAMMOTH_EVENT);
    extra = copy->extraData;
    extra->state = MAMMOTH_EVENT_STATE_WAITING;
    extra->source = source;
    extra->nearActor = (Actor *) nearActor;
    extra->eventIndex = eventIndex;
    return copy;
}

/**
 * @note Address: 0x8004E170
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeMammothEvent;
 * reached through g_keroNatives.
 */
void PauseMammothEvent(Actor *actor) {
    MammothEventExtraData *extraData = actor->extraData;
    extraData->paused += 1;
}

/**
 * @note Address: 0x8004E15C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseMammothEvent;
 * reached through g_keroNatives.
 */
void ResumeMammothEvent(Actor *actor) {
    MammothEventExtraData *extraData = actor->extraData;
    extraData->paused -= 1;
}

/* True when the compare-actor at `sub+0x2c` exists and `target` is within
 * 6.0 units of it on the ground plane. Used by states 0 and 1. */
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

/* Puts the mammoth in its state 9 and points the player's launch direction along the ground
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
    ResetWalkerForLaunch(target, 0, 4.5f, -1.3f);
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
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_GRAB);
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
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_GRAB);
    } else {
        sub->state = MAMMOTH_EVENT_STATE_WAITING;
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_GRABBED. */
static inline void TickMammothEventGrabbed(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    sub->state = MAMMOTH_EVENT_STATE_ANIM_START;
    PlaySfxAtPositionB(SFX_MAMMOTH_STATE_2, &actor->pos, 50.0f);
    StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_ANIM_START);
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_START. */
static inline void TickMammothEventAnimStart(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    ownerExtra->flags |= MODEL_ANIM_HOLD;
    SwitchAnimChannel(owner, 1);
    sub->sfxPlayed = 0;
    sub->state = MAMMOTH_EVENT_STATE_ANIM_1;
    StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_ANIM_1);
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
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_ANIM_2);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_ANIM_2. */
static inline void TickMammothEventAnim2(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    Actor *owner = sub->source;
    ModelExtraData *ownerExtra = owner->extraData;

    if (ownerExtra->animTime >= 0x7d0) {
        sub->state = MAMMOTH_EVENT_STATE_ANIM_3;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_ANIM_3);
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
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_RELEASE);
    }
}

/* TickMammothEvent, MAMMOTH_EVENT_STATE_RELEASE_WAIT. */
static inline void TickMammothEventReleaseWait(Scene *scene, Actor *actor, MammothEventExtraData *sub) {
    sub->countdown = sub->countdown - scene->frameDt;
    if (!(sub->countdown > 0.0f)) {
        sub->state = MAMMOTH_EVENT_STATE_LAUNCH;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_LAUNCH);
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
        SwitchAnimChannel(owner, 0);
    }
    sub->recoverTime += scene->frameDt;
    if (ownerExtra->pose == MOVEMENT_POSE_IDLE && sub->recoverTime > 2.0f) {
        owner->flags |= ACTOR_FLAG_SOLID;
        sub->state = MAMMOTH_EVENT_STATE_WAITING;
        StartKeroFiberAt(g_scene->vm, sub->eventIndex, (s32) actor, MAMMOTH_EVENT_MSG_RECOVERED);
    }
}

/**
 * @note Address: 0x8004DB6C
 * @note Size: 0x5F0
 * @note Match: 100%
 *
 * A real 2-argument `(a, self)` state machine, dispatched on `actor`'s
 * own `extraData->0x1c` state byte (0-9). No-ops entirely if `extraData->0x1d`
 * is set or the state is out of range.
 *
 * States 0/1: wait for the active target (`g_levelData+0x294`) to
 * come within 6.0 units of the state's own `+0x2c` compare-actor
 * (`IsNearCompareActor` above); on success, flags the owner
 * actor's (`+0x28`) own extraData bit 0x40000000, sets the compare
 * actor's own extraData `+0x7a` to 8, advances to state 2, and
 * dispatches event 1.
 * State 2: plays SFX 0x126, advances to state 3, dispatches event 2.
 * State 3: sets the owner's own extraData bit 0x40000000 (again),
 * switches the owner's anim channel to 0, advances to state 4,
 * dispatches event 3.
 * State 4: if the owner's own extraData `+0xb8` counter exceeds
 * 0x14a, plays SFX 0x127 (once, via its own `+0x1f` guard byte); once
 * it reaches 0x3e8, advances to state 5 and dispatches event 4.
 * State 5/6: same counter gated at 0x7d0/0xbb8 - state 6 additionally
 * plays SFX 0x160 and seeds `+0x24` with 0.5 before advancing (SFX
 * `+0x24` becomes a countdown for state 7).
 * State 7: counts `+0x24` down by `delta`; once it reaches 0,
 * advances to state 8 and dispatches event 8.
 * State 8: moves on to state 9, aims the player's sweep (its
 * ModelExtraData.sweep anchor) along the source-to-player direction
 * on the ground plane, relaunches the player (ResetWalkerForLaunch),
 * clears recoverTime and holdPlayer and makes the source non-solid.
 * State 9: no-ops if a target is already active; otherwise clears an
 * owner extraData flag, switches its anim channel to 0, integrates
 * `+0x34` by `delta`, and once it exceeds 2.0 (gated on the owner's
 * own extraData `+0x7a` being 0), sets owner flag bit 4, resets to
 * state 0, and dispatches event 7.
 *
 * Common tail (always runs): `AdvanceAnimTimerAndEvaluate(a, delta)`,
 * clears `extraData->0x1e`, and if `+0x20` is set, stores 8 into
 * `g_levelData`'s own current-target extraData `+0x7a`.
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
 * @note Match: 100%
 *
 * Sets the event's `touched` flag and returns it.
 */
s32 MarkMammothEventTouched(Actor *actor) {
    MammothEventExtraData *extra = actor->extraData;
    extra->touched = 1;
    return extra->touched;
}
