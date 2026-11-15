#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include <string.h>

#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/Actor.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/BubbleGhost.h"
#include "game/BonusBubble.h"
#include "game/ActorShape.h"
#include "game/BubbleGhostExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/AnimationNodeState.h"
#include "game/KeroVM.h"
#include "game/ActorAlloc.h"
#include "game/AnimationNodeOps.h"
#include "game/EasingAndBasis.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ShapeSkinning.h"
#include "game/Scene.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/CameraMatrices.h"
#include "game/ProjectileSweep.h"
#include "game/Mtx44.h"
#include "game/ActorPool.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/MotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/GrabberFlags.h"
#include "game/StepTracker.h"
#include "game/TimedEventLogSet.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"
#include "game/PortHooks.h"

/* Whether the level's player can grab `actor`: allowed by the level flags, a
 * kind-6 carriable and within range on the ground plane. */
static inline BOOL IsPlayerInGadgetRange(Actor *player, Actor *actor) {
    ModelExtraData *playerExtra;
    f32 dx;
    f32 dz;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return FALSE;
        }
        playerExtra = (ModelExtraData *) player->extraData;
        if (playerExtra->flags & MODEL_REWOUND) {
            return FALSE;
        }
        if (playerExtra->pose == MOVEMENT_POSE_RESTING) {
            dx = player->pos.x;
            dz = player->pos.z;
            dx -= actor->pos.x;
            dz -= actor->pos.z;
            dx *= dx;
            dx += dz * dz;
            if (dx <= 4.0f) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* Plays back the entries of one of the timed event logs onto the actor that
 * records them (the gadget's child). */
static inline void ReplayTimedEventLog(BubbleGhostExtraData *extra, Actor **ids, f32 *values, u8 *count) {
    s32 i;

    ResetAnimationPlayback(extra->child);
    for (i = 0; i < *count; i++) {
        AppendAnimationFrame(extra->child, ids[i]->shapeIndex, values[i], 0);
    }
}

TimedEventLogSet g_timedEventLogSet;
StepTracker g_timedEventLog;

/**
 * @note Address: 0x80060EFC
 * @note Size: 0x3C
 *
 * Clears g_timedEventLogSet (all but padD8), then resets g_timedEventLog.
 */
void ResetTimedEventLogSet(void) {
    memset(&g_timedEventLogSet, 0, offsetof(TimedEventLogSet, padD8));
    ClearStepTracker(&g_timedEventLog);
}

/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 *
 * Thin forwarder: passes `threshold`/`id` plus the fixed `g_timedEventLog` base
 * pointer and `time` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventLogEntry(f32 time, s32 threshold, s32 id) {
    AppendTimedEventToLog(&g_timedEventLog, threshold, id, time);
}

/* Four separate functions, one per log of g_timedEventLogSet: each appends
 * (id, value) at its log's counter, adds value to the log's running sum and
 * bumps the counter. Each is called only by its OpAppendTimedEventLogN
 * script native. */

/**
 * @note Address: 0x80060E90
 * @note Size: 0x38
 */
void AppendTimedEventLog0(Actor *actor, f32 time) {
    s32 n = g_timedEventLogSet.counts[0];

    g_timedEventLogSet.ids0[n] = actor;
    g_timedEventLogSet.values0[n] = time;
    g_timedEventLogSet.sums[0] += time;
    g_timedEventLogSet.counts[0]++;
}

/* Appends (`actor`, `time`) to log `log`, adding to the count and running
 * sum of slot `slot`. */
static inline void LogTimedEvent(s32 slot, s32 log, Actor *actor, f32 time) {
    s32 n = g_timedEventLogSet.counts[slot];

    g_timedEventLogSet.logs[log].ids[n] = actor;
    g_timedEventLogSet.logs[log].values[n] = time;
    g_timedEventLogSet.sums[slot] += time;
    g_timedEventLogSet.counts[slot]++;
}

/**
 * @note Address: 0x80060E58
 * @note Size: 0x38
 */
void AppendTimedEventLog1(Actor *actor, f32 time) {
    LogTimedEvent(1, 0, actor, time);
}

/**
 * @note Address: 0x80060E20
 * @note Size: 0x38
 */
void AppendTimedEventLog2(Actor *actor, f32 time) {
    LogTimedEvent(2, 1, actor, time);
}

/**
 * @note Address: 0x80060DE8
 * @note Size: 0x38
 */
void AppendTimedEventLog3(Actor *actor, f32 time) {
    LogTimedEvent(3, 2, actor, time);
}

s16 kBubbleGhostPointTable[2][4] = {
    { 150, 100, 70, 50 },
    { 200, 150, 100, 70 },
};

/* Starts the ghost's hop to its bubble (BUBBLE_GHOST_STATE_HOP_FADE_OUT): the bubble is hidden,
 * the ghost's own effect fades out and the bubble's fades in. */
static inline void StartBubbleGhostHop(BubbleGhostExtraData *extra) {
    extra->state = BUBBLE_GHOST_STATE_HOP_FADE_OUT;
    extra->bubble->flags |= ACTOR_FLAG_SOLID;
    StartFadeAnimation(extra->effectA, 2, OnBubbleGhostEffectFaded);
    StartFadeAnimation(extra->effectB, 1, NULL);
    extra->flags &= ~BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
    extra->bubble->flags |= ACTOR_FLAG_HIDDEN;
}

/* Whether any unfinished player's frog is within 2 of the ghost on the ground plane. */
static inline BOOL IsAnyFrogNearGhost(Actor *actor) {
    BOOL near = FALSE;
    s32 i;

    for (i = 0; i < g_levelData->playerCount; i++) {
        if (g_levelData->playerStates[i].finished == 0) {
            Actor *frog = g_levelData->playerStates[i].frog;

            if (SquareDistXZ(&frog->pos, &actor->pos) < 4.0f) {
                near = TRUE;
                break;
            }
        }
    }
    return near;
}

/**
 * @note Address: 0x80060BEC
 * @note Size: 0x1FC
 *
 * Sets up `actor` with extra data ACTOR_CODE_BUBBLE_GHOST with the bonus bubble `bubble` that replaces it:
 * a child actor, the actor's position as its home, the bubble and the
 * point tier (row 0 of kBubbleGhostPointTable, given to the bubble), two effect
 * actors (one for the ghost, one for the bubble, configured with the timed log's
 * vec.z) and a random 0-4. Both actors get flag 0x40; the bubble's extra
 * data is pointed at the second effect's data and back at `actor`. It
 * reads the extra data's +0x18 pointer (`anim.shapeChild`) before anything here sets
 * it, and stores the extra data pointer into that actor's data at +0xD0.
 * Returns `actor`.
 */
Actor *InitBubbleGhost(Actor *actor, Actor *bubble) {
    BubbleGhostExtraData *extra;
    AnimationNodeState *linkedExtra;
    BonusBubbleExtraData *bubbleExtra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_BUBBLE_GHOST);
    extra = actor->extraData;
    extra->child = AllocShapeFramesAnimation(actor);
    linkedExtra = extra->anim.shapeChild->extraData;
    extra->home = actor->pos;
    extra->bubble = bubble;
    extra->timer = 0.0f;
    extra->flags = 0;
    extra->state = BUBBLE_GHOST_STATE_COOLDOWN;
    extra->pointColumn = 0;
    extra->tier = 0;
    SetBonusBubblePoints(extra->bubble, kBubbleGhostPointTable[extra->tier][0]);
    linkedExtra->u.frames.backLink = extra;
    actor->drawKindByte = DRAW_KIND_BUBBLE_GHOST;
    bubble->flags |= ACTOR_FLAG_HIDDEN;
    extra->launchYaw = 0;
    extra->yawSpread = 0x168;
    extra->minSpeed = 3.0f;
    extra->maxSpeed = 3.5f;
    extra->effectA = AllocAnimationNode(actor, ANIMATION_KIND_FADE, ANIMATION_EASING_EASE_OUT);
    StopFadeAndDisable(extra->effectA);
    extra->effectB = AllocAnimationNode(extra->bubble, ANIMATION_KIND_FADE, ANIMATION_EASING_EASE_OUT);
    StopFadeAndDisable(extra->effectB);
    SetFadeAnimationTarget(extra->effectA, actor, 2, g_timedEventLogSet.vec.z);
    SetFadeAnimationTarget(extra->effectB, extra->bubble, 2, g_timedEventLogSet.vec.z);
    bubbleExtra = bubble->extraData;
    bubbleExtra->mode = BONUS_BUBBLE_MODE_FADED;
    bubbleExtra->ghostFade = &((AnimationNodeState *) extra->effectB->extraData)->u.fade.remaining;
    bubbleExtra->ghost = actor;
    extra->cooldown = (MTRandomSmall() % 5);
    extra->bubble->flags |= ACTOR_FLAG_HIDDEN;
    actor->flags |= ACTOR_FLAG_HIDDEN;
    extra->flags |= BUBBLE_GHOST_FLAG_BUILT;
    return actor;
}

/**
 * @note Address: 0x80060BAC
 * @note Size: 0x40
 *
 * Stores `index` into the actor extraData's +0x28 byte and forwards row
 * `index`'s first value from kBubbleGhostPointTable (150 or 200) to
 * SetBonusBubblePoints for the actor at extraData+0x40.
 */
void SetBubbleGhostPointTier(void *actor, s32 index) {
    BubbleGhostExtraData *extraData = ((Actor *) actor)->extraData;

    extraData->tier = index;
    SetBonusBubblePoints(extraData->bubble, kBubbleGhostPointTable[extraData->tier][0]);
}

/**
 * @note Address: 0x80060B94
 * @note Size: 0x18
 *
 * Stores a vector into g_timedEventLogSet.vec. Only known caller
 * (OpSetBubbleGhostTimes) reads its 3 floats from 0xC bytes before another
 * pointer, consistent with caching the tail Vec3 of some other struct.
 */
void SetBubbleGhostTimes(f32 x, f32 y, f32 z) {
    g_timedEventLogSet.vec.x = x;
    g_timedEventLogSet.vec.y = y;
    g_timedEventLogSet.vec.z = z;
}

/**
 * @note Address: 0x80060B64
 * @note Size: 0x30
 *
 * Sets the bubble ghost's launch yaw and spread and its speed range
 * [`x`, `y`]; when `y` is not above `x` (within 1e-07f), the maximum
 * becomes `x + 0.5f` instead. Sole caller: OpSetBubbleGhostLaunch.
 */
void SetBubbleGhostLaunch(void *actor, s32 launchYaw, s32 yawSpread, f32 x, f32 y) {
    BubbleGhostExtraData *sub = ((Actor *) actor)->extraData;

    sub->launchYaw = launchYaw;
    sub->yawSpread = yawSpread;
    sub->minSpeed = x;
    if (y - x < 1e-07f) {
        y = 0.5f + x;
    }
    sub->maxSpeed = y;
}

/**
 * @note Address: 0x80060908
 * @note Size: 0x25C
 *
 * Tick of a ghost and its bonus bubble (see InitBubbleGhost). Its timer
 * counts up, and by its state it moves on when the timer reaches the timed
 * log's vec.z (BUBBLE_GHOST_STATE_HOP_FADE_OUT and BUBBLE_GHOST_STATE_HOP_FADE_IN)
 * or vec.x (BUBBLE_GHOST_STATE_HOP_HIDDEN): HOP_FADE_OUT goes to HOP_HIDDEN;
 * HOP_HIDDEN fades the first effect out, hides the actor, starts the second
 * effect fading in with OnBubbleGhostBubbleEffectFaded as its callback, shows
 * the bubble and plays a sound, going to HOP_FADE_IN; HOP_FADE_IN goes to
 * IDLE and returns 1. Otherwise, when the level's player is close on the ground plane (and
 * the level allows it, flags 0x820 clear, with a kind-6 carriable), both
 * effects are configured and faded in, BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY is entered and 1 returned.
 * Returns 0 otherwise.
 */
s32 TickBubbleGhostPairState(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    Actor *player;
    BOOL near;

    extra->timer += scene->frameDt;
    switch (extra->state) {
    case BUBBLE_GHOST_STATE_HOP_FADE_OUT:
        if (extra->timer >= g_timedEventLogSet.vec.z) {
            extra->timer = 0.0f;
            extra->state = BUBBLE_GHOST_STATE_HOP_HIDDEN;
        }
        break;
    case BUBBLE_GHOST_STATE_HOP_HIDDEN:
        if (extra->timer >= g_timedEventLogSet.vec.x) {
            extra->timer = 0.0f;
            extra->state = BUBBLE_GHOST_STATE_HOP_FADE_IN;
            StartFadeAnimation(extra->effectA, 1, NULL);
            actor->flags &= ~ACTOR_FLAG_HIDDEN;
            StartFadeAnimation(extra->effectB, 2, OnBubbleGhostBubbleEffectFaded);
            extra->flags &= ~BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
            extra->bubble->flags |= ACTOR_FLAG_HIDDEN;
            extra->state = BUBBLE_GHOST_STATE_HOP_FADE_IN;
            PlaySfxAtPositionB(SFX_BUBBLE_GHOST, &actor->pos, 15.0f);
        }
        break;
    case BUBBLE_GHOST_STATE_HOP_FADE_IN:
        if (extra->timer >= g_timedEventLogSet.vec.z) {
            extra->timer = 0.0f;
            extra->state = BUBBLE_GHOST_STATE_IDLE;
            return 1;
        }
        break;
    }
    player = g_levelData->player;
    near = IsPlayerInGadgetRange(player, actor);
    if (near) {
        SetFadeAnimationTarget(extra->effectA, actor, 2, 0.5f);
        StartFadeAnimation(extra->effectA, 2, NULL);
        SetFadeAnimationTarget(extra->effectB, extra->bubble, 2, 0.5f);
        StartFadeAnimation(extra->effectB, 2, OnBubbleGhostBubbleEffectFaded);
        extra->flags &= ~BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
        extra->state = BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80060490
 * @note Size: 0x478
 *
 * BUBBLE_GHOST_STATE_SPIN of an ACTOR_CODE_BUBBLE_GHOST gadget: the carried player is turned round the gadget
 * about `spinAxis` (a growing angle, `liftY` above it) while the timer runs.
 * When the timer reaches the timed log's third time the player is let go from
 * the gadget's bubble: with the tracker running (flag 2) the log is only
 * replayed once more and the timer restarts; otherwise the player is thrown
 * along the unit Z axis turned about the vertical by the launch yaw and a
 * random amount, at the larger of the minimum speed and the speed that
 * reaches the gadget's range, plus a random part of the spread. The events and
 * logs of the throw are run, the sound emitter released and BUBBLE_GHOST_STATE_SPIN_END entered
 * (returning 1). Returns 0 while it is still spinning.
 */
s32 UpdateBubbleGhostSpin(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    AlignedMtx44 yawMtx;
    AlignedMtx44 finalMtx;
    AlignedMtx44 axisMtx;
    AlignedMtx44 negMtx;
    AlignedMtx44 posMtx;
    Vec launchDir;
    Vec newPos;

    extra->timer += scene->frameDt;
    if (extra->timer >= g_timedEventLogSet.sums[2]) {
        if (extra->flags & GRABBER_FLAG_TRACKER_RUNNING) {
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values,
                                &g_timedEventLogSet.counts[2]);
            SetAnimationFramesRepeats(extra->child, 1);
            extra->timer = 0.0f;
        } else {
            MotionSweep *part = ((ModelExtraData *) extra->carried->extraData)->sweep;
            f32 minSpeed;
            f32 reach;
            f32 spread;
            f32 speed;
            f32 random;
            s32 jitter;
            s32 id;

            launchDir = g_unitAxes[2];
            minSpeed = extra->minSpeed;
            reach = CalcProjectileSpeed(2.4f, -DEG_TO_RAD(50.0f), part->gravityScale);
            spread = extra->maxSpeed - extra->minSpeed;
            random = MTRandomFloat();
            if (minSpeed < reach) {
                minSpeed = reach;
            }
            speed = minSpeed + Fmodf(random, spread);
            jitter = MTRandomSmall() % extra->yawSpread;
            if (MTRandomSmall() & 1) {
                jitter *= -1;
            }
            if (actor->eventIndex != 0) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_TO_OFFSET(actor), BUBBLE_GHOST_EVENT_LAUNCH);
            }
            RotYToMtx44(yawMtx.m, DEG_TO_RAD(jitter + extra->launchYaw));
            RotatePoint(&launchDir, &launchDir, yawMtx.m);
            part->anchor = launchDir;
            LaunchFrog(extra->carried, 0, speed, -DEG_TO_RAD(50.0f));
            extra->carried = NULL;
            StartActorEvent(actor, BUBBLE_GHOST_EVENT_LAUNCHED);
            id = GetTimedEventLogId(&g_timedEventLog, GetTrackerStep(&g_timedEventLog));
            if (id != 0) {
                KeroVM *records = g_scene->vm;

                StartKeroFiberAt(records, id, KERO_TO_OFFSET(actor), GetTrackerStep(&g_timedEventLog));
            }
            ResetStepTracker(&g_timedEventLog);
            extra->timer = 0.0f;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[2].ids, g_timedEventLogSet.logs[2].values,
                                &g_timedEventLogSet.counts[3]);
            SetAnimationFramesRepeats(extra->child, 1);
            extra->state = BUBBLE_GHOST_STATE_SPIN_END;
            if (extra->sfx != NULL) {
                ReleaseActor(g_scene->actorPool, extra->sfx);
                extra->sfx = NULL;
            }
            PlaySfxAtPositionB(SFX_BUBBLE_GHOST_SPIN_END, &actor->pos, 15.0f);
            return 1;
        }
    }
    Mtx44Identity(negMtx.m);
    Mtx44Identity(posMtx.m);
    extra->liftY = 0.5f;
    extra->spin = 10.0f * (DEG_TO_RAD(90.0f) * scene->frameDt) + extra->spin;
    negMtx.m[3][0] = -actor->pos.x;
    negMtx.m[3][1] = -actor->pos.y + extra->liftY;
    negMtx.m[3][2] = -actor->pos.z;
    AxisAngleToMtx44(axisMtx.m, &extra->spinAxis, extra->spin);
    posMtx.m[3][0] = actor->pos.x;
    posMtx.m[3][1] = 1.0f + actor->pos.y;
    posMtx.m[3][2] = actor->pos.z;
    ConcatMtx44(finalMtx.m, negMtx.m, axisMtx.m);
    ConcatMtx44(finalMtx.m, finalMtx.m, posMtx.m);
    TransformPoint(&newPos, &actor->pos, finalMtx.m);
    extra->carried->pos = newPos;
    if (extra->flags & GRABBER_FLAG_TRACKER_RUNNING) {
        s32 result = StepTimedTracker(&g_timedEventLog, scene->frameDt);

        if (result != STEP_TRACKER_RUNNING && result >= STEP_TRACKER_RUNNING && result < STEP_TRACKER_IDLE) {
            extra->flags &= ~GRABBER_FLAG_TRACKER_RUNNING;
            StopTrackerStickWiggle(&g_timedEventLog);
        }
    }
    return 0;
}

/**
 * @note Address: 0x800603FC
 * @note Size: 0x94
 *
 * Given `actor`'s extra data (`tr`): calls
 * SetFadeAnimationTarget(tr->effectA, actor, 2, 1.0f), then
 * StartFadeAnimation on the same effect, then plays SFX_BUBBLE_GHOST_SPIN_END at `actor`.
 * Increments `pointColumn` and sets `state` to BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY while it is still < 4,
 * else BUBBLE_GHOST_STATE_DONE. Called by OpTriggerBubbleGhostEffect.
 */
void TriggerBubbleGhostEffect(Actor *actor) {
    BubbleGhostExtraData *tr = actor->extraData;

    SetFadeAnimationTarget(tr->effectA, actor, 2, 1.0f);
    StartFadeAnimation(tr->effectA, 2, NULL);
    PlaySfxAtPositionB(SFX_BUBBLE_GHOST_SPIN_END, &actor->pos, 15.0f);

    tr->pointColumn += 1;

    if (tr->pointColumn < 4) {
        tr->state = BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY;
    } else {
        tr->state = BUBBLE_GHOST_STATE_DONE;
    }
}

s32 OnBubbleGhostEffectFaded(AnimationFade *fade) {
    Actor *other = ((BubbleGhostExtraData *) fade->target->extraData)->bubble;

    other->flags &= ~ACTOR_FLAG_HIDDEN;
    return 0;
}

s32 OnBubbleGhostBubbleEffectFaded(AnimationFade *fade) {
    Actor *other;

    fade->target->flags &= ~ACTOR_FLAG_SOLID;
    other = ((BonusBubbleExtraData *) fade->target->extraData)->ghost;
    ((BubbleGhostExtraData *) other->extraData)->flags |= BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
    return 0;
}

/* TickBubbleGhost's BUBBLE_GHOST_STATE_IDLE: waits for the level's player to come in range and takes hold of it. */
static inline s32 TickBubbleGhostIdle(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    Actor *player;

    extra->timer += scene->frameDt;
    player = g_levelData->player;
    if (player != NULL && IsPlayerInGadgetRange(player, actor)) {
        extra->carried = player;
        extra->timer = 0.0f;
        ReplayTimedEventLog(extra, g_timedEventLogSet.logs[0].ids, g_timedEventLogSet.logs[0].values, &g_timedEventLogSet.counts[1]);
        SetAnimationFramesRepeats(extra->child, 1);
        extra->state = BUBBLE_GHOST_STATE_LIFT;
        StartActorEvent(actor, BUBBLE_GHOST_EVENT_CATCH);
        SwitchAnimChannel(player, FROG_ANIM_AWAY);
        SetMovementPose(player, MOVEMENT_POSE_CARRIED);
        extra->grabPos = player->pos;
        extra->flags |= BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
        return 1;
    }
    if (extra->timer >= g_timedEventLogSet.vec.y) {
        extra->timer = 0.0f;
        StartBubbleGhostHop(extra);
        return 1;
    }
    return 0;
}

/* TickBubbleGhost's BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY: waits for every frog and the level's player to leave. */
static inline s32 TickBubbleGhostWaitPlayerAway(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    BOOL near = IsAnyFrogNearGhost(actor);

    if (!near && g_levelData->player == NULL) {
        SetBonusBubblePoints(extra->bubble, kBubbleGhostPointTable[extra->tier][extra->pointColumn]);
        extra->state = BUBBLE_GHOST_STATE_COOLDOWN;
        extra->timer = 0.0f;
        ResetBonusBubble(extra->bubble);
        return 1;
    }
    return 0;
}

/* TickBubbleGhost's BUBBLE_GHOST_STATE_LIFT: eases the player up above the gadget, then starts the spin. */
static inline s32 TickBubbleGhostLift(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= g_timedEventLogSet.sums[1]) {
        extra->timer = 0.0f;
        ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values, &g_timedEventLogSet.counts[2]);
        SetAnimationFramesRepeats(extra->child, 1);
        extra->state = BUBBLE_GHOST_STATE_SPIN;
        extra->spinAxis = g_unitAxes[0];
        StartStepTracker(&g_timedEventLog, 0);
        extra->flags |= GRABBER_FLAG_TRACKER_RUNNING;
        extra->sfx = SpawnSfxEmitterActor(SFX_BUBBLE_GHOST_SPIN, actor, 40.0f);
        return 1;
    } else {
        Vec target;
        f32 t;

        t = EvaluateEasingCurve(2, extra->timer, g_timedEventLogSet.sums[1]);
        target.x = actor->pos.x;
        target.y = 1.0f + actor->pos.y;
        target.z = actor->pos.z;
        LerpVec3(&extra->carried->pos, &extra->grabPos, &target, t);
    }
    return 0;
}

/* TickBubbleGhost's BUBBLE_GHOST_STATE_SPIN_END: waits one of the logs' times. */
static inline s32 TickBubbleGhostSpinEnd(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= g_timedEventLogSet.sums[3]) {
        extra->state = BUBBLE_GHOST_STATE_COOLDOWN;
        return 1;
    }
    return 0;
}

/* TickBubbleGhost's BUBBLE_GHOST_STATE_COOLDOWN: waits out the cooldown and puts the gadgets back to rest. */
static inline s32 TickBubbleGhostCooldown(Scene *scene, Actor *actor, BubbleGhostExtraData *extra) {
    if (extra->cooldown > 0.0f) {
        extra->cooldown = extra->cooldown - scene->frameDt;
        return 0;
    }
    ReplayTimedEventLog(extra, g_timedEventLogSet.ids0, g_timedEventLogSet.values0, &g_timedEventLogSet.counts[0]);
    SetAnimationFramesRepeats(extra->child, -1);
    extra->timer = 0.0f;
    extra->state = BUBBLE_GHOST_STATE_IDLE;
    SetFadeAnimationTarget(extra->effectA, actor, 2, g_timedEventLogSet.vec.z);
    SetFadeAnimationTarget(extra->effectB, extra->bubble, 2, g_timedEventLogSet.vec.z);
    extra->bubble->flags &= ~ACTOR_FLAG_SOLID;
    extra->flags &= ~BUBBLE_GHOST_FLAG_EFFECTS_SHOWING;
    actor->flags &= ~ACTOR_FLAG_HIDDEN;
    extra->bubble->flags |= ACTOR_FLAG_HIDDEN;
    if ((extra->flags & BUBBLE_GHOST_FLAG_BUILT) && (MTRandomSmall() & 2)) {
        StartBubbleGhostHop(extra);
        extra->flags &= ~BUBBLE_GHOST_FLAG_BUILT;
    }
    return 1;
}

/**
 * @note Address: 0x8005FCD8
 * @note Size: 0x6D0
 *
 * Tick of a Bubble Ghost (ACTOR_CODE_BUBBLE_GHOST, Bottle Cap #32), with its bonus bubble (InitBubbleGhost): it turns to
 * face the camera on the ground plane, then runs its state (extra data +0x26).
 * 0: it waits (the level's player in range of it, TickBubbleGhostPairState's
 * test, takes hold of it); 1-3 are TickBubbleGhostPairState's. 4: the player is
 * eased up to a point above the gadget over the timed log's second time. 5:
 * UpdateBubbleGhostSpin turns the player round it and sends it out of the
 * bubble. 6 waits one of the logs' times, 7 waits out the cooldown and
 * puts the gadgets back to rest, and 8 waits for the player to leave.
 *
 * BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY's loop indexes `g_levelData->playerStates[i]`, which walks
 * g_levelData itself (fields at +0x16/+0x24).
 */
void TickBubbleGhost(Scene *scene, Actor *actor) {
    BubbleGhostExtraData *extra = actor->extraData;
    Vec delta;

    extra->flags &= ~BUBBLE_GHOST_FLAG_BUBBLE_DRAWN;
    KERO_FRAME_FLAG(&extra->flags, BUBBLE_GHOST_FLAG_BUBBLE_DRAWN);
    SubVecXZ(&delta, &actor->pos, &g_scene->activeView->camera.eye);
    if (NormalizeVec3(&delta) > 1e-07f) {
        actor->rot[2] = delta;
        actor->rot[1] = g_unitAxes[1];
        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    switch (extra->state) {
    case BUBBLE_GHOST_STATE_IDLE:
        TickBubbleGhostIdle(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_HOP_HIDDEN:
    case BUBBLE_GHOST_STATE_HOP_FADE_OUT:
    case BUBBLE_GHOST_STATE_HOP_FADE_IN:
        TickBubbleGhostPairState(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_WAIT_PLAYER_AWAY:
        TickBubbleGhostWaitPlayerAway(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_LIFT:
        TickBubbleGhostLift(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_SPIN:
        UpdateBubbleGhostSpin(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_SPIN_END:
        TickBubbleGhostSpinEnd(scene, actor, extra);
        break;
    case BUBBLE_GHOST_STATE_DONE:
        break;
    case BUBBLE_GHOST_STATE_COOLDOWN:
        TickBubbleGhostCooldown(scene, actor, extra);
        break;
    }
}

/**
 * @note Address: 0x8005FBEC
 * @note Size: 0xEC
 *
 * A NodeHandleDrawFn (entry 2 of g_nodeHandleDrawFns), the draw of a Bubble
 * Ghost's node: before the node's own primitive is drawn, a ghost that is
 * neither idle nor spinning the player, and whose bubble has not been drawn
 * yet and whose grab effects are not showing, first draws the shape of its
 * bonus bubble through DrawBillboardNodePrimitive with Z updates off, once,
 * and marks that. Channel 0's matrix is restored around it.
 */
void DrawBubbleGhost(Actor *node, void *item, void *vertices) {
    BubbleGhostExtraData *extra = node->extraData;
    AlignedMtx44 mtx;

    GetChannelMtx(0, mtx.m);
    if (extra->state != BUBBLE_GHOST_STATE_IDLE && extra->state != BUBBLE_GHOST_STATE_SPIN) {
        u16 flags = extra->flags;

        if (!(flags & BUBBLE_GHOST_FLAG_BUBBLE_DRAWN) && !(flags & BUBBLE_GHOST_FLAG_EFFECTS_SHOWING)) {
            Actor *model = extra->bubble;
            ShapePrimitive *primitive = &GetActorShape(model)->firstPrimitive;

            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
            BindTexture(primitive->textureId);
            DrawBillboardNodePrimitive(model, primitive);
            extra->flags |= BUBBLE_GHOST_FLAG_BUBBLE_DRAWN;
            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        }
    }
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    DrawShapePrimitiveWithVertices(node, item, vertices);
}
