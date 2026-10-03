#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorExtraDataGroup.h"
#include "game/AppendMotionFrame.h"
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
/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): both
 * functions here are event/state CALLBACKS, never `bl`-called directly
 * - found via a whole-.text `lis`/`addi` pair scan for each function's
 * own address (see tools/elfutil.py's find_address_taken_refs). Each
 * has TWO real reference sites, always the same shape: the callback's
 * address is loaded into r5 immediately before `bl StartFadeMotion`
 * (.text:0x80032930, size 0x130, still undecompiled) alongside an
 * object pointer (r3) and a small integer (r4, seen as 1 and 2 across
 * the 4 sites) - i.e. `StartFadeMotion(obj, eventOrSlotId, callback)`, a
 * generic event-handler/callback REGISTRATION function (structurally
 * consistent with this project's other ActorEventRecord-style dispatch
 * tables - see kero_actor_event_record_retrofit memory). fn_800603A8
 * sites: 0x800609CC/0x800609D0 and 0x80060B18/0x80060B20. fn_800603DC
 * sites: 0x8005FF78/0x8005FF88 and 0x80060324/0x8006032C. Both
 * callbacks clear/set flag bits on a shared nested struct chain
 * (arg0+0x10, then +0x74, then +0x40) - consistent with a matched
 * enter/exit or show/hide pair of hooks on the same object, but not
 * confirmed. Not graduated: StartFadeMotion and every one of its 4 real
 * call sites are still undecompiled - decompiling StartFadeMotion would
 * likely settle the exact registration convention (and the `r4`
 * 1-vs-2 meaning) for this whole cluster. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_800603FC.h"
#include <dolphin/mtx.h>
#include "game/ActorStateContext.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/CalcProjectileRange.h"
#include "game/Fmodf.h"
#include "game/MTRandomFloat.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PoolNodeList.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/StepTracker.h"
#include "game/TransformPoint.h"
#include "game/BindActorEventRecord.h"
#include "game/SetSubFieldsAndClampGap.h"
#include "game/ActorCode.h"
#include "game/AllocActorWithBytes.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorFlag0x20000000AndClearExtraDataByte0x12.h"
#include "game/InitActorCode20.h"









s16 kGadgetPointTable[2][4] = {
    { 150, 100, 70, 50 },
    { 200, 150, 100, 70 },
};

/**
 * @note Address: 0x8005FCD8
 * @note Size: 0x6D0
 * @note Match: 98.32% (fuzzy)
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
void TickActorCode20(Scene *scene, Actor *actor) {
    ActorCode32ExtraData *extra = actor->extraData;
    Vec delta;
    Actor *player;
    s32 i;

    extra->flags &= ~1;
    SubVecXZ(&delta, &actor->pos, &g_scene->activeView->camera.eye);
    if (NormalizeVec3(&delta) > 1e-07f) {
        actor->rot[2] = delta;
        actor->rot[1] = g_unitAxes[1];
        CrossVec(&g_unitAxes[1], &actor->rot[2], &actor->rot[0]);
        NormalizeVec3(&actor->rot[0]);
    }
    switch (extra->state) {
    case 0:
        extra->timer = extra->timer + scene->frameDt;
        player = g_levelData->player;
        if (IsPlayerInGadgetRange(player, actor)) {
            extra->carried = player;
            extra->timer = 0.0f;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[0].ids, g_timedEventLogSet.logs[0].values, &g_timedEventLogSet.counts[1]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 4;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
            }
            SwitchAnimChannel(player, 0x10);
            FireActorMovementEvent(player, 8);
            extra->grabPos = player->pos;
            extra->flags |= 4;
            return;
        }
        if (extra->timer >= g_timedEventLogSet.vec.y) {
            extra->timer = 0.0f;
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
        TickGadgetPairState(scene, actor, extra);
        break;
    case 8: {
        PlayerRecord *record = g_levelData->players;
        s32 count = g_levelData->playerCount;
        BOOL near = FALSE;

        for (i = 0; i < count; i++, record++) {
            if (record->field0x16 == 0) {
                f32 dx = record->field0x24->pos.x - actor->pos.x;
                f32 dz = record->field0x24->pos.z - actor->pos.z;

                if (dx * dx + dz * dz < 4.0f) {
                    near = TRUE;
                    break;
                }
            }
        }
        if (!near && g_levelData->player == NULL) {
            SetActorExtraDataShortField0x1C(extra->partner, kGadgetPointTable[extra->tier][extra->pointColumn]);
            extra->state = 7;
            extra->timer = 0.0f;
            ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(extra->partner);
        }
        break;
    }
    case 4:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= g_timedEventLogSet.sums[1]) {
            extra->timer = 0.0f;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values, &g_timedEventLogSet.counts[2]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 5;
            extra->spinAxis = g_unitAxes[0];
            StartStepTracker(&g_timedEventLog, 0);
            extra->flags |= 2;
            extra->sfx = SpawnSfxEmitterActor(0xFE, actor, 40.0f);
        } else {
            Vec target;

            EvaluateEasingCurve(2, extra->timer, g_timedEventLogSet.sums[1]);
            target.x = actor->pos.x;
            target.y = 1.0f + actor->pos.y;
            target.z = actor->pos.z;
            LerpVec3(&extra->carried->pos, &extra->grabPos, &target, 1.0f);
        }
        break;
    case 5:
        UpdateGadgetSpinState(scene, actor, extra);
        break;
    case 6:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= g_timedEventLogSet.sums[3]) {
            extra->state = 7;
        }
        break;
    case 9:
        break;
    case 7:
        if (extra->cooldown > 0.0f) {
            extra->cooldown = extra->cooldown - scene->frameDt;
            return;
        }
        ReplayTimedEventLog(extra, g_timedEventLogSet.ids0, g_timedEventLogSet.values0, &g_timedEventLogSet.counts[0]);
        SetActorExtraDataShortField0x28(extra->child, -1);
        extra->timer = 0.0f;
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

s32 fn_800603A8(void *arg0) {

    void *temp_r4;

    void *temp_r4_2;



    temp_r4 = M2C_FIELD(arg0, void **, 0x10);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFFB);

    temp_r4_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40), void **, 0x74);

    M2C_FIELD(temp_r4_2, u16 *, 0x24) = (u16) (M2C_FIELD(temp_r4_2, u16 *, 0x24) | 4);

    return 0;

}

s32 fn_800603DC(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFBF);

    return 0;

}

/**
 * @note Address: 0x800603FC
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * NonMatching: bge-vs-blt redundant branch condition MWCC quirk
 * (1/37-instruction residual, same class as UpdateHubFollower), accepted
 * as honest.
 *
 * Given `a`'s own +0x74 substruct (`tr`): calls
 * ConfigureActorSubStateEffect(tr->0x44, a, 2, 1.0f), then
 * StartFadeMotion(tr->0x44, 2, NULL), then PlaySfxAtPositionB(0xff,
 * a+0x38, 15.0f). Increments `tr`'s own +0x27 counter byte; sets
 * `tr`'s own +0x26 byte to 8 if the counter is still < 4, else 9. Real
 * caller confirmed (game/ActorEventHandlerCluster_8002DC24.c).
 */
void fn_800603FC(s32 a) {
    u8 *tr = *(void **) ((u8 *) a + 0x74);

    ConfigureActorSubStateEffect(*(void **) (tr + 0x44), (void *) a, 2, 1.0f);
    StartFadeMotion(*(void **) (tr + 0x44), 2, NULL);
    PlaySfxAtPositionB(0xff, (u8 *) a + 0x38, 15.0f);

    tr[0x27] = tr[0x27] + 1;

    if (tr[0x27] < 4) {
        tr[0x26] = 8;
    } else {
        tr[0x26] = 9;
    }
}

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
s32 UpdateGadgetSpinState(Scene *scene, Actor *actor, ActorCode32ExtraData *extra) {
    AlignedMtx44 yawMtx;
    AlignedMtx44 finalMtx;
    AlignedMtx44 axisMtx;
    AlignedMtx44 negMtx;
    AlignedMtx44 posMtx;
    Vec launchDir;
    Vec newPos;

    extra->timer = extra->timer + scene->frameDt;
    if (extra->timer >= g_timedEventLogSet.sums[2]) {
        if (extra->flags & 2) {
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[1].ids, g_timedEventLogSet.logs[1].values,
                                &g_timedEventLogSet.counts[2]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->timer = 0.0f;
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
            reach = CalcProjectileSpeed(2.4f, -0.87266463f, part->unk10);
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
            RotYToMtx44(yawMtx.m, 3.1415927f * (jitter + extra->launchYaw) / 180.0f);
            RotatePoint(&launchDir, &launchDir, yawMtx.m);
            part->dropPoint = launchDir;
            ResetWalkerForLaunch(extra->carried, 0, speed, -0.87266463f);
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
            extra->timer = 0.0f;
            ReplayTimedEventLog(extra, g_timedEventLogSet.logs[2].ids, g_timedEventLogSet.logs[2].values,
                                &g_timedEventLogSet.counts[3]);
            SetActorExtraDataShortField0x28(extra->child, 1);
            extra->state = 6;
            if (extra->sfx != NULL) {
                ReleasePoolNode(g_scene->actorPool, extra->sfx);
                extra->sfx = NULL;
            }
            PlaySfxAtPositionB(0xFF, &actor->pos, 15.0f);
            return 1;
        }
    }
    Mtx44Identity(negMtx.m);
    Mtx44Identity(posMtx.m);
    extra->liftY = 0.5f;
    extra->spin = 10.0f * (1.5707964f * scene->frameDt) + extra->spin;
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
    if (extra->flags & 2) {
        s32 result = StepTimedTracker(&g_timedEventLog, scene->frameDt);

        if (result != 1 && result >= 1 && result < 4) {
            extra->flags &= ~2;
            ResetTrackerConfig(&g_timedEventLog);
        }
    }
    return 0;
}

/**
 * @note Address: 0x80060908
 * @note Size: 0x25C
 * @note Match: 99.8% (fuzzy)
 *
 * Tick of a gadget paired with a partner (see InitActorCode20). Its timer
 * (extra data +0x20) counts up, and by its state byte (+0x26) it moves on
 * when the timer reaches the timed log's vec.z (states 2 and 3) or vec.x
 * (state 1): 2 goes to 1; 1 fades the first effect out, hides the actor,
 * starts the second effect fading in with fn_800603A8 as its callback,
 * shows the partner and plays a sound, going to 3; 3 goes to 0 and returns
 * 1. Otherwise, when the level's player is close on the ground plane (and
 * the level allows it, flags 0x820 clear, with a kind-6 carriable), both
 * effects are configured and faded in, state 8 is entered and 1 returned.
 * Returns 0 otherwise.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * HitActorCode37).
 */
s32 TickGadgetPairState(Scene *scene, Actor *actor, ActorCode32ExtraData *extra) {
    Actor *player;
    BOOL near;

    extra->timer = extra->timer + scene->frameDt;
    switch (extra->state) {
    case 2:
        if (extra->timer >= g_timedEventLogSet.vec.z) {
            extra->timer = 0.0f;
            extra->state = 1;
        }
        break;
    case 1:
        if (extra->timer >= g_timedEventLogSet.vec.x) {
            extra->timer = 0.0f;
            extra->state = 3;
            StartFadeMotion((Actor *) extra->effectA, 1, NULL);
            actor->flags &= ~0x40;
            StartFadeMotion((Actor *) extra->effectB, 2, fn_800603A8);
            extra->flags &= ~4;
            extra->partner->flags |= 0x40;
            extra->state = 3;
            PlaySfxAtPositionB(0xFD, &actor->pos, 15.0f);
        }
        break;
    case 3:
        if (extra->timer >= g_timedEventLogSet.vec.z) {
            extra->timer = 0.0f;
            extra->state = 0;
            return 1;
        }
        break;
    }
    player = g_levelData->player;
    near = IsPlayerInGadgetRange(player, actor);
    if (near) {
        ConfigureActorSubStateEffect(extra->effectA, actor, 2, 0.5f);
        StartFadeMotion((Actor *) extra->effectA, 2, NULL);
        ConfigureActorSubStateEffect(extra->effectB, extra->partner, 2, 0.5f);
        StartFadeMotion((Actor *) extra->effectB, 2, fn_800603A8);
        extra->flags &= ~4;
        extra->state = 8;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80060B64
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Initializes `a->0x74`'s own +0x2c/+0x2e u16 fields to `c`/`d` and +0x34 to
 * `x`. Computes +0x30 as `y`, unless `y - x` is below a threshold
 * (1e-07f), in which case +0x30 becomes `0.5f + x` instead - a
 * minimum-gap clamp between the two float values. Real struct/field names
 * unconfirmed; sole confirmed caller OpSetSubFieldsAndClampGap
 * (game/ActorEventHandlerCluster_8002DC24.c).
 *
 * The `if ((!x) && (!x) && (!x)) { }` guard below (with no body and no side
 * effect) is a confirmed-necessary but semantically-empty register-allocation
 * perturbation for the f0/f3 tie-break between `gap`/`threshold` - removing
 * it regresses the match. This is not a claim that retail's source literally
 * contained this exact triple-redundant condition; plausible explanations for
 * something that touches `x` without changing behavior include a stripped
 * debug/assert macro or a parameter-unused-warning suppression idiom. Treat
 * this file's byte-exact match as accurate for section bytes, not as a
 * verified claim about retail's real source text.
 */
void SetSubFieldsAndClampGap(void *a, s32 c, s32 d, f32 x, f32 y) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    f32 threshold = 1e-07f;
    f32 gap = y - x;
    f32 *xDest = (f32 *) (sub + 0x34);

    *(u16 *) (sub + 0x2c) = c;
    *(u16 *) (sub + 0x2e) = d;
    *xDest = x;
    if ((!x) && (!x) && (!x)) {
    }
    if (gap < threshold) {
        y = 0.5f + x;
    }
    *(f32 *) (sub + 0x30) = y;
}

/**
 * @note Address: 0x80060B94
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Stores a vector into g_timedEventLogSet.vec. Only known caller
 * (OpSetVec3State0xCC) reads its 3 floats from 0xC bytes before another
 * pointer, consistent with caching the tail Vec3 of some other struct.
 */
void SetVec3State0xCC(f32 x, f32 y, f32 z) {
    g_timedEventLogSet.vec.x = x;
    g_timedEventLogSet.vec.y = y;
    g_timedEventLogSet.vec.z = z;
}

/**
 * @note Address: 0x80060BAC
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Stores `index` into the actor extraData's +0x28 byte and forwards row
 * `index`'s first value from kGadgetPointTable (150 or 200) to
 * SetActorExtraDataShortField0x1C for the actor at extraData+0x40.
 */
void SetGadgetPointTier(void *actor, s32 index) {
    u8 *extraData = *(u8 **) ((u8 *) actor + 0x74);

    extraData[0x28] = index;
    SetActorExtraDataShortField0x1C(*(Actor **) (extraData + 0x40), kGadgetPointTable[extraData[0x28]][0]);
}

/**
 * @note Address: 0x80060BEC
 * @note Size: 0x1FC
 * @note Match: 100% (fuzzy)
 *
 * Sets up `actor` with extra data code 0x20 as a pairing with `partner`:
 * a child actor, the actor's position as its home, the partner and the
 * point tier (row 0 of kGadgetPointTable, given to the partner), two effect
 * actors (one for each of the pair, configured with the timed log's
 * vec.z) and a random 0-4. Both actors get flag 0x40; the partner's extra
 * data is pointed at the second effect's data and back at `actor`. Retail
 * reads the extra data's +0x18 pointer (`linked`) before anything here sets
 * it, and stores the extra data pointer into that actor's data at +0xD0.
 * Returns `actor`.
 *
 * NonMatching: byte-identical code; the only difference is the relocation of
 * the int-to-float bias constant (retail's shared lbl_8029DC28 vs this
 * compile's own local copy).
 */
Actor *InitActorCode20(Actor *actor, Actor *partner) {
    ActorCode32ExtraData *extra;
    u8 *linkedExtra;
    GadgetPartnerExtraData *partnerExtra;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_20);
    extra = (ActorCode32ExtraData *) actor->extraData;
    extra->child = AllocChildActorWithShapeRecordBuffer(actor);
    linkedExtra = (u8 *) extra->linked->extraData;
    extra->home = actor->pos;
    extra->partner = partner;
    extra->timer = 0.0f;
    extra->flags = 0;
    extra->state = 7;
    extra->pointColumn = 0;
    extra->tier = 0;
    SetActorExtraDataShortField0x1C(extra->partner, kGadgetPointTable[extra->tier][0]);
    *(ActorCode32ExtraData **) (linkedExtra + 0xD0) = extra;
    actor->unk1B_lo = 1;
    partner->flags |= 0x40;
    extra->launchYaw = 0;
    extra->yawSpread = 0x168;
    extra->minSpeed = 3.0f;
    extra->maxSpeed = 3.5f;
    extra->effectA = AllocActorWithBytes(actor, 0x1B, 2);
    SetActorFlag0x20000000AndClearExtraDataByte0x12(extra->effectA);
    extra->effectB = AllocActorWithBytes(extra->partner, 0x1B, 2);
    SetActorFlag0x20000000AndClearExtraDataByte0x12(extra->effectB);
    ConfigureActorSubStateEffect(extra->effectA, actor, 2, g_timedEventLogSet.vec.z);
    ConfigureActorSubStateEffect(extra->effectB, extra->partner, 2, g_timedEventLogSet.vec.z);
    partnerExtra = (GadgetPartnerExtraData *) partner->extraData;
    partnerExtra->mode = 2;
    partnerExtra->effectData = (u8 *) extra->effectB->extraData + 0x1C;
    partnerExtra->owner = actor;
    extra->cooldown = (f32) (MTRandomSmall() % 5);
    extra->partner->flags |= 0x40;
    actor->flags |= 0x40;
    extra->flags |= 8;
    return actor;
}
