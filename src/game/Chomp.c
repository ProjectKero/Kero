#include <dolphin/types.h>
#include <string.h>
#include <dolphin/mtx.h>

#include "game/MotionNodeState.h"
#include "game/AttachActorEffect.h"
#include "game/ActorTreeOps.h"
#include "game/Actor.h"
#include "game/ChompExtraData.h"
#include "game/KeroVM.h"
#include "game/ActorExtraDataGroup.h"
#include "game/PlainMtx44.h"
#include "game/ActorAlloc.h"
#include "game/CameraMatrices.h"
#include "game/CarryExtraData.h"
#include "game/ProjectileSweep.h"
#include "game/ActorMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/ReleasePoolNode.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/Chomp.h"
#include "game/UnitAxes.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/TimedEventPhaseLog.h"
#include "game/MotionSweep.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorEvent.h"

/* The launcher gadget's grab radius, scaled by its actor at init. */
f32 g_chompGrabRadius = 2.0f;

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
        if (extra->flags & 2) {
            extra->timer = 0.0f;
            ResetMotionPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->shapeIndex, g_timedEventPhaseLogs.times1[i],
                                        0);
            }
            SetMotionFramesRepeats(extra->child, 1);
        } else {

            ResetMotionPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.counts[2]; i++) {
                id = g_timedEventPhaseLogs.ids2[i]->shapeIndex;
                AppendMotionFrame(extra->child, id, g_timedEventPhaseLogs.times2[i], 0);
            }
            SetMotionFramesRepeats(extra->child, 1);
            id = GetTimedEventLogId(&g_timedEventPhaseLog, GetTrackerStep(&g_timedEventPhaseLog));
            if (id != 0) {
                KeroVM *records = g_scene->vm;

                StartKeroFiberAt(records, id, actor, (void *) GetTrackerStep(&g_timedEventPhaseLog));
            }
            if (extra->sfx != NULL) {
                ReleaseActor(g_scene->actorPool, extra->sfx);
                extra->sfx = NULL;
            }
            extra->timer = 0.0f;
            extra->state = 3;
            return TRUE;
        }
    }
    if (extra->flags & 2) {
        s32 result = StepTimedTracker(&g_timedEventPhaseLog, scene->frameDt);

        if (result != 1 && result >= 1 && result < 4) {
            extra->flags &= ~2;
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
    extra->child = AllocChildActorWithShapeRecordBuffer(ctx);
    extra->owner = ctx;
    extra->home = extra->owner->pos;
    extra->flags = 0;
    extra->state = 5;
    extra->timer = 0.0f;
    extra->launchYaw = 0;
    extra->yawSpread = 0x1E;
    extra->maxSpeed = 5.5f;
    if (ctx->flags & ACTOR_FLAG_SCALED) {
        g_chompGrabRadius *= ctx->scale.x;
    }
    ctx->flags |= 0x20;
    return ctx;
}

/**
 * @note Address: 0x8005AC10
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Writes 2 s16 fields (+0x38/+0x3A) and 1 f32 field (+0x50) into the
 * actor's own extra-data buffer. Reached only through
 * g_keroNatives via KeroNatives_8002E2AC's
 * merged OpSetChompLaunch half, which forwards 3 raw
 * stack values plus a trailing float.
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
 * @note Match: 98.87% (fuzzy) 72 (objcmp) 72 (rawdiff)
 *
 * Tick of Chomp (actor code 0x1E, InitChomp; Bottle Cap #27), a launcher with a state machine
 * over the phase logs. 0: after a rest of 1.0f seconds it takes hold
 * of the level's player when the player is within g_chompGrabRadius of it on the
 * ground plane and just above it (the player is moved onto it, event 1 and the
 * first log run), state 1. 1: waits the first duration, then plays the second
 * log, starts the tracker and a sound (2). 2: waits the second duration, then
 * either replays the second log (tracker still running) or plays the third log
 * and lets the tracker's event and the sound go, moving to 3 and running the
 * state machine again. 3: waits the third duration then event 3, the fourth
 * log and 4; before that, at 0.73333335f seconds with the player held, the
 * player is shot out at a random speed and yaw (its launch direction is set,
 * ResetWalkerForLaunch) and event 2 runs. 4: rests 1.0f seconds. 5:
 * plays the fourth log, puts the actor back at its home and goes to 0.
 *
 * State 0's ground-plane delta to the player is a Vec (two scalars number
 * its floating-point registers differently).
 *
 * NonMatching: retail keeps a second copy of the actor pointer (r28),
 * hoisted out of the loop, and branches straight out of state 0 where this
 * build adds a dead branch. The rest differs only in register numbering.
 * Reading `owner` (the actor itself) once at the top stands in for that
 * copy (248 -> 169); retail reads extra->owner where it is used, and a
 * plain `Actor *self = actor;` is folded away.
 */
void TickChomp(Scene *scene, Actor *actor) {
    ChompExtraData *extra = actor->extraData;
    Actor *owner = extra->owner;

    for (;;) {
        switch (extra->state) {
        case 0: {
            Actor *player;

            if (extra->timer < 1.0f) {
                extra->timer += scene->frameDt;
                return;
            }
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
                Vec delta;

                delta.x = actor->pos.x - player->pos.x;
                delta.z = actor->pos.z - player->pos.z;
                if (delta.z * delta.z + delta.x * delta.x <= g_chompGrabRadius * g_chompGrabRadius
                    && player->pos.y < 1.4f + (2.0f + extra->home.y)
                    && !(((CarriedExtraData *) player->extraData)->flags & 0x80)) {
                    s32 i;

                    extra->carried = player;
                    SetMovementPose(player, 8);
                    extra->playerY = player->pos.y;
                    player->pos = owner->pos;
                    extra->flags |= 1;
                    extra->timer = 0.0f;
                    StartActorEvent(actor, 1);
                    ResetMotionPlayback(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[0]; i++) {
                        AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids0[i]->shapeIndex, g_timedEventPhaseLogs.times0[i],
                                                0);
                    }
                    SetMotionFramesRepeats(extra->child, 1);
                    PlaySfxAtPositionB(0xF5, &actor->pos, 100.0f);
                    extra->timer = 0.0f;
                    extra->state = 1;
                    return;
                }
            }
            return;
        }
        case 1: {
            s32 i;

            extra->timer += scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[0]) {
                extra->timer = 0.0f;
                extra->state = 2;
                ResetMotionPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                    AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->shapeIndex, g_timedEventPhaseLogs.times1[i],
                                            0);
                }
                SetMotionFramesRepeats(extra->child, 1);
                StartStepTracker(&g_timedEventPhaseLog, 0);
                extra->flags |= 2;
                extra->sfx = SpawnSfxEmitterActor(0xF6, actor, 20.0f);
                return;
            }
            break;
        }
        case 2:
            if (!UpdateChompTrackedPhase(scene, actor, extra)) {
                return;
            }
            continue;
        case 3: {
            s32 i;

            extra->timer += scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[2]) {
                StartActorEvent(actor, 3);
                ResetStepTracker(&g_timedEventPhaseLog);
                extra->timer = 0.0f;
                extra->startY = actor->pos.y;
                ResetMotionPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                    AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->shapeIndex, g_timedEventPhaseLogs.times3[i],
                                            0);
                }
                SetMotionFramesRepeats(extra->child, -1);
                extra->state = 4;
                return;
            }
            if ((extra->flags & 1) && extra->timer >= 0.73333335f) {
                Actor *player = extra->carried;
                MotionSweep *part = ((RenderSlotExtraData *) player->extraData)->sweep;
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
                jitter = MTRandomSmall() % extra->yawSpread;
                if (MTRandomSmall() & 1) {
                    jitter *= -1;
                }
                RotYToMtx44(yawMtx.m, 3.1415927f * (jitter + extra->launchYaw) / 180.0f);
                RotatePoint(&launchDir, &launchDir, yawMtx.m);
                part->anchor = launchDir;
                ResetWalkerForLaunch(extra->carried, 0, speed, -0.7853982f);
                extra->carried = NULL;
                extra->flags &= ~1;
                PlaySfxAtPositionB(0xF7, &actor->pos, 100.0f);
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 2);
                    return;
                }
            }
            break;
        }
        case 4:
            extra->timer += scene->frameDt;
            if (extra->timer >= 1.0f) {
                extra->timer = 0.0f;
                extra->state = 5;
                return;
            }
            break;
        case 5: {
            s32 i;

            ResetMotionPlayback(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->shapeIndex, g_timedEventPhaseLogs.times3[i],
                                        0);
            }
            SetMotionFramesRepeats(extra->child, -1);
            extra->timer = 0.0f;
            extra->flags = 0;
            actor->pos = extra->home;
            extra->state = 0;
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
 * Allocates a motion node (`AllocActor(ACTOR_TYPE_MOTION, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `callback` into that
 * data's own +0x24 field. Also mutates `actor` itself: replaces the low 6
 * bits of `actor`'s own +0x1B byte with 7, sets bit 0x80000000 of `actor`'s own
 * +0x10 flags word, and stores extraData+0x10 (the callback block of the new
 * motion node) into `actor`'s own +0x74 field. Returns the new actor.
 */
Actor *AttachActorEffect(Actor *actor, void *callback) {
    Actor *obj = AllocActor(ACTOR_TYPE_MOTION, actor, -1);
    MotionNodeState *sub = (MotionNodeState *) obj->extraData;
    MotionCallback *extra = &sub->u.call;

    sub->kind = MOTION_KIND_CALLBACK;
    memset(extra, 0, 0x48);
    extra->callback = (MotionCallbackFn) callback;

    actor->unk1B_lo = 7;
    actor->flags |= 0x80000000;
    actor->extraData = extra;
    return obj;
}
