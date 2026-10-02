#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorExtraDataGroup.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/BuildRotationMatrices.h"
#include "game/CalcProjectileRange.h"
#include "game/Fmodf.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PoolNodeList.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/StepTracker.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventLogSet.h"
#include "game/TransformPoint.h"
#include "game/UnitAxes.h"
#include "game/UpdateGadgetSpinState.h"
#include "game/GadgetEventLogReplay.h"
#include "game/BindActorEventRecord.h"

/**
 * @note Address: 0x80060490
 * @note Size: 0x478
 * @note Match: 99.97% (fuzzy)
 *
 * State 5 of a code 0x20 gadget: the carried player is turned round the gadget
 * about `spinAxis` (a growing angle, `liftY` above it) while the timer runs.
 * When the timer reaches the timed log's third time the player is let go from
 * the gadget's partner: with the tracker running (flag 2) the log is only
 * replayed once more and the timer restarts; otherwise the player is thrown
 * along the unit Z axis turned about the vertical by the launch yaw and a
 * random amount, at the larger of the minimum speed and the speed that
 * reaches the gadget's range, plus a random part of the spread. The events and
 * logs of the throw are run, the sound emitter released and state 6 entered
 * (returning 1). Returns 0 while it is still spinning.
 *
 * NonMatching: the launch speed lands in a different float register, and the
 * int-to-float bias constant is this compile's own copy (retail shares
 * lbl_8029DC28).
 */
s32 UpdateGadgetSpinState(ActorTick *tick, Actor *actor, ActorCode32ExtraData *extra) {
    AlignedMtx44 yawMtx;
    AlignedMtx44 finalMtx;
    AlignedMtx44 axisMtx;
    AlignedMtx44 negMtx;
    AlignedMtx44 posMtx;
    Vec launchDir;
    Vec newPos;

    extra->timer = extra->timer + tick->dt;
    if (extra->timer >= g_timedEventLogSet.sums[2]) {
        if (extra->flags & 2) {
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values,
                                &g_timedEventLogSet.counts[2]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->timer = lbl_8029DBF8;
        } else {
            CarriedPart *part = ((CarriedExtraData0x110 *) extra->carried->extraData)->part;
            f32 minSpeed;
            f32 speed;
            f32 reach;
            f32 spread;
            f32 random;
            s32 jitter;
            s32 id;

            launchDir = g_unitAxes[2];
            minSpeed = extra->minSpeed;
            reach = CalcProjectileSpeed(lbl_8029DC08, lbl_8029DC0C, part->unk10);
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
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
            }
            RotYToMtx44(yawMtx.m, lbl_8029DC10 * (jitter + extra->launchYaw) / lbl_8029DC14);
            RotatePoint(&launchDir, &launchDir, yawMtx.m);
            part->dropPoint = launchDir;
            ResetWalkerForLaunch(extra->carried, 0, speed, lbl_8029DC0C);
            extra->carried = NULL;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
            }
            id = GetTimedEventLogId(&g_timedEventLog, GetTrackerStep(&g_timedEventLog));
            if (id != 0) {
                ActorEventRecordManager *records = g_scene->eventRecords;

                BindActorEventRecord(records, id, actor, (void *) GetTrackerStep(&g_timedEventLog));
            }
            ResetStepTracker(&g_timedEventLog);
            extra->timer = lbl_8029DBF8;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[2].ids, g_timedEventLogSet.logs[2].values,
                                &g_timedEventLogSet.counts[3]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 6;
            if (extra->sfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, extra->sfx);
                extra->sfx = NULL;
            }
            PlaySfxAtPositionB(0xFF, &actor->pos, lbl_8029DC04);
            return 1;
        }
    }
    Mtx44Identity(negMtx.m);
    Mtx44Identity(posMtx.m);
    extra->liftY = kMinGapValue;
    extra->spin = lbl_8029DC1C * (lbl_8029DC20 * tick->dt) + extra->spin;
    negMtx.m[3][0] = -actor->pos.x;
    negMtx.m[3][1] = -actor->pos.y + extra->liftY;
    negMtx.m[3][2] = -actor->pos.z;
    AxisAngleToMtx44(axisMtx.m, &extra->spinAxis, extra->spin);
    posMtx.m[3][0] = actor->pos.x;
    posMtx.m[3][1] = lbl_8029DC00 + actor->pos.y;
    posMtx.m[3][2] = actor->pos.z;
    ConcatMtx44(finalMtx.m, negMtx.m, axisMtx.m);
    ConcatMtx44(finalMtx.m, finalMtx.m, posMtx.m);
    TransformPoint(&newPos, &actor->pos, finalMtx.m);
    extra->carried->pos = newPos;
    if (extra->flags & 2) {
        s32 result = StepTimedTracker(&g_timedEventLog, tick->dt);

        if (result != 1 && result >= 1 && result < 4) {
            extra->flags &= ~2;
            ResetTrackerConfig(&g_timedEventLog);
        }
    }
    return 0;
}
