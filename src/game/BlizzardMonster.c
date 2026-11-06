#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorCode.h"
#include "game/BlizzardMonster.h"
#include "game/Actor.h"
#include "game/ParticleEmitter.h"
#include "game/MathConstants.h"
#include "game/BlizzardMonsterExtraData.h"
#include "game/StickWiggle.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorPool.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/SoundPlayback.h"
#include "game/FrogMovement.h"
#include "game/KeroVM.h"
#include "game/AnimationNodeState.h"
#include "game/ActorTreeOps.h"
#include "game/ActorAlloc.h"
#include "game/DolphinRuntimeState.h"
#include "dolphin/mtx.h"

/* One frame at 30 fps: motion hold times are whole frames times this. */
#define SECONDS_PER_FRAME (1.0f / 30.0f)
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ModelExtraData.h"
#include "game/SfxIds.h"

/* Gives `part` a copy of `owner` and a child to show `shape` with, driven
 * by `tick`. */
static inline void StartBlizzardMonsterPart(Actor *owner, BlizzardMonsterBody *body, BlizzardMonsterPart *part, u16 shape,
                                            AnimationFrameFn tick) {
    Actor *copy = AllocActor(ACTOR_TYPE_SHAPE, owner, -1);
    AnimationNodeState *childExtra;

    copy->shapeIndex = owner->shapeIndex;
    copy->extentMin = owner->extentMin;
    copy->extentMax = owner->extentMax;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED);
    copy->flags |= ACTOR_FLAG_HIDDEN;
    part->copy = copy;
    part->copy->flags |= ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_DYNAMIC;
    part->child = AllocShapeFramesAnimation(part->copy);
    part->child->flags |= ACTOR_FLAG_DYNAMIC;
    childExtra = part->child->extraData;
    part->copy->shapeIndex = shape;
    part->body = body;
    part->shape = shape;
    part->step = 0;
    childExtra->u.frames.onFrame = tick;
    childExtra->u.frames.onFrameArg = part;
    tick(&childExtra->u.frames, part);
}

/* The end of every piece's tick: the child's two history entries, the
 * outgoing shape held for `hold` seconds and the new one, then the shape
 * becomes the current one. */
static inline void ShowBlizzardMonsterShape(BlizzardMonsterPart *part, u16 oldShape, u16 shape, f32 hold) {
    Actor *child = part->child;

    ResetAnimationPlayback(child);
    AppendAnimationFrame(child, oldShape, hold, 0);
    AppendAnimationFrame(child, shape, 0.0f, 0);
    SetAnimationFramesRepeats(child, 1);
    part->shape = shape;
}

/* Advances `part` to its next step, wrapping to 0 after `count` steps. */
static inline void CycleBlizzardMonsterStep(BlizzardMonsterPart *part, u16 count) {
    if (++part->step == count) {
        part->step = 0;
    }
}

/**
 * @note Address: 0x80059C44
 * @note Size: 0x310
 * @note Match: 100%
 *
 * The tick of the face: steps through its ten poses (shapes[0..9]) for the
 * body's current mode.
 */
void TickBlizzardMonsterFace(AnimationFrames *seq, void *arg) {
    BlizzardMonsterPart *part = arg;
    f32 hold = SECONDS_PER_FRAME;
    BlizzardMonsterBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;

    switch (body->mode) {
    case BLIZZARD_MODE_CALM:
        switch (part->step) {
        case 0:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[1];
            break;
        case 1:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[2];
            break;
        case 2:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[3];
            break;
        case 3:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[0];
            break;
        }
        CycleBlizzardMonsterStep(part, 4);
        break;
    case BLIZZARD_MODE_NOTICE:
        switch (part->step) {
        case 0:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[1];
            break;
        case 1:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[2];
            break;
        case 2:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[3];
            break;
        case 3:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[0];
            break;
        case 4:
            hold = 11 * SECONDS_PER_FRAME;
            shape = body->shapes[4];
            break;
        case 5:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[5];
            break;
        case 6:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[6];
            break;
        case 7:
            hold = 4 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 8:
            hold = 10 * SECONDS_PER_FRAME;
            shape = body->shapes[8];
            break;
        }
        if (part->step < 9) {
            part->step++;
        }
        break;
    case BLIZZARD_MODE_SWIRL:
        switch (part->step) {
        case 0:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 1:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[9];
            break;
        case 2:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 3:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[8];
            break;
        }
        CycleBlizzardMonsterStep(part, 4);
        break;
    case BLIZZARD_MODE_BLOW:
        switch (part->step) {
        case 0:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 1:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[9];
            break;
        case 2:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 3:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[8];
            break;
        case 4:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[7];
            break;
        case 5:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[6];
            break;
        case 6:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[4];
            break;
        case 7:
            hold = 3 * SECONDS_PER_FRAME;
            shape = body->shapes[0];
            break;
        default:
            body->mode = BLIZZARD_MODE_CALM;
            part->step = 0;
            break;
        }
        if (part->step < 8) {
            part->step++;
        }
        break;
    }
    ShowBlizzardMonsterShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x800599EC
 * @note Size: 0x258
 * @note Match: 100%
 *
 * The tick of the second funnel layer: the first one's sizes and timing,
 * without the size bookkeeping.
 */
void TickBlizzardMonsterFunnelB(AnimationFrames *seq, void *arg) {
    BlizzardMonsterPart *part = arg;
    f32 hold = SECONDS_PER_FRAME;
    BlizzardMonsterBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;

    switch (body->mode) {
    case BLIZZARD_MODE_CALM:
        switch (part->step) {
        case 0:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[13];
            break;
        case 1:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        }
        CycleBlizzardMonsterStep(part, 2);
        break;
    case BLIZZARD_MODE_NOTICE:
        switch (part->step) {
        case 0:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[13];
            break;
        case 1:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        case 2:
            hold = 11 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        case 3:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[11];
            break;
        case 4:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[11];
            break;
        case 5:
            hold = 4 * SECONDS_PER_FRAME;
            shape = body->shapes[12];
            break;
        case 6:
            hold = 10 * SECONDS_PER_FRAME;
            shape = body->shapes[12];
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case BLIZZARD_MODE_SWIRL:
        switch (part->step) {
        case 0:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[12];
            break;
        }
        break;
    case BLIZZARD_MODE_BLOW:
        switch (part->step) {
        case 0:
            hold = 12 * SECONDS_PER_FRAME;
            shape = body->shapes[12];
            break;
        case 1:
            hold = 6 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        case 2:
            hold = 5 * SECONDS_PER_FRAME;
            shape = body->shapes[11];
            break;
        case 3:
            hold = 5 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        case 4:
            hold = 9 * SECONDS_PER_FRAME;
            shape = body->shapes[10];
            break;
        default:
            body->mode = BLIZZARD_MODE_CALM;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowBlizzardMonsterShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x800596A4
 * @note Size: 0x348
 * @note Match: 100%
 *
 * The tick of the first funnel layer, which cycles through its four sizes
 * (shapes[10..13]). Which it shows next depends on the body's mode and the
 * step it has reached, and it records which size that is (body->pose, with
 * the one before in body->prevPose).
 */
void TickBlizzardMonsterFunnelA(AnimationFrames *seq, void *arg) {
    BlizzardMonsterPart *part = arg;
    f32 hold = SECONDS_PER_FRAME;
    BlizzardMonsterBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;

    switch (body->mode) {
    case BLIZZARD_MODE_CALM:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        }
        CycleBlizzardMonsterStep(part, 2);
        break;
    case BLIZZARD_MODE_NOTICE:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[10];
            hold = 11 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 3:
            shape = body->shapes[11];
            hold = 6 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 4:
            shape = body->shapes[11];
            hold = 6 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 5:
            shape = body->shapes[12];
            hold = 4 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 6:
            shape = body->shapes[12];
            hold = 10 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case BLIZZARD_MODE_SWIRL:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        break;
    case BLIZZARD_MODE_BLOW:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = 12 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 1:
            shape = body->shapes[10];
            hold = 6 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[11];
            hold = 5 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 3:
            shape = body->shapes[10];
            hold = 5 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 4:
            shape = body->shapes[10];
            hold = 9 * SECONDS_PER_FRAME;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        default:
            body->mode = BLIZZARD_MODE_CALM;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowBlizzardMonsterShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x80059090
 * @note Size: 0x614
 * @note Match: 100%
 *
 * Makes `owner` a Blizzard Monster: the Blizzard Monster of the ice stage
 * (the only stage using it is ice2): a tornado with one big eye and a
 * jagged mouth. Three animated pieces, each a copy of the owner with a
 * child that shows one shape index at a time: the face (slots 50-59, ten
 * poses, each the head, the eye with its black pupil and the mouth) and two
 * layers of swirling funnel (slots 60-63 and 64-67, four sizes each, in
 * rest, squashed and stretched forms; 68 is a small glint). The 19
 * g_actorTable slots in `slots` become the shape indices the pieces choose
 * from, `eventIndex` is kept and a sound emitter is started.
 */
Actor *InitBlizzardMonster(Actor *owner, BlizzardMonsterSlots *slots, s32 eventIndex) {
    BlizzardMonsterExtraData *extra;
    BlizzardMonsterBody *body;
    Actor *shapeActor;
    u32 i;

    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_BLIZZARD_MONSTER);
    extra = owner->extraData;
    body = &extra->body;
    body->paused = 0;
    body->hit = 0;
    body->mode = BLIZZARD_MODE_CALM;
    body->pose = 0;
    body->prevPose = 0;
    body->launchCount = 0;
    for (i = 0; (s32) i < 19; i++) {
        shapeActor = g_actorTable[slots->shapes[i] - 1];
        body->shapes[i] = shapeActor->shapeIndex;
    }
    StartBlizzardMonsterPart(owner, body, &body->funnelA, body->shapes[14], TickBlizzardMonsterFunnelA);
    body->funnelA.copy->extentMin = shapeActor->extentMin;
    body->funnelA.copy->extentMax = shapeActor->extentMax;
    StartBlizzardMonsterPart(owner, body, &body->funnelB, body->shapes[10], TickBlizzardMonsterFunnelB);
    body->funnelB.copy->extentMin = shapeActor->extentMin;
    body->funnelB.copy->extentMax = shapeActor->extentMax;
    StartBlizzardMonsterPart(owner, body, &body->face, body->shapes[0], TickBlizzardMonsterFace);
    body->face.copy->extentMin = shapeActor->extentMin;
    body->face.copy->extentMax = shapeActor->extentMax;
    body->state = BLIZZARD_STATE_WAIT;
    body->eventIndex = eventIndex;
    body->sfx = SpawnSfxEmitterActor(SFX_BLIZZARD_WAIT_LOOP, owner, 20.0f);
    owner->flags |= ACTOR_FLAG_DYNAMIC;
    return owner;
}

/**
 * @note Address: 0x8005907C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeBlizzardMonster;
 * reached through g_keroNatives.
 */
void PauseBlizzardMonster(Actor *actor) {
    BlizzardMonsterExtraData *extraData = actor->extraData;
    extraData->body.paused += 1;
}

/**
 * @note Address: 0x80059068
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseBlizzardMonster;
 * reached through g_keroNatives.
 */
void ResumeBlizzardMonster(Actor *actor) {
    BlizzardMonsterExtraData *extraData = actor->extraData;
    extraData->body.paused -= 1;
}

/* Whether the player is in one of the walking poses (9 to 0x1D). */
static inline BOOL IsPlayerInWalkingPose(Actor *player) {
    s32 pose;
    BOOL walking;

    if (player != NULL) {
        pose = ((ModelExtraData *) player->extraData)->pose;
        walking = FALSE;
        if (pose >= MOVEMENT_POSE_LAUNCH_LOCKED && pose <= MOVEMENT_POSE_SLIDE_GROUND_700) {
            walking = TRUE;
        }
        return walking;
    }
    return FALSE;
}

/* Whether the player is inside the monster's cone: within 0.5 below to 14
 * above its ground and closer than a radius that widens with height. Shared
 * by the idle check and state 3. */
static inline s32 IsPlayerNearBlizzard(Actor *player, Actor *actor) {
    f32 dx = player->pos.x - actor->pos.x;
    f32 playerY = player->pos.y;
    f32 dz = player->pos.z - actor->pos.z;
    f32 groundY = actor->pos.y;
    s32 near;

    if (playerY < groundY - 0.5f) {
        near = 0;
    } else if (playerY > 14.0f + groundY) {
        near = 0;
    } else {
        f32 radius = (1.0f / 14.0f) * (playerY - groundY);
        f32 dist = FastSqrt(dx * dx + dz * dz);

        radius = 4.5f * radius + 4.0f;
        if (dist < radius) {
            near = 1;
        } else {
            near = 0;
        }
    }
    return near;
}

/**
 * @note Address: 0x80058D90
 * @note Size: 0x2D8
 * @note Match: 100%
 *
 * State 0 of the Blizzard Monster: waits for the player (in one of its
 * states 9-29) to come within a cone that widens with the player's height
 * above the monster. When it does, the monster notices it: state 1 with the
 * player locked into its state 8, a sound emitter, the direction and distance
 * to the player saved, and one of its launch parameter rows (or a sideways
 * default) picked for later.
 */
void TickBlizzardMonsterIdle(Scene *scene, Actor *actor, BlizzardMonsterBody *body) {
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        s32 playerReady;
        s32 near;

        playerReady = IsPlayerInWalkingPose(player);
        if (playerReady) {
            near = IsPlayerNearBlizzard(player, actor);
            if (near) {
                f32 ox;
                f32 oz;
                f32 inv;

                ((ModelExtraData *) player->extraData)->pose = 8;
                body->state = BLIZZARD_STATE_WOBBLE;
                body->mode = BLIZZARD_MODE_NOTICE;
                body->holdingPlayer = 1;
                if (body->sfx != NULL) {
                    ReleaseActor(g_scene->actorPool, body->sfx);
                }
                body->sfx = SpawnSfxEmitterActor(SFX_BLIZZARD_CHASE_LOOP, actor, 50.0f);
                ox = player->pos.x - actor->pos.x;
                oz = player->pos.z - actor->pos.z;
                inv = FastInvSqrt(ox * ox + oz * oz);
                ox *= inv;
                oz *= inv;
                body->dirX = ox;
                body->dirZ = oz;
                body->invDist = inv;
                body->dist = 1.0f / inv;
                body->riseRate = (player->pos.y - actor->pos.y) / 14.0f;
                body->pullSpeed = 1.0f;
                body->wobbleSpinSpeed = 1.0f;
                body->escaped = 0;
                if (body->launchCount != 0) {
                    s32 row = MTRandom() % body->launchCount;

                    body->launchDirX = body->launch[row].a;
                    body->launchDirZ = body->launch[row].b;
                    body->launchSpeed = body->launch[row].c;
                    body->launchAngle = body->launch[row].d;
                } else {
                    body->launchDirX = -oz;
                    body->launchDirZ = ox;
                    body->launchSpeed = 5.0f;
                    body->launchAngle = -1.3f;
                }
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, BLIZZARD_EVENT_GRAB);
            }
        }
    }
}

/* Restarts the face's and both funnels' animation steps. */
static inline void ResetBlizzardSteps(BlizzardMonsterBody *body) {
    body->face.step = 0;
    body->funnelB.step = 0;
    body->funnelA.step = 0;
}

/**
 * @note Address: 0x80058BFC
 * @note Size: 0x194
 * @note Match: 100%
 *
 * Advances a decaying spring/wobble oscillator: body->0xBC/0xC0 are a pair of
 * linearly-growing phase accumulators (+11*speed and +15.5*speed per call,
 * where speed = scene->4), body->0xAC is a countdown that's decremented by
 * speed*old-0xBC each call. While the countdown is still positive, rotates
 * the (0xA4,0xA8) wobble-offset vector by SinCosPoly(speed * speed*old-0xC0)
 * and adds the rotated, countdown- scaled result onto self's own
 * +0x38/+0x3C/+0x40 (a position/transform, likely the disc's visual offset)
 * via a level-global sub-struct (g_levelData->0x294) - +0x3C additionally
 * involves an body->0xB0/0xB4 coefficient pair. Once the countdown expires,
 * resets the wobble state (0xB8/0xAC/0xC8 to 0, mode bytes 0/3 to 2, 3 u16
 * counters to 0, re-seeds 0xA4/0xA8 from 0x54/0x58) and dispatches
 * StartKeroFiberAt(g_scene->0x44, body->0xF8, (s32) self, BLIZZARD_EVENT_SWIRL) - the same
 * g_scene->0x44 first-argument shape as StartKeroEvent's dispatch calls
 * (see StartBombGrab). The single caller is TickBlizzardMonster.
 */
void UpdateWobbleSpring(Scene *scene, Actor *actor, BlizzardMonsterBody *body) {
    f32 cosAngle;
    f32 sinAngle;
    f32 speed;
    f32 oldPhase1;
    f32 wobbleA;
    f32 oldPhase2;
    f32 wobbleB;
    f32 countdown;
    f32 decay;
    f32 angleMul;
    Actor *player;

    speed = scene->frameDt;
    oldPhase1 = body->pullSpeed;
    decay = speed * oldPhase1;
    player = g_levelData->player;
    angleMul = speed * body->wobbleSpinSpeed;
    body->pullSpeed = ((11.0f * speed) + oldPhase1);
    body->wobbleSpinSpeed = ((15.5f * speed) + body->wobbleSpinSpeed);
    oldPhase2 = body->dist;
    if (oldPhase2 > decay) {
        body->dist = (oldPhase2 - decay);
        countdown = body->dist;
        wobbleA = body->dirX;
        wobbleB = body->dirZ;
        SinCosPoly(&sinAngle, &cosAngle, speed * angleMul);
        body->dirX = ((wobbleA * cosAngle) + (wobbleB * sinAngle));
        body->dirZ = ((wobbleB * cosAngle) - (wobbleA * sinAngle));
        player->pos.x = ((body->dirX * countdown) + actor->pos.x);
        player->pos.z = ((body->dirZ * countdown) + actor->pos.z);
        {
            f32 angleScale = 14.0f * body->riseRate;
            player->pos.y = ((body->invDist * (angleScale * countdown)) + actor->pos.y);
        }
        return;
    }
    body->swirlTurns = 0.0f;
    body->dist = 0.0f;
    body->wigglePhase = 0.0f;
    body->state = BLIZZARD_STATE_SWIRL;
    body->mode = BLIZZARD_MODE_SWIRL;
    ResetBlizzardSteps(body);
    body->dirX = body->launchDirX;
    body->dirZ = body->launchDirZ;
    StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, BLIZZARD_EVENT_SWIRL);
}

/**
 * @note Address: 0x800588B0
 * @note Size: 0x34C
 * @note Match: 100%
 *
 * State 2 of the Blizzard Monster: swirls the player around itself while
 * lifting it, pulling its distance towards 1 and turning its direction by
 * the swirl. Once it has gone round long enough, or the config word's
 * fraction is nearly whole, it flings the player off along a direction
 * turned a little at random (a walker launch with randomly spread speeds)
 * and goes to state 3.
 */
void TickBlizzardMonsterSwirl(Scene *scene, Actor *actor, BlizzardMonsterBody *body) {
    Vec launchDir;
    f32 cosV;
    f32 sinV;
    f32 cosR;
    f32 sinR;
    Actor *player = g_levelData->player;
    f32 dt = scene->frameDt;
    f32 ring;
    f32 step;
    f32 frac;
    f32 oldDirX;
    f32 oldDirZ;

    if (body->escaped == 0) {
        body->escaped = IsStickWiggleGoalReached(g_stickWigglePadSlot);
        SetStickWiggleStage(g_stickWigglePadSlot, body->wigglePhase);
    }
    body->dist += 0.05f * (1.0f - body->dist);
    step = 2.0f * dt;
    ring = body->dist;
    body->wigglePhase += step;
    oldDirX = body->dirX;
    oldDirZ = body->dirZ;
    SinCosPoly(&sinV, &cosV, 6.2831855f * step);
    body->dirX = oldDirX * cosV + oldDirZ * sinV;
    body->dirZ = oldDirZ * cosV - oldDirX * sinV;
    body->swirlTurns += step;
    player->pos.y = 1.6f * dt + player->pos.y;
    {
        f32 scale = 3.0f * ((player->pos.y - actor->pos.y) / 16.0f);

        scale = scale * ring + 2.0f;

        player->pos.x = body->dirX * scale + actor->pos.x;
        player->pos.z = body->dirZ * scale + actor->pos.z;
    }
    if (body->escaped != 0) {
        frac = body->wigglePhase;
        frac -= (s32) frac;
        if (frac < 0.0f) {
            frac = -frac;
        }
    } else {
        frac = 1.0f;
    }
    if (body->swirlTurns > 20.0f || frac < 0.08f) {
        f32 az;
        f32 nx;
        f32 spreadA;
        f32 spreadB;

        SinCosPoly(&sinR, &cosR, RANDOM_SPREAD(body->aimSpread));
        az = body->dirZ;
        nx = -body->dirX;
        body->state = BLIZZARD_STATE_BLOW;
        body->blowTimer = 3.0f;
        launchDir.y = 0.0f;
        launchDir.x = az * cosR - nx * sinR;
        launchDir.z = nx * cosR + az * sinR;
        body->mode = BLIZZARD_MODE_BLOW;
        spreadA = RANDOM_SPREAD(body->speedSpread);
        spreadB = RANDOM_SPREAD(body->angleSpread);
        LaunchFrogAlong(player, &launchDir, body->launchSpeed + spreadA, body->launchAngle + spreadB);
        StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, BLIZZARD_EVENT_BLOW);
        body->holdingPlayer = 0;
    }
}

/* Turns `turned` upright to face along the camera's heading on the ground plane. */
static inline void FaceCamera(Scene *scene, Actor *turned) {
    f32 fz = scene->activeView->camera.forward.z;
    f32 fx = scene->activeView->camera.forward.x;
    f32 fLenSq = fz * fz + fx * fx;

    if (!(fLenSq < 0.0001f)) {
        f32 inv = FastInvSqrt(fLenSq);

        fz *= inv;
        fx *= inv;
        turned->rot[0].x = fz;
        turned->rot[0].y = 0.0f;
        turned->rot[0].z = -fx;
        turned->rot[1].x = 0.0f;
        turned->rot[1].y = 1.0f;
        turned->rot[1].z = 0.0f;
        turned->rot[2].x = fx;
        turned->rot[2].y = 0.0f;
        turned->rot[2].z = fz;
    }
}

/* Enters state 4: the steps restarted, restTimer at 5 and the event fiber
 * at step 4. */
static inline void StartBlizzardState4(BlizzardMonsterBody *body, Actor *actor) {
    body->state = BLIZZARD_STATE_REST;
    ResetBlizzardSteps(body);
    body->restTimer = 5.0f;
    StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, BLIZZARD_EVENT_REST);
}

/* Turns the basis row's x toward its z by the (cos, sin) pair and returns the x it had. */
static inline f32 SpinBasisAxisX(Actor *layer, f32 cosA, f32 z, f32 sinA) {
    f32 x;

    x = layer->rot[2].x;
    layer->rot[2].x = x * cosA + z * sinA;
    return x;
}

/**
 * @note Address: 0x80058454
 * @note Size: 0x45C
 * @note Match: 100%
 *
 * Per-frame update of the Blizzard Monster (actor code 0x1C). Its state
 * byte picks what it is doing: 0 waits for the player (TickBlizzardMonsterIdle),
 * 1 wobbles it (UpdateWobbleSpring), 2 swirls it around (the function
 * below), 3 keeps the sound going and blows until the player leaves its
 * range and 4 rests. Every frame the funnel layers then spin by turning
 * their basis, and the monster is turned to face the camera.
 */
s32 TickBlizzardMonster(Scene *scene, Actor *actor) {
    f32 sinA;
    f32 cosA;
    BlizzardMonsterExtraData *extra = actor->extraData;
    BlizzardMonsterBody *body = &extra->body;
    Actor *player;
    Actor *layer;
    Actor *funnelACopy;
    f32 dt;

    if (body->paused == 0) {
        switch (body->state) {
        case BLIZZARD_STATE_WAIT:
            TickBlizzardMonsterIdle(scene, actor, body);
            break;
        case BLIZZARD_STATE_WOBBLE:
            UpdateWobbleSpring(scene, actor, body);
            break;
        case BLIZZARD_STATE_SWIRL:
            TickBlizzardMonsterSwirl(scene, actor, body);
            break;
        case BLIZZARD_STATE_BLOW:
            player = g_levelData->player;
            if (body->sfx != NULL) {
                ReleaseActor(g_scene->actorPool, body->sfx);
            }
            body->sfx = SpawnSfxEmitterActor(SFX_BLIZZARD_WAIT_LOOP, actor, 20.0f);
            if (body->blowTimer > 0.0f) {
                body->blowTimer -= scene->frameDt;
            } else if (player == NULL) {
                StartBlizzardState4(body, actor);
            } else {
                s32 near;

                near = IsPlayerNearBlizzard(player, actor);
                if (near == 0) {
                    StartBlizzardState4(body, actor);
                }
            }
            break;
        case BLIZZARD_STATE_REST:
            if (g_levelData->player != NULL) {
                body->restTimer -= scene->frameDt;
                if (body->restTimer > 0.0f) {
                    break;
                }
            }
            body->state = BLIZZARD_STATE_WAIT;
            break;
        }
    }
    FaceCamera(scene, body->face.copy);
    dt = scene->frameDt;
    layer = body->funnelB.copy;
    SinCosPoly(&sinA, &cosA, 17.0f * dt);
    {
        f32 z = layer->rot[0].z;
        f32 x = layer->rot[0].x;

        layer->rot[0].x = x * cosA + z * sinA;
        layer->rot[0].z = z * cosA - x * sinA;
        z = layer->rot[2].z;
        x = SpinBasisAxisX(layer, cosA, z, sinA);
        layer->rot[2].z = z * cosA - x * sinA;
    }
    funnelACopy = body->funnelA.copy;
    layer = funnelACopy;
    SinCosPoly(&sinA, &cosA, 11.0f * dt);
    {
        f32 x = layer->rot[0].x;
        f32 z = layer->rot[0].z;

        layer->rot[0].x = x * cosA + z * sinA;
        layer->rot[0].z = z * cosA - x * sinA;
        z = layer->rot[2].z;
        x = layer->rot[2].x;
        layer->rot[2].x = x * cosA + z * sinA;
        layer->rot[2].z = z * cosA - x * sinA;
    }
    body->hit = 0;
    if (body->holdingPlayer != 0) {
        ((ModelExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x80058440
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Touch handler of the Blizzard Monster (DispatchActorHit, code 0x1C): marks
 * it hit (body.hit = 1) and returns 1.
 */
s32 HitBlizzardMonster(Actor *target, Actor *mover, Vec *moverPos) {
    BlizzardMonsterExtraData *extra = target->extraData;
    extra->body.hit = 1;
    return extra->body.hit;
}

/**
 * @note Address: 0x800583DC
 * @note Size: 0x64
 * @note Match: 100%
 *
 * A particle task's per-particle hook (installed by SetParticleRotateHook):
 * turns the particle about the task's position in the XZ plane by a fixed
 * step (cos 0.956305, sin 0.292372, about 17 degrees), and turns its
 * velocity by the same step. Always returns 1.
 */
s32 RotateParticleAboutEmitter(ParticleEmitter *task, TaskParticle *particle, f32 dt) {
    f32 c = 0.956305f;
    f32 s = 0.292372f;
    f32 dx = particle->pos.x - task->pos.x;
    f32 dz = particle->pos.z - task->pos.z;
    f32 vx;
    f32 vz;

    particle->pos.x = dx * c + task->pos.x + dz * s;
    particle->pos.z = dz * c + task->pos.z - dx * s;
    vx = particle->velocity.x;
    vz = particle->velocity.z;
    particle->velocity.x = vx * c + vz * s;
    particle->velocity.z = vz * c - vx * s;
    return 1;
}

/**
 * @note Address: 0x800583C0
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Points the hook of `node`'s particle task `index` at
 * RotateParticleAboutEmitter.
 */
void SetParticleRotateHook(Actor *node, s32 index) {
    ParticleEmitter *task = node->particleTasks[index];

    task->header.hook = RotateParticleAboutEmitter;
}

/**
 * @note Address: 0x80058320
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Adds a launch row to the Blizzard Monster (event op OpAddBlizzardMonsterLaunch):
 * the unit direction from the monster to (x, z) turned a quarter (as
 * {-dz, dx}), the speed, and the angle in radians. TickBlizzardMonsterIdle later
 * picks one of these rows at random for the swirl state's launch.
 */
void AddBlizzardMonsterLaunch(Actor *monster, f32 x, f32 z, f32 speed, f32 angleDeg) {
    BlizzardMonsterBody *body = &((BlizzardMonsterExtraData *) monster->extraData)->body;
    f32 inv;
    s32 row = body->launchCount;

    x -= monster->pos.x;
    z -= monster->pos.z;
    inv = FastInvSqrt(x * x + z * z);
    x *= inv;
    z *= inv;
    body->launch[row].a = -z;
    body->launch[row].b = x;
    body->launch[row].c = speed;
    body->launch[row].d = DEG_TO_RAD(1.0f) * -angleDeg;
    body->launchCount++;
}

/**
 * @note Address: 0x80058300
 * @note Size: 0x20
 * @note Match: 100%
 *
 * The Blizzard Monster's version of SetFrogTeleporterLaunchSpread: stores
 * the aim and angle spreads (given in degrees) and the speed spread.
 * Called from OpSetBlizzardMonsterLaunchSpread.
 */
void SetBlizzardMonsterLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    BlizzardMonsterExtraData *sub = ctx->extraData;

    sub->body.aimSpread = DEG_TO_RAD(1.0f) * pitchDeg;
    sub->body.speedSpread = value;
    sub->body.angleSpread = DEG_TO_RAD(1.0f) * yawDeg;
}
