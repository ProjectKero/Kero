#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode1EExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorExtraDataGroup.h"
#include "game/ActorStateContext.h"
#include "game/PlainMtx44.h"
#include "game/AppendMotionFrame.h"
#include "game/BuildRotationMatrices.h"
#include "game/CarryExtraData.h"
#include "game/CalcProjectileRange.h"
#include "game/FireActorMovementEvent.h"
#include "game/Fmodf.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/PoolNodeList.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/StepTracker.h"
#include "game/TickActorCode1E.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/UnitAxes.h"
#include "game/BindActorEventRecord.h"
#include "game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/ActorCode.h"
#include "game/InitActorCode1E.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"


/**
 * @note Address: 0x8005A46C
 * @note Size: 0x7A4
 * @note Match: 97.64% (fuzzy)
 *
 * Tick of a code 0x1E actor (InitActorCode1E), a launcher with a state machine
 * over the phase logs. 0: after a rest of 1.0f seconds it takes hold
 * of the level's player when the player is within g_launcherGrabRadius of it on the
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
 * NonMatching: the same instructions as retail but for one copy of the actor
 * pointer, in other registers (retail holds the tick, the actor, its copy and
 * the log base in r27-r30).
 */
void TickActorCode1E(Scene *scene, Actor *actor) {
    ActorCode1EExtraData *extra = actor->extraData;

    for (;;) {
        switch (extra->state) {
        case 0: {
            Actor *player;

            if (extra->timer < 1.0f) {
                extra->timer = extra->timer + scene->frameDt;
                return;
            }
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & 0x820)) {
                f32 dx = actor->pos.x - player->pos.x;
                f32 dz = actor->pos.z - player->pos.z;

                if (dz * dz + dx * dx <= g_launcherGrabRadius * g_launcherGrabRadius
                    && player->pos.y < 1.4f + (2.0f + extra->home.y)
                    && !(((CarriedExtraData *) player->extraData)->flags & 0x80)) {
                    s32 i;

                    extra->carried = player;
                    FireActorMovementEvent(player, 8);
                    extra->playerY = player->pos.y;
                    player->pos = extra->owner->pos;
                    extra->flags |= 1;
                    extra->timer = 0.0f;
                    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                        StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
                    }
                    ResetMotionPlayback(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[0]; i++) {
                        AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids0[i]->param2, g_timedEventPhaseLogs.times0[i],
                                                0);
                    }
                    SetActorExtraDataShortField0x28(extra->child, 1);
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

            extra->timer = extra->timer + scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[0]) {
                extra->timer = 0.0f;
                extra->state = 2;
                ResetMotionPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                    AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->param2, g_timedEventPhaseLogs.times1[i],
                                            0);
                }
                SetActorExtraDataShortField0x28(extra->child, 1);
                StartStepTracker(&g_timedEventPhaseLog, 0);
                extra->flags |= 2;
                extra->sfx = SpawnSfxEmitterActor(0xF6, actor, 20.0f);
                return;
            }
            break;
        }
        case 2: {
            BOOL advanced;
            s32 i;

            extra->timer = extra->timer + scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[1]) {
                if (extra->flags & 2) {
                    extra->timer = 0.0f;
                    ResetMotionPlayback(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                        AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids1[i]->param2, g_timedEventPhaseLogs.times1[i],
                                                0);
                    }
                    SetActorExtraDataShortField0x28(extra->child, 1);
                    goto trackTracker;
                }
                {
                    s32 id;

                    ResetMotionPlayback(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[2]; i++) {
                        AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids2[i]->param2, g_timedEventPhaseLogs.times2[i],
                                                0);
                    }
                    SetActorExtraDataShortField0x28(extra->child, 1);
                    id = GetTimedEventLogId(&g_timedEventPhaseLog, GetTrackerStep(&g_timedEventPhaseLog));
                    if (id != 0) {
                        ActorEventRecordManager *records = g_scene->eventRecords;

                        BindActorEventRecord(records, id, actor, (void *) GetTrackerStep(&g_timedEventPhaseLog));
                    }
                }
                if (extra->sfx != NULL) {
                    ReleasePoolNode(g_scene->actorPool, extra->sfx);
                    extra->sfx = NULL;
                }
                advanced = TRUE;
                extra->timer = 0.0f;
                extra->state = 3;
            } else {
            trackTracker:
                if (extra->flags & 2) {
                    s32 result = StepTimedTracker(&g_timedEventPhaseLog, scene->frameDt);

                    if (result != 1 && result >= 1 && result < 4) {
                        extra->flags &= ~2;
                        ResetTrackerConfig(&g_timedEventPhaseLog);
                    }
                }
                advanced = FALSE;
            }
            if (!advanced) {
                return;
            }
            continue;
        }
        case 3: {
            s32 i;

            extra->timer = extra->timer + scene->frameDt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[2]) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
                }
                ResetStepTracker(&g_timedEventPhaseLog);
                extra->timer = 0.0f;
                extra->startY = actor->pos.y;
                ResetMotionPlayback(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                    AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->param2, g_timedEventPhaseLogs.times3[i],
                                            0);
                }
                SetActorExtraDataShortField0x28(extra->child, -1);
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
                extra->carried->pos.y = extra->carried->pos.y + 3.86f;
                launchDir = g_unitAxes[2];
                reach = CalcProjectileSpeed(1.2f * g_launcherGrabRadius, -45.0f, part->gravityScale);
                spread = extra->maxSpeed - reach;
                random = MTRandomFloat();
                speed = reach + Fmodf(random, spread);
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
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
                    return;
                }
            }
            break;
        }
        case 4:
            extra->timer = extra->timer + scene->frameDt;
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
                AppendMotionFrame(extra->child, g_timedEventPhaseLogs.ids3[i]->param2, g_timedEventPhaseLogs.times3[i],
                                        0);
            }
            SetActorExtraDataShortField0x28(extra->child, -1);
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
 * @note Address: 0x8005AC10
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Writes 2 s16 fields (+0x38/+0x3A) and 1 f32 field (+0x50) into the
 * actor's own extra-data buffer. Reached only through
 * g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002E2AC.c's
 * merged OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50 half, which forwards 3 raw
 * argSlots values plus a trailing float - real field meaning
 * unconfirmed beyond offsets/widths.
 */
void SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(void *actor, s32 a, s32 b, f32 c) {
    void *extraData = ((Actor *) actor)->extraData;
    *(s16 *) ((u8 *) extraData + 0x38) = a;
    *(s16 *) ((u8 *) extraData + 0x3A) = b;
    *(f32 *) ((u8 *) extraData + 0x50) = c;
}

/**
 * @note Address: 0x8005AC24
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Sets `ctx` up as a code 0x1E launcher (ActorCode1EExtraData): the actor
 * that records its phase logs, the actor itself and its position as home,
 * state 5 (TickActorCode1E puts it at rest), a yaw spread of 0x1E degrees and
 * a launch speed ceiling of 5.5. When ctx has flag 0x10000000 the grab radius
 * g_launcherGrabRadius is scaled by its X scale. Returns ctx.
 */
Actor *InitActorCode1E(Actor *ctx) {
    ActorCode1EExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1E);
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
        g_launcherGrabRadius *= ctx->scale.x;
    }
    ctx->flags |= 0x20;
    return ctx;
}
