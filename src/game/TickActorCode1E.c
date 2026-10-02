#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode1EExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorExtraDataGroup.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/PlainMtx44.h"
#include "game/AppendActorHistoryEntry.h"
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


/**
 * @note Address: 0x8005A46C
 * @note Size: 0x7A4
 * @note Match: 97.66% (fuzzy)
 *
 * Tick of a code 0x1E actor (InitActorCode1E), a launcher with a state machine
 * over the phase logs. 0: after a rest of lbl_8029DB10 seconds it takes hold
 * of the level's player when the player is within lbl_8029BD18 of it on the
 * ground plane and just above it (the player is moved onto it, event 1 and the
 * first log run), state 1. 1: waits the first duration, then plays the second
 * log, starts the tracker and a sound (2). 2: waits the second duration, then
 * either replays the second log (tracker still running) or plays the third log
 * and lets the tracker's event and the sound go, moving to 3 and running the
 * state machine again. 3: waits the third duration then event 3, the fourth
 * log and 4; before that, at lbl_8029DB28 seconds with the player held, the
 * player is shot out at a random speed and yaw (its launch direction is set,
 * ResetWalkerForLaunch) and event 2 runs. 4: rests lbl_8029DB10 seconds. 5:
 * plays the fourth log, puts the actor back at its home and goes to 0.
 *
 * NonMatching: the same instructions as retail but for one copy of the actor
 * pointer, in other registers (retail holds the tick, the actor, its copy and
 * the log base in r27-r30).
 */
void TickActorCode1E(ActorTick *tick, Actor *actor) {
    ActorCode1EExtraData *extra = actor->extraData;

    for (;;) {
        switch (extra->state) {
        case 0: {
            Actor *player;

            if (extra->timer < lbl_8029DB10) {
                extra->timer = extra->timer + tick->dt;
                return;
            }
            player = g_levelData->player;
            if (player != NULL && !(g_levelData->flags & 0x820)) {
                f32 dx = actor->pos.x - player->pos.x;
                f32 dz = actor->pos.z - player->pos.z;

                if (dz * dz + dx * dx <= lbl_8029BD18 * lbl_8029BD18
                    && player->pos.y < lbl_8029DB14 + (lbl_8029DB18 + extra->home.y)
                    && !(((CarriedExtraData *) player->extraData)->flags & 0x80)) {
                    s32 i;

                    extra->carried = player;
                    FireActorMovementEvent(player, 8);
                    extra->playerY = player->pos.y;
                    player->pos = extra->owner->pos;
                    extra->flags |= 1;
                    extra->timer = kActorExtraDataDefaultZero;
                    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                        StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
                    }
                    fn_8002F588(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[0]; i++) {
                        AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids0[i]->param2, 0,
                                                g_timedEventPhaseLogs.times0[i]);
                    }
                    SetActorExtraDataShortField0x28(extra->child, 1);
                    PlaySfxAtPositionB(0xF5, &actor->pos, lbl_8029DB20);
                    extra->timer = kActorExtraDataDefaultZero;
                    extra->state = 1;
                    return;
                }
            }
            return;
        }
        case 1: {
            s32 i;

            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[0]) {
                extra->timer = kActorExtraDataDefaultZero;
                extra->state = 2;
                fn_8002F588(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                    AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids1[i]->param2, 0,
                                            g_timedEventPhaseLogs.times1[i]);
                }
                SetActorExtraDataShortField0x28(extra->child, 1);
                StartStepTracker(&g_timedEventPhaseLog, 0);
                extra->flags |= 2;
                extra->sfx = SpawnSfxEmitterActor(0xF6, actor, lbl_8029DB24);
                return;
            }
            break;
        }
        case 2: {
            BOOL advanced;
            s32 i;

            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[1]) {
                if (extra->flags & 2) {
                    extra->timer = kActorExtraDataDefaultZero;
                    fn_8002F588(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[1]; i++) {
                        AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids1[i]->param2, 0,
                                                g_timedEventPhaseLogs.times1[i]);
                    }
                    SetActorExtraDataShortField0x28(extra->child, 1);
                    goto trackTracker;
                }
                {
                    s32 id;

                    fn_8002F588(extra->child);
                    for (i = 0; i < g_timedEventPhaseLogs.counts[2]; i++) {
                        AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids2[i]->param2, 0,
                                                g_timedEventPhaseLogs.times2[i]);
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
                extra->timer = kActorExtraDataDefaultZero;
                extra->state = 3;
            } else {
            trackTracker:
                if (extra->flags & 2) {
                    s32 result = StepTimedTracker(&g_timedEventPhaseLog, tick->dt);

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

            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= g_timedEventPhaseLogs.durations[2]) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
                }
                ResetStepTracker(&g_timedEventPhaseLog);
                extra->timer = kActorExtraDataDefaultZero;
                extra->startY = actor->pos.y;
                fn_8002F588(extra->child);
                for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                    AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids3[i]->param2, 0,
                                            g_timedEventPhaseLogs.times3[i]);
                }
                SetActorExtraDataShortField0x28(extra->child, -1);
                extra->state = 4;
                return;
            }
            if ((extra->flags & 1) && extra->timer >= lbl_8029DB28) {
                Actor *player = extra->carried;
                CarriedPart *part = ((CarriedExtraData0x110 *) player->extraData)->part;
                PlainMtx44 yawMtx;
                Vec launchDir;
                f32 reach;
                f32 spread;
                f32 random;
                f32 speed;
                s32 jitter;

                player->pos = actor->pos;
                extra->carried->pos.y = extra->carried->pos.y + lbl_8029DB2C;
                launchDir = g_unitAxes[2];
                reach = CalcProjectileSpeed(lbl_8029DB30 * lbl_8029BD18, lbl_8029DB34, part->unk10);
                spread = extra->maxSpeed - reach;
                random = MTRandomFloat();
                speed = reach + Fmodf(random, spread);
                jitter = MTRandomSmall() % extra->yawSpread;
                if (MTRandomSmall() & 1) {
                    jitter *= -1;
                }
                RotYToMtx44(yawMtx.m, lbl_8029DB38 * (jitter + extra->launchYaw) / lbl_8029DB3C);
                RotatePoint(&launchDir, &launchDir, yawMtx.m);
                part->dropPoint = launchDir;
                ResetWalkerForLaunch(extra->carried, 0, speed, lbl_8029DB40);
                extra->carried = NULL;
                extra->flags &= ~1;
                PlaySfxAtPositionB(0xF7, &actor->pos, lbl_8029DB20);
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
                    return;
                }
            }
            break;
        }
        case 4:
            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= lbl_8029DB10) {
                extra->timer = kActorExtraDataDefaultZero;
                extra->state = 5;
                return;
            }
            break;
        case 5: {
            s32 i;

            fn_8002F588(extra->child);
            for (i = 0; i < g_timedEventPhaseLogs.count3; i++) {
                AppendActorHistoryEntry(extra->child, g_timedEventPhaseLogs.ids3[i]->param2, 0,
                                        g_timedEventPhaseLogs.times3[i]);
            }
            SetActorExtraDataShortField0x28(extra->child, -1);
            extra->timer = kActorExtraDataDefaultZero;
            extra->flags = 0;
            actor->pos = extra->home;
            extra->state = 0;
            break;
        }
        }
        return;
    }
}
