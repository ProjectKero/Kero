#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode08ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/FastSqrt.h"
#include "game/ActorTick.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LevelPlayerProximity.h"
#include "game/MTRandom.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/SetCurrentSlotFlag0x92.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TickActorCode08.h"
#include "game/BindActorEventRecord.h"

static void ThrowPlayerFromGadget(ActorTick *tick, Actor *actor, ActorCode08State *sub);

/**
 * @note Address: 0x80041CD4
 * @note Size: 0x5BC
 *
 * Tick callback of a code 8 actor, a gadget that grabs the level player, plays
 * a scripted sequence and throws it. While `busy` is set nothing runs.
 * Phase 0 waits for a standing (pose 6) player within lbl_8029D2D4 of the
 * gadget on the ground and takes it (pose 8, `grabbed`, script event 1). Phase 1
 * logs the first part of the sequence on the `log` actor and plays a sound
 * (event 2, phase 2); 2, 3 and 4 count lbl_8029D2D8, lbl_8029D2D0 and
 * lbl_8029D2CC seconds, each ending with the next script event; 5 throws the
 * player (ThrowPlayerFromGadget, which goes to phase 6); 6 counts out
 * lbl_8029D2CC and logs the end of the sequence (phase 7); 7 and 8 and 9 wait
 * for the player to be gone or away again (phases 9 and 0), 7 with event 7. Whenever
 * `grabbed` is set the player is kept in pose 8. Returns 0.
 *
 * NonMatching: register numbering only, plus the retail jump table (jumptable_801684D8).
 */
s32 TickActorCode08(ActorTick *tick, Actor *actor) {
    ActorCode08ExtraData *extra = actor->extraData;
    ActorCode08State *sub = &extra->state;

    if (sub->busy == 0) {
        switch (sub->phase) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6) {
                    if (IsLevelPlayerFlatNear(actor, lbl_8029D2D4)) {
                        playerExtra->pose = 8;
                        sub->phase = 1;
                        sub->grabbed = 1;
                        BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 1);
                    }
                }
            }
            break;
        }
        case 1: {
            Actor *log = sub->log;

            fn_8002F588(log);
            AppendActorHistoryEntry(log, sub->ids[0], 0, lbl_8029D2D8);
            AppendActorHistoryEntry(log, sub->ids[1], 0, lbl_8029D2DC);
            AppendActorHistoryEntry(log, sub->ids[1], 0, lbl_8029D2E0);
            AppendActorHistoryEntry(log, sub->ids[3], 0, lbl_8029D2E0);
            AppendActorHistoryEntry(log, sub->ids[2], 0, lbl_8029D2E4);
            AppendActorHistoryEntry(log, sub->ids[2], 0, lbl_8029D2E8);
            AppendActorHistoryEntry(log, sub->ids[1], 0, lbl_8029D2CC);
            SetActorExtraDataShortField0x28(log, 1);
            sub->timer = lbl_8029D2D4;
            sub->phase = 2;
            PlaySfxAtPositionB(0xF8, &actor->pos, lbl_8029D2EC);
            BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 2);
            break;
        }
        case 2:
            sub->timer = sub->timer - tick->dt;
            if (!(sub->timer > lbl_8029D2D8)) {
                sub->phase = 3;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 3);
            }
            break;
        case 3:
            sub->timer = sub->timer - tick->dt;
            if (!(sub->timer > lbl_8029D2D0)) {
                sub->phase = 4;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 4);
            }
            break;
        case 4:
            sub->timer = sub->timer - tick->dt;
            if (!(sub->timer > lbl_8029D2CC)) {
                sub->phase = 5;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 5);
            }
            break;
        case 5:
            ThrowPlayerFromGadget(tick, actor, sub);
            break;
        case 6: {
            Actor *log = sub->log;

            sub->timer = sub->timer - tick->dt;
            if (!(sub->timer > lbl_8029D2CC)) {
                fn_8002F588(log);
                AppendActorHistoryEntry(log, sub->ids[0], 0, lbl_8029D2F0);
                AppendActorHistoryEntry(log, sub->ids[4], 0, lbl_8029D2F4);
                AppendActorHistoryEntry(log, sub->ids[5], 0, lbl_8029D2F8);
                SetActorExtraDataShortField0x28(log, -1);
                sub->phase = 7;
            }
            break;
        }
        case 7:
            if (g_levelData->player == NULL) {
                sub->phase = 9;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 7);
            } else if (!IsLevelPlayerFlatNear(actor, lbl_8029D2D4)) {
                sub->phase = 9;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 7);
            }
            break;
        case 8:
            if (g_levelData->player == NULL) {
                sub->phase = 0;
            } else if (!IsLevelPlayerNear(actor, lbl_8029D2FC, lbl_8029D300)) {
                sub->phase = 0;
            }
            break;
        case 9:
            if (g_levelData->player == NULL) {
                sub->phase = 0;
            }
            break;
        }
    }
    if (sub->grabbed != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x80042290
 * @note Size: 0x2C8
 *
 * Phase 5 of the gadget: the throw. The phase becomes 6 with lbl_8029D2DC
 * seconds on the clock, the sequence is logged on the `log` actor and a sound
 * plays. The player is pushed away from the gadget: the direction from the
 * gadget to it on the ground (straight along z when they coincide), turned by
 * a random fraction of `spreadDir`, becomes the drop point of the player
 * walker, and the player is launched with `launchSpeed` and `launchAngle`
 * plus random fractions of their spreads. Then `grabbed` is cleared and
 * script event 6 runs.
 *
 * NonMatching: float register numbering (retail keeps three values in f29 to f31) and the shared-pool conversion constant.
 */
static void ThrowPlayerFromGadget(ActorTick *tick, Actor *actor, ActorCode08State *sub) {
    Actor *log = sub->log;
    Actor *player = g_levelData->player;
    CarriedPart *part;
    f32 dx;
    f32 dz;
    f32 cosTurn;
    f32 sinTurn;
    f32 speedKick;
    f32 angleKick;

    sub->phase = 6;
    sub->timer = lbl_8029D2DC;
    fn_8002F588(log);
    AppendActorHistoryEntry(log, sub->ids[1], 0, lbl_8029D2E0);
    AppendActorHistoryEntry(log, sub->ids[0], 0, lbl_8029D2E0);
    AppendActorHistoryEntry(log, sub->ids[3], 0, lbl_8029D2E8);
    AppendActorHistoryEntry(log, sub->ids[1], 0, lbl_8029D304);
    AppendActorHistoryEntry(log, sub->ids[0], 0, lbl_8029D2CC);
    SetActorExtraDataShortField0x28(log, 1);
    PlaySfxAtPositionB(0xF9, &actor->pos, lbl_8029D2EC);
    dx = player->pos.x - actor->pos.x;
    part = ((CarriedExtraData0x110 *) player->extraData)->part;
    dz = player->pos.z - actor->pos.z;
    if (lbl_8029D2CC == dx && lbl_8029D2CC == dz) {
        dz = lbl_8029D2CC;
        dx = lbl_8029D2D0;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx = dx * inv;
        dz = dz * inv;
    }
    SinCosPoly(&sinTurn, &cosTurn, (sub->spreadDir / lbl_8029D308) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
    part->dropPoint.x = dx * cosTurn - dz * sinTurn;
    part->dropPoint.y = lbl_8029D2CC;
    part->dropPoint.z = dz * cosTurn + dx * sinTurn;
    speedKick = (sub->spreadSpeed / lbl_8029D308) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    angleKick = (sub->spreadAngle / lbl_8029D308) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
    SetCurrentSlotFlag0x92();
    ResetWalkerForLaunch(player, 0, sub->launchSpeed + speedKick, sub->launchAngle + angleKick);
    sub->grabbed = 0;
    BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 6);
}
