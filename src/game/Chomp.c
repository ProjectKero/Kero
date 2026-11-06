#include <dolphin/types.h>
#include <string.h>
#include <dolphin/mtx.h>

#include "game/AnimationNodeState.h"
#include "game/ActorTreeOps.h"
#include "game/Actor.h"
#include "game/ChompExtraData.h"
#include "game/KeroVM.h"
#include "game/PlainMtx44.h"
#include "game/ActorAlloc.h"
#include "game/CameraMatrices.h"
#include "game/CarryExtraData.h"
#include "game/ProjectileSweep.h"
#include "game/FrogMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/ActorPool.h"
#include "game/Mtx44.h"
#include "game/Scene.h"
#include "game/Chomp.h"
#include "game/UnitAxes.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/MotionSweep.h"
#include "game/ModelExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/GrabberFlags.h"
#include "game/StepTracker.h"
#include "game/TimedEventPhaseLogs.h"

TimedEventPhaseLogs g_timedEventPhaseLogs;
StepTracker g_timedEventPhaseLog;

/**
 * @note Address: 0x8005ADF4
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Thin forwarder: passes `threshold`/`id` plus the fixed `g_timedEventPhaseLog` base
 * pointer and `time` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventPhaseLogEntry(f32 time, s32 threshold, s32 id) {
    AppendTimedEventToLog(&g_timedEventPhaseLog, threshold, id, time);
}

/**
 * @note Address: 0x8005ADB8
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Clears g_timedEventPhaseLogs, then resets g_timedEventPhaseLog.
 */
void ResetTimedEventPhaseLogs(void) {
    memset(&g_timedEventPhaseLogs, 0, sizeof(g_timedEventPhaseLogs));
    ClearStepTracker(&g_timedEventPhaseLog);
}

/* One function per log of g_timedEventPhaseLogs: each appends (id, time) at
 * the log's counter and, for logs 0-2, adds time to the log's duration.
 * Each is called only by its OpAppendTimedEventPhaseN script native. */

/**
 * @note Address: 0x8005AD8C
 * @note Size: 0x2C
 * @note Match: 100%
 */
void AppendTimedEventPhase3(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.count3;

    g_timedEventPhaseLogs.ids3[n] = actor;
    g_timedEventPhaseLogs.times3[n] = time;
    g_timedEventPhaseLogs.count3++;
}

/**
 * @note Address: 0x8005AD54
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase0(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[0];

    g_timedEventPhaseLogs.ids0[n] = actor;
    g_timedEventPhaseLogs.times0[n] = time;
    g_timedEventPhaseLogs.durations[0] += time;
    g_timedEventPhaseLogs.counts[0]++;
}

/**
 * @note Address: 0x8005AD1C
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase1(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[1];

    g_timedEventPhaseLogs.ids1[n] = actor;
    g_timedEventPhaseLogs.times1[n] = time;
    g_timedEventPhaseLogs.durations[1] += time;
    g_timedEventPhaseLogs.counts[1]++;
}

/**
 * @note Address: 0x8005ACE4
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase2(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[2];

    g_timedEventPhaseLogs.ids2[n] = actor;
    g_timedEventPhaseLogs.times2[n] = time;
    g_timedEventPhaseLogs.durations[2] += time;
    g_timedEventPhaseLogs.counts[2]++;
}

/* The launcher gadget's grab radius, scaled by its actor at init. */
f32 g_chompGrabRadius = 2.0f;

/* Starts the event the tracker's log holds for its current step. */
static inline void StartTrackerStepEvent(Actor *actor, s32 id) {
    KeroVM *records = g_scene->vm;

    StartKeroFiberAt(records, id, (s32) actor, GetTrackerStep(&g_timedEventPhaseLog));
}

/* A random yaw offset within the launcher's spread, either way. */
static inline s32 RollLaunchJitter(ChompExtraData *extra) {
    s32 jitter = MTRandomSmall() % extra->yawSpread;

    if (MTRandomSmall() & 1) {
        jitter *= -1;
    }
    return jitter;
}

/**
 * State 2 of TickChomp: waits the second duration, then either replays the
 * second log (tracker still running) or plays the third log, runs the
 * tracker's event, lets the sound go and moves to state 3. While the
 * tracker runs it is stepped, and stopped once it reports steps 2-3.
 * Returns TRUE when it moved to state 3.
 */
static inline BOOL UpdateChompTrackedPhase(Scene *scene, Actor *actor, ChompExtraData *extra) {
    s32 id;
    s32 i;

    extra->timer += scene->frameDt;
    if (extra->timer >= g_timedEventPhaseLogs.durations[1]) {
        if (extra->flags & GRABBER_FLAG_TRACKER_RUNNING) {
            extra->timer = 0.0f;
            ResetAnimationPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->shapeIndex, g_timedEventPhaseLogs.times1[i],
                                        0);
            }
            SetAnimationFramesRepeats(extra->child, 1);
        } else {
            ResetAnimationPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.counts[2]; i++) {
                AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids2[i]->shapeIndex, g_timedEventPhaseLogs.times2[i],
                                        0);
            }
            SetAnimationFramesRepeats(extra->child, 1);
            id = GetTimedEventLogId(&g_timedEventPhaseLog, GetTrackerStep(&g_timedEventPhaseLog));
            if (id != 0) {
                StartTrackerStepEvent(actor, id);
            }
            if (extra->sfx != NULL) {
                ReleaseActor(g_scene->actorPool, extra->sfx);
                extra->sfx = NULL;
            }
            extra->timer = 0.0f;
            extra->state = CHOMP_STATE_SPIT;
            return TRUE;
        }
    }
    if (extra->flags & GRABBER_FLAG_TRACKER_RUNNING) {
        s32 result = StepTimedTracker(&g_timedEventPhaseLog, scene->frameDt);

        if (result != STEP_TRACKER_RUNNING && result >= STEP_TRACKER_RUNNING && result < STEP_TRACKER_IDLE) {
            extra->flags &= ~GRABBER_FLAG_TRACKER_RUNNING;
            StopTrackerStickWiggle(&g_timedEventPhaseLog);
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8005AC24
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Sets `ctx` up as a code 0x1E launcher (ChompExtraData): the actor
 * that records its phase logs, the actor itself and its position as home,
 * state 5 (TickChomp puts it at rest), a yaw spread of 0x1E degrees and
 * a launch speed ceiling of 5.5. When ctx has flag 0x10000000 the grab radius
 * g_chompGrabRadius is scaled by its X scale. Returns ctx.
 */
Actor *InitChomp(Actor *ctx) {
    ChompExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_CHOMP);
    extra = ctx->extraData;
    extra->child = AllocShapeFramesAnimation(ctx);
    extra->owner = ctx;
    extra->home = extra->owner->pos;
    extra->flags = 0;
    extra->state = CHOMP_STATE_RESET;
    extra->timer = 0.0f;
    extra->launchYaw = 0;
    extra->yawSpread = 0x1E;
    extra->maxSpeed = 5.5f;
    if (ctx->flags & ACTOR_FLAG_SCALED) {
        g_chompGrabRadius *= ctx->scale.x;
    }
    ctx->flags |= ACTOR_FLAG_NO_FADE;
    return ctx;
}

/**
 * @note Address: 0x8005AC10
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sets the Chomp's launch yaw, yaw spread and maximum launch speed.
 * Reached only through the script native OpSetChompLaunch, which forwards
 * three stack values.
 */
void SetChompLaunch(void *actor, s32 launchYaw, s32 yawSpread, f32 maxSpeed) {
    ChompExtraData *extraData = ((Actor *) actor)->extraData;
    extraData->launchYaw = launchYaw;
    extraData->yawSpread = yawSpread;
    extraData->maxSpeed = maxSpeed;
}

/**
 * @note Address: 0x8005A46C
 * @note Size: 0x7A4
 * @note Match: 100%
 *
 * Tick of Chomp (actor code 0x1E, InitChomp; Bottle Cap #27), a launcher with a state machine
 * over the phase logs (TimedEventPhaseLogs). By ChompState: WAITING, after
 * a rest of 1.0f seconds, takes hold of the level's player when the player
 * is within g_chompGrabRadius of it on the ground plane and just above it
 * (the player is moved onto it, event 1 and the first log run) and goes to
 * GRAB. GRAB waits the first duration, then plays the second log, starts
 * the tracker and a sound (CHEW). CHEW waits the second duration, then
 * either replays the second log (tracker still running) or plays the third
 * log and lets the tracker's event and the sound go, moving to SPIT and
 * running the state machine again. SPIT waits the third duration, then runs
 * event 3, plays the fourth log and goes to REST; before that, at
 * 0.73333335f seconds with the player held, the player is shot out at a
 * random speed and yaw (its launch direction is set, LaunchFrog)
 * and event 2 runs. REST rests 1.0f seconds. RESET plays the fourth log,
 * puts the actor back at its home and goes to WAITING.
 */
void TickChomp(Scene *scene, Actor *actor) {
    ChompExtraData *extra = actor->extraData;

    for (;;) {
        switch (extra->state) {
        case CHOMP_STATE_WAITING: {
            Actor *player;

            if (extra->timer < 1.0f) {
                extra->timer += scene->frameDt;
                return;
            }
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
                if (SquareDistXZ(&actor->pos, &player->pos) <= g_chompGrabRadius * g_chompGrabRadius
                    && player->pos.y < 1.4f + (2.0f + extra->home.y)
                    && !(((CarriedExtraData *) player->extraData)->flags & CARRIED_FLAG_NO_PICKUP)) {
                    s32 i;

                    extra->carried = player;
                    SetMovementPose(player, MOVEMENT_POSE_CARRIED);
                    extra->playerY = player->pos.y;
                    player->pos = extra->owner->pos;
                    extra->flags |= GRABBER_FLAG_HOLDING;
                    extra->timer = 0.0f;
                    StartActorEvent(actor, CHOMP_EVENT_GRAB);
                    ResetAnimationPlayback(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[0]; i++) {
                        AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids0[i]->shapeIndex, g_timedEventPhaseLogs.times0[i],
                                                0);
                    }
                    SetAnimationFramesRepeats(extra->child, 1);
                    PlaySfxAtPositionB(SFX_CHOMP, &actor->pos, 100.0f);
                    extra->timer = 0.0f;
                    extra->state = CHOMP_STATE_GRAB;
                    return;
                }
            }
            break;
        }
        case CHOMP_STATE_GRAB: {
            s32 i;

            extra->timer += scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[0]) {
                extra->timer = 0.0f;
                extra->state = CHOMP_STATE_CHEW;
                ResetAnimationPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                    AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->shapeIndex, g_timedEventPhaseLogs.times1[i],
                                            0);
                }
                SetAnimationFramesRepeats(extra->child, 1);
                StartStepTracker(&g_timedEventPhaseLog, 0);
                extra->flags |= GRABBER_FLAG_TRACKER_RUNNING;
                extra->sfx = SpawnSfxEmitterActor(SFX_CHOMP_LOOP, actor, 20.0f);
                return;
            }
            break;
        }
        case CHOMP_STATE_CHEW:
            if (!UpdateChompTrackedPhase(scene, actor, extra)) {
                return;
            }
            continue;
        case CHOMP_STATE_SPIT: {
            s32 i;

            extra->timer += scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[2]) {
                StartActorEvent(actor, CHOMP_EVENT_SPIT_OVER);
                ResetStepTracker(&g_timedEventPhaseLog);
                extra->timer = 0.0f;
                extra->startY = actor->pos.y;
                ResetAnimationPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                    AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->shapeIndex, g_timedEventPhaseLogs.times3[i],
                                            0);
                }
                SetAnimationFramesRepeats(extra->child, -1);
                extra->state = CHOMP_STATE_REST;
                return;
            }
            if ((extra->flags & GRABBER_FLAG_HOLDING) && extra->timer >= 0.73333335f) {
                Actor *player = extra->carried;
                MotionSweep *part = ((ModelExtraData *) player->extraData)->sweep;
                PlainMtx44 yawMtx;
                Vec launchDir;
                f32 reach;
                f32 spread;
                f32 random;
                f32 speed;
                s32 jitter;

                player->pos = actor->pos;
                extra->carried->pos.y += 3.86f;
                launchDir = g_unitAxes[2];
                reach = CalcProjectileSpeed(1.2f * g_chompGrabRadius, -45.0f, part->gravityScale);
                spread = extra->maxSpeed - reach;
                random = MTRandomFloat();
                speed = Fmodf(random, spread);
                speed = reach + speed;
                jitter = RollLaunchJitter(extra);
                RotYToMtx44(yawMtx.m, 3.1415927f * (jitter + extra->launchYaw) / 180.0f);
                RotatePoint(&launchDir, &launchDir, yawMtx.m);
                part->anchor = launchDir;
                LaunchFrog(extra->carried, 0, speed, -0.7853982f);
                extra->carried = NULL;
                extra->flags &= ~GRABBER_FLAG_HOLDING;
                PlaySfxAtPositionB(SFX_CHOMP_THROW, &actor->pos, 100.0f);
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, (s32) actor, CHOMP_EVENT_THROWN);
                    return;
                }
            }
            break;
        }
        case CHOMP_STATE_REST:
            extra->timer += scene->frameDt;
            if (extra->timer >= 1.0f) {
                extra->timer = 0.0f;
                extra->state = CHOMP_STATE_RESET;
                return;
            }
            break;
        case CHOMP_STATE_RESET: {
            s32 i;

            ResetAnimationPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                AppendAnimationFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->shapeIndex, g_timedEventPhaseLogs.times3[i],
                                        0);
            }
            SetAnimationFramesRepeats(extra->child, -1);
            extra->timer = 0.0f;
            extra->flags = 0;
            actor->pos = extra->home;
            extra->state = CHOMP_STATE_WAITING;
            break;
        }
        }
        return;
    }
}

/**
 * @note Address: 0x8005A3CC
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Allocates an animation node (`AllocActor(ACTOR_TYPE_ANIMATION, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `callback` into that
 * data's own +0x24 field. Also mutates `actor` itself: replaces the low 6
 * bits of `actor`'s own +0x1B byte with 7, sets bit 0x80000000 of `actor`'s own
 * +0x10 flags word, and stores extraData+0x10 (the callback block of the new
 * animation node) into `actor`'s own +0x74 field. Returns the new actor.
 */
Actor *AttachCallbackAnimation(Actor *actor, void *callback) {
    Actor *obj = AllocActor(ACTOR_TYPE_ANIMATION, actor, -1);
    AnimationNodeState *sub = obj->extraData;
    AnimationCallback *extra = &sub->u.call;

    sub->kind = ANIMATION_KIND_CALLBACK;
    memset(extra, 0, 0x48);
    extra->callback = (AnimationCallbackFn) callback;

    actor->drawKindByte = 7;
    actor->flags |= ACTOR_FLAG_EXTRA_BORROWED;
    actor->extraData = extra;
    return obj;
}
