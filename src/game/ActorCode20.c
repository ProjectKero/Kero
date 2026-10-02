#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorExtraDataGroup.h"
#include "game/ActorTick.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/EvaluateEasingCurve.h"
#include "game/FadeMotion.h"
#include "game/FireActorMovementEvent.h"
#include "game/GadgetPlayerRange.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LerpVec3.h"
#include "game/MTRandom.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotAnim.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/TickGadgetPairState.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventLogSet.h"
#include "game/TickActorCode20.h"
#include "game/UnitAxes.h"
#include "game/UpdateGadgetSpinState.h"
#include "game/GadgetEventLogReplay.h"
#include "game/Vec3NormalizeH.h"
#include "game/PsVec.h"
#include "game/fn_800603A8.h"
#include "game/sweep_80060BAC.h"

/**
 * @note Address: 0x8005FCD8
 * @note Size: 0x6D0
 * @note Match: 98.24% (fuzzy)
 *
 * Tick of a code 0x20 gadget, one of a pair (InitActorCode20): it turns to
 * face the camera on the ground plane, then runs its state (extra data +0x26).
 * 0: it waits (the level's player in range of it, TickGadgetPairState's
 * test, takes hold of it); 1-3 are TickGadgetPairState's. 4: the player is
 * eased up to a point above the gadget over the timed log's second time. 5:
 * UpdateGadgetSpinState turns the player round it and sends it out of the
 * partner. 6 waits one of the logs' times, 7 waits out the cooldown and
 * puts the gadgets back to rest, and 8 waits for the player to leave.
 *
 * NonMatching: the saved registers are numbered differently (retail keeps the
 * tick in r29 and the actor in r30), and retail reads g_levelData again after
 * the state 8 loop where this keeps the first read.
 */
void TickActorCode20(ActorTick *tick, Actor *actor) {
    ActorCode32ExtraData *extra = actor->extraData;
    Vec delta;
    Actor *player;
    s32 i;

    extra->flags &= ~1;
    SubVecXZ(&delta, &actor->pos, &g_scene->activeView->camera.eye);
    if (NormalizeVec3(&delta) > kGapEpsilon) {
        actor->rot[2] = delta;
        actor->rot[1] = g_unitAxes[1];
        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    switch (extra->state) {
    case 0:
        extra->timer = extra->timer + tick->dt;
        player = g_levelData->player;
        if (IsPlayerInGadgetRange(player, actor)) {
            extra->carried = player;
            extra->timer = lbl_8029DBF8;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[0].ids, g_timedEventLogSet.logs[0].values, &g_timedEventLogSet.counts[1]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 4;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 1);
            }
            SwitchAnimChannel(player, 0x10);
            FireActorMovementEvent(player, 8);
            extra->grabPos = player->pos;
            extra->flags |= 4;
            return;
        }
        if (extra->timer >= g_timedEventLogSet.vec.y) {
            extra->timer = lbl_8029DBF8;
            extra->state = 2;
            extra->partner->flags |= 4;
            StartFadeMotion((Actor *) extra->effectA, 2, fn_800603DC);
            StartFadeMotion((Actor *) extra->effectB, 1, NULL);
            extra->flags &= ~4;
            extra->partner->flags |= 0x40;
            return;
        }
        break;
    case 1:
    case 2:
    case 3:
        TickGadgetPairState(tick, actor, extra);
        break;
    case 8: {
        PlayerRecord *record = g_levelData->players;
        s32 count = g_levelData->playerCount;
        BOOL near = FALSE;

        for (i = 0; i < count; i++, record++) {
            if (record->field0x16 == 0) {
                f32 dx = record->field0x24->pos.x - actor->pos.x;
                f32 dz = record->field0x24->pos.z - actor->pos.z;

                if (dx * dx + dz * dz < lbl_8029DBF4) {
                    near = TRUE;
                    break;
                }
            }
        }
        if (!near && g_levelData->player == NULL) {
            SetActorExtraDataShortField0x1C(extra->partner, kGadgetPointTable[extra->tier][extra->pointColumn]);
            extra->state = 7;
            extra->timer = lbl_8029DBF8;
            ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(extra->partner);
        }
        break;
    }
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= g_timedEventLogSet.sums[1]) {
            extra->timer = lbl_8029DBF8;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values, &g_timedEventLogSet.counts[2]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 5;
            extra->spinAxis = g_unitAxes[0];
            StartStepTracker(&g_timedEventLog, 0);
            extra->flags |= 2;
            extra->sfx = SpawnSfxEmitterActor(0xFE, actor, lbl_8029DBFC);
        } else {
            Vec target;

            EvaluateEasingCurve(2, extra->timer, g_timedEventLogSet.sums[1]);
            target.x = actor->pos.x;
            target.y = lbl_8029DC00 + actor->pos.y;
            target.z = actor->pos.z;
            LerpVec3(&extra->carried->pos, &extra->grabPos, &target, lbl_8029DC00);
        }
        break;
    case 5:
        UpdateGadgetSpinState(tick, actor, extra);
        break;
    case 6:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= g_timedEventLogSet.sums[3]) {
            extra->state = 7;
        }
        break;
    case 9:
        break;
    case 7:
        if (extra->cooldown > lbl_8029DBF8) {
            extra->cooldown = extra->cooldown - tick->dt;
            return;
        }
        ReplayTimedEventLog(extra, g_timedEventLogSet.ids0, g_timedEventLogSet.values0, &g_timedEventLogSet.counts[0]);
        SetActorExtraDataShortField0x28(extra->child, -1);
        extra->timer = lbl_8029DBF8;
        extra->state = 0;
        ConfigureActorSubStateEffect(extra->effectA, actor, 2, g_timedEventLogSet.vec.z);
        ConfigureActorSubStateEffect(extra->effectB, extra->partner, 2, g_timedEventLogSet.vec.z);
        extra->partner->flags &= ~4;
        extra->flags &= ~4;
        actor->flags &= ~0x40;
        extra->partner->flags |= 0x40;
        if ((extra->flags & 8) && (MTRandomSmall() & 2)) {
            extra->state = 2;
            extra->partner->flags |= 4;
            StartFadeMotion((Actor *) extra->effectA, 2, fn_800603DC);
            StartFadeMotion((Actor *) extra->effectB, 1, NULL);
            extra->flags &= ~4;
            extra->partner->flags |= 0x40;
            extra->flags &= ~8;
        }
        break;
    }
}
