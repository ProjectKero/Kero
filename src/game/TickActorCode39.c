#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode39ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/CompareAndTriggerHeight.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/FindFirstGroundHit.h"
#include "game/FireActorMovementEvent.h"
#include "game/FloatSplitUtil.h"
#include "game/GameState.h"
#include "game/GetAttachPointPositions.h"
#include "game/GroundProbe.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PoolNodeList.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/SteerHeading.h"
#include "game/TickActorCode39.h"

extern u16 kRiderAttachPoints[2];
extern const f32 lbl_8029E7BC;
extern const f32 lbl_8029E7C4;
extern const f32 lbl_8029E7C8;
extern const f32 lbl_8029E7CC;
extern const f32 lbl_8029E7D0;
extern const f32 lbl_8029E7D4;
extern const f32 lbl_8029E7D8;
extern const f32 lbl_8029E7DC;
extern const f32 lbl_8029E7E0;
extern const f32 lbl_8029E7E4;
extern const f32 lbl_8029E7E8;
extern const f32 lbl_8029E7EC;
extern const f32 lbl_8029E7F0;

static s32 StepActorCode39Carry(ActorTick *tick, Actor *actor, ActorCode39ExtraData *state);
static s32 StepActorCode39Throw(ActorTick *tick, Actor *actor, ActorCode39ExtraData *state);

/**
 * @note Address: 0x8008CB1C
 * @note Size: 0xB80
 * @note Match: 96.49% (fuzzy)
 *
 * The tick of ACTOR_CODE_39, the controller of a creature that picks the
 * player up. State 0 waits for the player to come within 1.2 units in front
 * of it in the pose of a fall (0x11 or 0x13) and takes it: the creature goes
 * to state 1 (turning to it) when the player is facing the way it faces, and
 * otherwise straight to 3, its carry (StepActorCode39Carry). State 1 turns to
 * the player for 0.4 seconds, then 3. State 4 walks the carried player to
 * `target` and, when it is there, lets the sound of its steps go and goes to
 * 6, putting it down (StepActorCode39Throw); 8 and 9 end the cycle: the
 * creature is put back at `home` and starts again. In the states that move
 * it (all but 0 and 3) the root motion of its animation walks it forward, and
 * any actor in `holders` the player is near gets CompareAndTriggerHeight. The
 * player is held at the creature's attach point 0 (states 3, 4 and 6) or 1
 * (5 and 7, with the player turning to face where the creature faces).
 *
 * NonMatching: register numbering and the order of the paired-single loads.
 */
void TickActorCode39(ActorTick *tick, Actor *actor) {
    ActorCode39ExtraData *state = actor->extraData;
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    RenderSlotExtraData *ownerExtra = owner->extraData;
    s32 i;

    if (state->flags & 1) {
        GroundProbe probe;
        f32 y;

        probe.pos.x = owner->pos.x;
        probe.pos.y = owner->pos.y;
        probe.pos.z = owner->pos.z;
        switch (FindFirstGroundHit(&probe)) {
        case 1:
            y = probe.floorY;
            break;
        case 2:
            y = probe.ceilY;
            break;
        case 3:
            y = probe.ceilY;
            break;
        case 0:
        default:
            y = kSpawnChildTimerZero;
            break;
        }
        state->home.y = y;
        state->target.y = y;
        state->groundY = y;
        owner->pos.y = y;
        state->flags &= ~1;
    }
    owner->flags &= 0xDFFFFFBF;
    switch (state->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL) {
            BOOL near;

            if (g_levelData->flags & 0x820) {
                near = FALSE;
            } else {
                Vec ahead;
                f32 dx;
                f32 dz;
                u8 pose;

                ScaleAddVec(&ahead, &state->owner->rot[2], lbl_8029E7C4, &state->owner->pos);
                dx = player->pos.x - ahead.x;
                dz = player->pos.z - ahead.z;
                if (dz * dz + dx * dx < lbl_8029E7C8 && ((pose = ((RenderSlotExtraData *) player->extraData)->pose) == 0x13 || pose == 0x11)) {
                    near = TRUE;
                } else {
                    near = FALSE;
                }
            }
            if (near) {
                state->rider = player;
                if (DotVec(&player->rot[2], &state->owner->rot[2]) > kSpawnChildTimerZero) {
                    state->timer = kSpawnChildTimerZero;
                    state->state = 1;
                } else {
                    SwitchAnimChannel(state->owner, 3);
                    state->timer = kSpawnChildTimerZero;
                    state->state = 3;
                }
                if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 1);
                }
                PlaySfxAtPositionB(0x128, &state->owner->pos, lbl_8029E7CC);
            }
        }
        break;
    }
    case 1: {
        Actor *body = state->owner;
        Vec dir;
        Vec heading;

        state->timer = state->timer + tick->dt;
        if (state->timer >= lbl_8029E7D0) {
            SwitchAnimChannel(state->owner, 3);
            state->timer = kSpawnChildTimerZero;
            state->state = 3;
        } else {
            SubVecXZ(&dir, &state->rider->pos, &body->pos);
            NormalizeVec3(&dir);
            SteerHeadingToward(&heading, body, &dir, tick->dt);
            FaceBasisAlong(body->rot, &heading);
        }
        break;
    }
    case 3:
        StepActorCode39Carry(tick, actor, state);
        break;
    case 4: {
        Actor *body = state->owner;
        RenderSlotExtraData *bodyExtra;
        Vec dir;
        Vec heading;
        f32 dx;
        f32 dz;

        dx = state->target.x - body->pos.x;
        dz = state->target.z - body->pos.z;
        bodyExtra = body->extraData;
        if (dz * dz + dx * dx <= lbl_8029E7D4) {
            bodyExtra->pendingAnim = 4;
        }
        ComputeNormalizedDelta(&dir, &body->pos, &state->target);
        SteerHeadingToward(&heading, body, &dir, tick->dt);
        FaceBasisAlong(body->rot, &heading);
        if (bodyExtra->animIndex == 4) {
            if (state->sfxEmitter != NULL) {
                ReleasePoolNode(g_scene->actorPool, state->sfxEmitter);
                state->sfxEmitter = NULL;
            }
            if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 8);
            }
            state->timer = kSpawnChildTimerZero;
            state->state = 6;
        }
        break;
    }
    case 6:
        StepActorCode39Throw(tick, actor, state);
        break;
    case 8:
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 10);
        }
        state->timer = kSpawnChildTimerZero;
        state->state = 9;
        break;
    case 9: {
        RenderSlotExtraData *bodyExtra = state->owner->extraData;
        Vec heading;

        bodyExtra->flags &= 0xBFFFFFFF;
        bodyExtra->pendingAnim = -1;
        state->owner->pos = state->home;
        SwitchAnimChannel(state->owner, 0);
        FaceBasisAlong(state->owner->rot, &state->homeForward);
        state->flags = 0;
        state->flags |= 1;
        state->timer = kSpawnChildTimerZero;
        state->state = 0;
        break;
    }
    }
    if (state->state != 0 && state->state != 3 && fabsf(ownerExtra->rootDelta.y) > kSteerEpsilon) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y, &owner->pos);
        if (rider != NULL) {
            for (i = 0; i < state->holderCount; i++) {
                Actor *holder = state->holders[i];

                if (holder != NULL && IsActorCounterByte0x1EZero(holder)) {
                    Vec gap;

                    f32 reach = holder->extentMax.z * holder->scale.x;

                    SubVecXZ(&gap, &rider->pos, &holder->pos);
                    if (ComputeXZDistance(&gap.x) < lbl_8029E7D8 + reach) {
                        CompareAndTriggerHeight(holder, rider, &holder->pos);
                    }
                }
            }
        }
        if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
            f32 clock = state->eventClock + tick->dt;
            f32 whole;

            SplitFloatToFloat(&whole, clock);
            if (whole > state->eventClock) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 6, (s32) whole);
            }
            state->eventClock = clock;
        }
    }
    if (rider != NULL && (state->flags & 2)) {
        Vec attach;
        Vec heading;

        switch (state->state) {
        case 3:
        case 4:
        case 6:
            GetAttachPointPositions(state->owner, 1, &kRiderAttachPoints[0], &attach, FALSE);
            rider->pos = attach;
            break;
        case 5:
        case 7:
            GetAttachPointPositions(((ActorCode39ExtraData *) actor->extraData)->owner, 1,
                                    &kRiderAttachPoints[1], &attach, FALSE);
            attach.y += lbl_8029E7BC;
            rider->pos = attach;
            SteerHeadingToward(&heading, rider, &state->owner->rot[2], tick->dt);
            FaceBasisAlong(rider->rot, &heading);
            break;
        }
    }
    AdvanceAnimTimerAndEvaluate(owner, tick->dt);
    ownerExtra->unkEC = owner->pos;
}

/**
 * @note Address: 0x8008D8B4
 * @note Size: 0x48C
 * @note Match: 98.81% (fuzzy)
 *
 * State 3 of ACTOR_CODE_39, the carry: the creature faces the rider until
 * its animation reaches tick 0x2C0 and then picks it up (carrying flag; both
 * players are frozen with flag 0x40, the rider's animation reset, events 3 and
 * 0xB run and a sound plays). Once carrying it turns toward `target`, before
 * that toward the rider. Walks on by its root motion and, when its animation
 * has come to 2, ends the carry: state 4 and the sound of its steps. Returns 1
 * when it ended.
 *
 * NonMatching: register numbering and the scheduling of the paired-single
 * loads.
 */
static s32 StepActorCode39Carry(ActorTick *tick, Actor *actor, ActorCode39ExtraData *state) {
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    RenderSlotExtraData *ownerExtra = owner->extraData;
    Vec dir;
    Vec heading;

    state->timer = state->timer + tick->dt;
    state->stride = lbl_8029E7EC;
    if (ownerExtra->animTime >= 0x2C0 && !(state->flags & 2)) {
        Actor *player;
        Actor *partner;

        ownerExtra->pendingAnim = 2;
        state->flags |= 2;
        SwitchAnimChannel(rider, 0);
        FireActorMovementEvent(rider, 8);
        player = g_levelData->player;
        partner = g_levelData->partner;
        if (player != NULL) {
            player->flags |= 0x40;
        }
        if (g_levelData->pendingEvent != -1) {
            partner->flags |= 0x40;
        }
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 3);
        }
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 0xB);
        }
        PlaySfxAtPositionB(0x120, &state->owner->pos, lbl_8029E7CC);
    }
    if (state->flags & 2) {
        SubVecXZ(&dir, &state->target, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, tick->dt);
    } else {
        SubVecXZ(&dir, &rider->pos, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, tick->dt);
    }
    FaceBasisAlong(owner->rot, &heading);
    if (fabsf(ownerExtra->rootDelta.y) > kSteerEpsilon) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y * state->stride, &owner->pos);
    }
    if (ownerExtra->animIndex == 2) {
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 4);
        }
        ownerExtra->flags &= 0xBFFFFFFF;
        state->timer = kSpawnChildTimerZero;
        state->state = 4;
        state->sfxEmitter = SpawnSfxEmitterActor(0x121, state->owner, lbl_8029E7F0);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008D69C
 * @note Size: 0x218
 * @note Match: 98.58% (fuzzy)
 *
 * State 6 of ACTOR_CODE_39, the creature putting the player down: keeps the
 * creature's state flag 0x40000000 set; once the creature sets 0x80000000,
 * ends the state (state 8, cleared value at +0x4C). At tick 0x1D7 of the
 * creature's timer it runs the creature's event 0xB and plays a sound
 * (once). At tick 0x2FC, if it is carrying an actor (flag 2), it gives that
 * actor the creature's basis, keeps the creature's drop point, hands the
 * level's two actors their flag (0x40 cleared), lets go of it, runs the
 * creature's event 9 and plays another sound. Returns 0.
 *
 * NonMatching: register numbering only (the level data pointer and the two
 * level actors).
 */
static s32 StepActorCode39Throw(ActorTick *tick, Actor *actor, ActorCode39ExtraData *state) {
    Actor *child = state->rider;
    RenderSlotExtraData *ownerExtra = state->owner->extraData;
    Actor *owner;
    Actor *player;
    Actor *partner;
    CarriedPart *part;

    ownerExtra->flags |= 0x40000000;
    if (ownerExtra->flags & 0x80000000) {
        state->timer = kSpawnChildTimerZero;
        state->state = 8;
        return 1;
    }
    if (ownerExtra->animTime >= 0x1D7 && !(state->flags & 4)) {
        owner = state->owner;
        if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 0xB);
        }
        state->flags |= 4;
        PlaySfxAtPositionB(0x128, &state->owner->pos, lbl_8029E7CC);
    }
    if (ownerExtra->animTime >= 0x2FC && (state->flags & 2)) {
        owner = state->owner;
        part = ((CarriedExtraData0x110 *) child->extraData)->part;
        part->dropPoint = owner->rot[2];
        child->rot[0] = state->owner->rot[0];
        child->rot[1] = state->owner->rot[1];
        child->rot[2] = state->owner->rot[2];
        player = g_levelData->player;
        partner = g_levelData->partner;
        if (player != NULL) {
            player->flags &= ~0x40;
        }
        if (g_levelData->pendingEvent != -1) {
            partner->flags &= ~0x40;
        }
        ResetWalkerForLaunch(child, 0, lbl_8029E7DC, lbl_8029E7E0);
        state->rider = NULL;
        ((CarriedExtraData0x110 *) child->extraData)->part->angle = lbl_8029E7E4;
        state->flags &= ~2;
        ownerExtra->flags |= 0x40000000;
        owner = state->owner;
        if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 9);
        }
        PlaySfxAtPositionB(0x122, &state->owner->pos, lbl_8029E7E8);
    }
    return 0;
}
