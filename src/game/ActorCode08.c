#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SharedConstants.h"
#include "game/AllocActor.h"
#include "game/InitActorSubStateType3.h"
#include "game/SpawnActorCode08Emitter.h"
#include "game/AreEmitterTasksIdle.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/AllocParticleTask.h"
#include "m2c_macros.h"
#include <dolphin/mtx.h>
#include "game/ActorCode08ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/FastSqrt.h"
#include "game/AppendMotionFrame.h"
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
#include "game/SinCosPoly.h"
#include "game/TickActorCode08.h"
#include "game/BindActorEventRecord.h"
#include "game/ActorCode.h"
#include "game/ActorType8SequenceExtraData.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/DolphinRuntimeState.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/FlagAncestorGroups.h"
#include "game/InitActorCode08.h"
#include "game/ActorCounterByte0x1D_2.h"
#include "game/SetActorSubStateAnglesAt0x44.h"
#include "game/SetProjectileVelocity.h"







static void ThrowPlayerFromGadget(Scene *scene, Actor *actor, ActorCode08State *sub);











/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets actor's extra-data buffer's own +0x44/+0x48/+0x4C fields to
 * `pitchDeg*0.017453292f`, `value`, and `yawDeg*0.017453292f` respectively.
 */
void SetActorSubStateAnglesAt0x44(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = ctx->extraData;

    *(f32 *) ((u8 *) sub + 0x44) = 0.017453292f * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x48) = value;
    *(f32 *) ((u8 *) sub + 0x4C) = 0.017453292f * yawDeg;
}

/**
 * @note Address: 0x80041B28
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets actor's extra-data buffer's own +0x3C field to `horizontalSpeed`
 * and +0x40 to `-verticalSpeed * 0.017453292f`.
 */
void SetProjectileVelocity(Actor *actor, f32 horizontalSpeed, f32 verticalSpeed) {
    f32 scaledVerticalSpeed = 0.017453292f * -verticalSpeed;
    void *extraData = actor->extraData;

    *(f32 *) ((u8 *) extraData + 0x3C) = horizontalSpeed;
    *(f32 *) ((u8 *) extraData + 0x40) = scaledVerticalSpeed;
}

/**
 * @note Address: 0x80041B44
 * @note Size: 0x120
 * @note Match: 100% (fuzzy)
 *
 * Creates the actor SpawnPositionedEmitter makes from `a` at (0, 1, 0), clears its
 * 0x20000040 flags and sets 0x100000, gives it a type 5 actor whose two
 * scale words (+0x68, +0x6C) are the tasks AllocParticleTask makes for kinds 0
 * (size 0x20) and 1 (size 0x40) from the actor's position, marks that
 * actor the same way, and installs PauseEmitterTasks and AreEmitterTasksIdle as the first
 * actor's sub-state callbacks with `value`. Returns the first actor.
 */
#pragma opt_common_subs off

Actor *SpawnActorCode08Emitter(Actor *a, f32 value) {
    f32 zero = 0.0f;
    Actor *actor = SpawnPositionedEmitter(a, zero, 1.0f, 0.0f);
    Actor *shadow;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->flags |= ACTOR_FLAG_DYNAMIC;
    shadow = AllocActor(5, (u32) actor, -1);
    *(s32 *) ((u8 *) shadow + 0x68) = (s32) AllocParticleTask(shadow, 0, 0x20, &actor->pos, actor);
    *(s32 *) ((u8 *) shadow + 0x6C) = (s32) AllocParticleTask(shadow, 1, 0x40, &actor->pos, actor);
    shadow->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    shadow->flags |= ACTOR_FLAG_DYNAMIC;
    InitActorSubStateType3(actor, value, PauseEmitterTasks, AreEmitterTasksIdle);
    return actor;
}

#pragma opt_common_subs reset

/**
 * @note Address: 0x80041C40
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Reads arg0+0x8's own 2 sibling fields (+0x68/+0x6C), summing each
 * one's own +0x38 s32 field. Returns 1 if arg0+0x8 is NULL or the
 * summed total is 0, else 0. Real struct/field names unconfirmed, no
 * caller found yet.
 */
s32 AreEmitterTasksIdle(void *arg0) {
    void *ptr;
    void *a;
    void *b;
    s32 total;

    ptr = *(void **) ((u8 *) arg0 + 8);
    total = 0;
    if (ptr == NULL) {
        return 1;
    }
    a = *(void **) ((u8 *) ptr + 0x68);
    if (a != NULL) {
        total = *(s32 *) ((u8 *) a + 0x38);
    }
    b = *(void **) ((u8 *) ptr + 0x6C);
    if (b != NULL) {
        total += *(s32 *) ((u8 *) b + 0x38);
    }
    return !total;
}

/**
 * @note Address: 0x80041C88
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Reads arg0+0x8's own 2 sibling fields (+0x68 and +0x6C) and sets bit 0x4 of
 * each one's own +0x18 u16 field when non-NULL. Real struct/field names
 * unconfirmed.
 */
s32 PauseEmitterTasks(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r4 = M2C_FIELD(temp_r3, void **, 0x68);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r4, u16 *, 0x18) | 4);
    }
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x6C);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0x18) | 4);
    }
    return 0;
}

/**
 * @note Address: 0x80041CD4
 * @note Size: 0x5BC
 *
 * Tick callback of a code 8 actor, a gadget that grabs the level player, plays
 * a scripted sequence and throws it. While `busy` is set nothing runs.
 * Phase 0 waits for a standing (pose 6) player within 3.0f of the
 * gadget on the ground and takes it (pose 8, `grabbed`, script event 1). Phase 1
 * logs the first part of the sequence on the `log` actor and plays a sound
 * (event 2, phase 2); 2, 3 and 4 count 2.0f, 1.0f and
 * 0.0f seconds, each ending with the next script event; 5 throws the
 * player (ThrowPlayerFromGadget, which goes to phase 6); 6 counts out
 * 0.0f and logs the end of the sequence (phase 7); 7 and 8 and 9 wait
 * for the player to be gone or away again (phases 9 and 0), 7 with event 7. Whenever
 * `grabbed` is set the player is kept in pose 8. Returns 0.
 *
 * NonMatching: register numbering only.
 */
s32 TickActorCode08(Scene *scene, Actor *actor) {
    ActorCode08ExtraData *extra = actor->extraData;
    ActorCode08State *sub = &extra->state;

    if (sub->busy == 0) {
        switch (sub->phase) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6) {
                    if (IsLevelPlayerFlatNear(actor, 3.0f)) {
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

            ResetMotionPlayback(log);
            AppendMotionFrame(log, sub->ids[0], 2.0f, 0);
            AppendMotionFrame(log, sub->ids[1], 0.46666667f, 0);
            AppendMotionFrame(log, sub->ids[1], 0.06666667f, 0);
            AppendMotionFrame(log, sub->ids[3], 0.06666667f, 0);
            AppendMotionFrame(log, sub->ids[2], 0.26666668f, 0);
            AppendMotionFrame(log, sub->ids[2], 0.13333334f, 0);
            AppendMotionFrame(log, sub->ids[1], 0.0f, 0);
            SetActorExtraDataShortField0x28(log, 1);
            sub->timer = 3.0f;
            sub->phase = 2;
            PlaySfxAtPositionB(0xF8, &actor->pos, 20.0f);
            BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 2);
            break;
        }
        case 2:
            sub->timer = sub->timer - scene->frameDt;
            if (!(sub->timer > 2.0f)) {
                sub->phase = 3;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 3);
            }
            break;
        case 3:
            sub->timer = sub->timer - scene->frameDt;
            if (!(sub->timer > 1.0f)) {
                sub->phase = 4;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 4);
            }
            break;
        case 4:
            sub->timer = sub->timer - scene->frameDt;
            if (!(sub->timer > 0.0f)) {
                sub->phase = 5;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 5);
            }
            break;
        case 5:
            ThrowPlayerFromGadget(scene, actor, sub);
            break;
        case 6: {
            Actor *log = sub->log;

            sub->timer = sub->timer - scene->frameDt;
            if (!(sub->timer > 0.0f)) {
                ResetMotionPlayback(log);
                AppendMotionFrame(log, sub->ids[0], 0.5f, 0);
                AppendMotionFrame(log, sub->ids[4], 0.8333333f, 0);
                AppendMotionFrame(log, sub->ids[5], 0.6666667f, 0);
                SetActorExtraDataShortField0x28(log, -1);
                sub->phase = 7;
            }
            break;
        }
        case 7:
            if (g_levelData->player == NULL) {
                sub->phase = 9;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 7);
            } else if (!IsLevelPlayerFlatNear(actor, 3.0f)) {
                sub->phase = 9;
                BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 7);
            }
            break;
        case 8:
            if (g_levelData->player == NULL) {
                sub->phase = 0;
            } else if (!IsLevelPlayerNear(actor, 0.8f, 0.3f)) {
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
 * Phase 5 of the gadget: the throw. The phase becomes 6 with 0.46666667f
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
static void ThrowPlayerFromGadget(Scene *scene, Actor *actor, ActorCode08State *sub) {
    Actor *log = sub->log;
    Actor *player = g_levelData->player;
    MotionSweep *part;
    f32 dx;
    f32 dz;
    f32 cosTurn;
    f32 sinTurn;
    f32 speedKick;
    f32 angleKick;

    sub->phase = 6;
    sub->timer = 0.46666667f;
    ResetMotionPlayback(log);
    AppendMotionFrame(log, sub->ids[1], 0.06666667f, 0);
    AppendMotionFrame(log, sub->ids[0], 0.06666667f, 0);
    AppendMotionFrame(log, sub->ids[3], 0.13333334f, 0);
    AppendMotionFrame(log, sub->ids[1], 0.2f, 0);
    AppendMotionFrame(log, sub->ids[0], 0.0f, 0);
    SetActorExtraDataShortField0x28(log, 1);
    PlaySfxAtPositionB(0xF9, &actor->pos, 20.0f);
    dx = player->pos.x - actor->pos.x;
    part = ((RenderSlotExtraData *) player->extraData)->sweep;
    dz = player->pos.z - actor->pos.z;
    if (0.0f == dx && 0.0f == dz) {
        dz = 0.0f;
        dx = 1.0f;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx = dx * inv;
        dz = dz * inv;
    }
    SinCosPoly(&sinTurn, &cosTurn, RANDOM_SPREAD(sub->spreadDir));
    part->anchor.x = dx * cosTurn - dz * sinTurn;
    part->anchor.y = 0.0f;
    part->anchor.z = dz * cosTurn + dx * sinTurn;
    speedKick = RANDOM_SPREAD(sub->spreadSpeed);
    angleKick = RANDOM_SPREAD(sub->spreadAngle);
    SetCurrentSlotFlag0x92();
    ResetWalkerForLaunch(player, 0, sub->launchSpeed + speedKick, sub->launchAngle + angleKick);
    sub->grabbed = 0;
    BindActorEventRecord(g_scene->eventRecords, sub->eventCode, actor, (void *) 6);
}

/**
 * @note Address: 0x80042558
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002B998.c.
 */
void DecrementActorCounterByte0x1D_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x8004256C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_2 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002B998.c.
 */
void IncrementActorCounterByte0x1D_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/**
 * @note Address: 0x80042580
 * @note Size: 0x180
 * @note Match: 100% (fuzzy)
 *
 * Sets up a type 8 sequence on `actor`: marks it (flag 0x100000 set, 0x60000040
 * cleared, low six bits of byte 0x1B cleared, FlagAncestorGroups with mask 4), gives it extra data with a child actor and the shape indices of the
 * six actors whose render slot ids `slotIds` lists, keeps `c`, starts its
 * timers, and queues history entries on the child for the first, fifth and
 * sixth of them. Returns `actor`.
 */
Actor *InitActorCode08(Actor *actor, s32 *slotIds, s32 c) {
    ActorType8SequenceExtraData *extra;
    Actor *child;

    actor->flags = (actor->flags & ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) | ACTOR_FLAG_DYNAMIC;
    actor->unk1B_lo = 0;
    FlagAncestorGroups(actor, 4);
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_08);
    child = AllocChildActorWithShapeRecordBuffer(actor);
    extra = (ActorType8SequenceExtraData *) actor->extraData;
    extra->unk1C = 0;
    extra->child = child;
    extra->slots[0] = (g_actorTable[slotIds[0] - 1])->param2;
    extra->slots[1] = (g_actorTable[slotIds[1] - 1])->param2;
    extra->slots[2] = (g_actorTable[slotIds[2] - 1])->param2;
    extra->slots[3] = (g_actorTable[slotIds[3] - 1])->param2;
    extra->slots[4] = (g_actorTable[slotIds[4] - 1])->param2;
    extra->slots[5] = (g_actorTable[slotIds[5] - 1])->param2;
    extra->unk38 = c;
    extra->unk3C = 3.0f;
    extra->unk40 = -0.8f;
    extra->unk44 = 0.0f;
    extra->unk48 = 0.0f;
    extra->unk4C = 0.0f;
    ResetMotionPlayback(child);
    AppendMotionFrame(child, extra->slots[0], 0.5f, 0);
    AppendMotionFrame(child, extra->slots[4], 0.8333333f, 0);
    AppendMotionFrame(child, extra->slots[5], 0.6666667f, 0);
    SetActorExtraDataShortField0x28(child, -1);
    return actor;
}
