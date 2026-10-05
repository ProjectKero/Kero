#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTimedSequenceExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/PsVec.h"
#include "game/TransformPoint.h"
#include "game/TickTimedSequence.h"
#include "game/AppendMotionFrame.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/StartTimedSequence.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendActorCode40Record.h"
#include "game/SalamanderExtraData.h"
#include "game/ActorStateContext.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/HitComboTarget.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/FindFirstGroundHit.h"
#include "game/SetMovementPose.h"
#include "game/FloatSplitUtil.h"
#include "game/GameState.h"
#include "game/GetAttachPointPositions.h"
#include "game/GroundProbe.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PoolNodeList.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/SteerHeading.h"
#include "game/TickSalamander.h"
#include "game/AppendToFieldArray.h"
#include "game/AllocActor.h"
#include "game/InitActorCode40.h"
#include "game/SetSlotVec3Field.h"
#include "game/SpawnSalamanderController.h"

extern u16 kRiderAttachPoints[2];

static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state);

static s32 StepSalamanderThrow(Scene *scene, Actor *actor, SalamanderExtraData *state);

/**
 * @note Address: 0x8008C6C8
 * @note Size: 0x1C8
 * @note Match: 97.40% (fuzzy)
 *
 * Tick of the timed sequence StartTimedSequence starts: counts its timer up and
 * moves on to the next entry each time the timer passes that entry's end time
 * (the time byte scaled); once the last entry is over it flags the actor
 * (0x20000040). Otherwise blends the entry's color with the next one by how
 * far the timer is between their times, and keeps the actor on its parent
 * (position and basis rows) as StartTimedSequence does.
 *
 * NonMatching: register numbering and where the index is re-read, plus the
 * int-to-float bias constants (retail's shared @228/@230 vs
 * this compile's own copies).
 */
void TickTimedSequence(Scene *scene, Actor *actor) {
    ActorTimedSequenceExtraData *extra = (ActorTimedSequenceExtraData *) actor->extraData;
    AlignedMtx44 mtx;
    s32 i;

    extra->timer = extra->timer + scene->frameDt;
    while (extra->timer >= 0.033333335f * (f32) extra->times[extra->index + 1]) {
        extra->index++;
        if (extra->index >= extra->count) {
            actor->flags |= ACTOR_FLAG_DISABLED | 0x40;
            return;
        }
    }
    i = extra->index;
    LerpColor(&extra->color, &extra->colors[i], &extra->colors[i + 1],
              (extra->timer - 0.033333335f * (f32) extra->times[i]) / (0.033333335f * (f32) (extra->times[i + 1] - extra->times[i])));
    if (extra->parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
    }
}

/**
 * @note Address: 0x8008C890
 * @note Size: 0x1B8
 * @note Match: 100% (fuzzy)
 *
 * Starts the timed sequence of `actor`: clears its flags 0x20000040, ties
 * it to `parent` with `offset` relative to it (and puts it there, with
 * `parent`'s three basis rows, when there is a parent), then restarts the
 * sequence actor and queues one history entry on it per item: the item's
 * shape index shown for the time between two neighbouring time bytes,
 * scaled. Real struct names are unconfirmed.
 *
 * NonMatching: byte-identical code; the only difference is the relocation
 * of the int-to-float bias constant (retail's shared @228 vs this
 * compile's own local copy).
 */
void StartTimedSequence(Actor *actor, Actor *parent, Vec *offset) {
    ActorTimedSequenceExtraData *extra;
    AlignedMtx44 mtx;
    f32 scale;
    s32 i;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra = (ActorTimedSequenceExtraData *) actor->extraData;
    extra->parent = parent;
    extra->index = 0;
    extra->timer = 0.0f;
    extra->parent = parent;
    extra->offset = *offset;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
    }
    ResetMotionPlayback(extra->sequence);
    scale = 0.033333335f;
    for (i = 0; i < extra->count; i++) {
        AppendMotionFrame(extra->sequence, extra->items[i]->param2, scale * (f32) extra->times[i + 1] - scale * (f32) extra->times[i],
                                0);
    }
    SetActorExtraDataShortField0x28(extra->sequence, 1);
}

/**
 * @note Address: 0x8008CA48
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Appends a per-slot record into `a`'s own extraData substruct (index
 * from a running u8 counter at extraData+0x20, incremented at the
 * end): stores `b` at `extraData + idx*4 + 0x24`, `c` at
 * `extraData + idx + 0x64`, `d` at `extraData + idx*4 + 0x44`. If the
 * index is nonzero, immediately overwrites that same +0x64 byte with
 * `c + (extraData + idx)->0x63` instead, and additionally stores `c`
 * (unadjusted) at `extraData + idx + 0x65` - confirmed via ground-truth
 * disasm. Was previously unclaimed, address-contiguous right before
 * this file's own function; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c's OpAppendActorCode40Record). Real
 * struct/field names unconfirmed - kept as raw offsets.
 */
void AppendActorCode40Record(s32 a, s32 b, s32 c, s32 d) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);

    ((s32 *) (extraData + 0x24))[extraData[0x20]] = b;
    extraData[extraData[0x20] + 0x64] = (u8) c;
    ((s32 *) (extraData + 0x44))[extraData[0x20]] = d;

    if (extraData[0x20] != 0) {
        extraData[extraData[0x20] + 0x64] = (u8) (c + extraData[extraData[0x20] + 0x63]);
        extraData[extraData[0x20] + 0x65] = (u8) c;
    }

    extraData[0x20] = extraData[0x20] + 1;
}

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(arg0, ACTOR_CODE_40), then ORs bits 0x20000040 into arg0's
 * own +0x10 flags word, sets its draw kind (the low 6 bits of +0x1B) to 2, calls AllocChildActorWithShapeRecordBuffer(arg0) and
 * caches its result into arg0's own +0x74 substruct's own +0x84
 * field, and returns arg0. Real struct/field names and function name
 * unconfirmed; no caller found yet.
 *
 * AllocChildActorWithShapeRecordBuffer's own real single-argument
 * signature is now confirmed (its own doc comment): its body never
 * reads an incoming r4. Retail's own disasm at this call site sets
 * r4=2 anyway (a coincidental reuse of the +0x1B bitfield merge's own
 * literal 2, dead at the call, not a real 2nd argument) - written here
 * with the real 1-arg signature, letting that already-live r4 value
 * simply sit there unread exactly as retail does, rather than
 * re-deriving it as a fake explicit argument (previously a locally
 * re-declared 2-arg extern, from before the callee's own body was
 * decompiled - re-tested against the real 1-arg signature and
 * confirmed the closer match: 7/30 word diffs vs. 14/30 keeping the
 * fake 2nd argument).
 */
Actor *InitActorCode40(Actor *node) {
    void *sub;

    InitCtxSubtypeAndAllocExtraData(node, ACTOR_CODE_40);
    sub = node->extraData;
    node->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    node->drawKind = 2;
    *(s32 *) ((u8 *) sub + 0x84) = (s32) AllocChildActorWithShapeRecordBuffer(node);
    return node;
}

/* Holds the carried player at the creature's attach point: point 0 in
 * states 3, 4 and 6; point 1, a little higher, in 5 and 7, turning the
 * player toward where the creature faces. */
static void HoldRider(Scene *scene, Actor *actor, SalamanderExtraData *state, Actor *rider) {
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
        GetAttachPointPositions(((SalamanderExtraData *) actor->extraData)->owner, 1,
                                &kRiderAttachPoints[1], &attach, FALSE);
        attach.y += 0.1f;
        rider->pos = attach;
        SteerHeadingToward(&heading, rider, &state->owner->rot[2], scene->frameDt);
        FaceBasisAlong(rider->rot, &heading);
        break;
    }
}

/* Whether the creature's animation moved it this frame. */
static BOOL HasRootMotion(RenderSlotExtraData *extra) {
    return fabsf(extra->rootDelta.y) > 1e-07f;
}

/**
 * @note Address: 0x8008CB1C
 * @note Size: 0xB80
 * @note Match: 96.65% (fuzzy)
 *
 * The tick of a Salamander (actor code 0x39, Bottle Cap #24), the controller of a creature that picks the
 * player up. State 0 waits for the player to come within 1.2 units in front
 * of it in the pose of a fall (0x11 or 0x13) and takes it: the creature goes
 * to state 1 (turning to it) when the player is facing the way it faces, and
 * otherwise straight to 3, its carry (StepSalamanderCarry). State 1 turns to
 * the player for 0.4 seconds, then 3. State 4 walks the carried player to
 * `target` and, when it is there, lets the sound of its steps go and goes to
 * 6, putting it down (StepSalamanderThrow); 8 and 9 end the cycle: the
 * creature is put back at `home` and starts again. In the states that move
 * it (all but 0 and 3) the root motion of its animation walks it forward, and
 * any actor in `holders` the player is near gets HitComboTarget. The
 * player is held at the creature's attach point 0 (states 3, 4 and 6) or 1
 * (5 and 7, with the player turning to face where the creature faces).
 *
 * NonMatching: register numbering and the order of the paired-single loads.
 */
void TickSalamander(Scene *scene, Actor *actor) {
    SalamanderExtraData *state = actor->extraData;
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
            y = 0.0f;
            break;
        }
        state->home.y = y;
        state->target.y = y;
        state->groundY = y;
        owner->pos.y = y;
        state->flags &= ~1;
    }
    owner->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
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

                ScaleAddVec(&ahead, &state->owner->rot[2], 1.2f, &state->owner->pos);
                dz = player->pos.z - ahead.z;
                dx = player->pos.x - ahead.x;
                if (dz * dz + dx * dx < 1.44f && ((pose = ((RenderSlotExtraData *) player->extraData)->pose) == 0x13 || pose == 0x11)) {
                    near = TRUE;
                } else {
                    near = FALSE;
                }
            }
            if (near) {
                state->rider = player;
                if (DotVec(&player->rot[2], &state->owner->rot[2]) > 0.0f) {
                    state->timer = 0.0f;
                    state->state = 1;
                } else {
                    SwitchAnimChannel(state->owner, 3);
                    state->timer = 0.0f;
                    state->state = 3;
                }
                if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 1);
                }
                PlaySfxAtPositionB(0x128, &state->owner->pos, 40.0f);
            }
        }
        break;
    }
    case 1: {
        Actor *body = state->owner;
        Vec dir;
        Vec heading;

        state->timer = state->timer + scene->frameDt;
        if (state->timer >= 0.4f) {
            SwitchAnimChannel(state->owner, 3);
            state->timer = 0.0f;
            state->state = 3;
        } else {
            SubVecXZ(&dir, &state->rider->pos, &body->pos);
            NormalizeVec3(&dir);
            SteerHeadingToward(&heading, body, &dir, scene->frameDt);
            FaceBasisAlong(body->rot, &heading);
        }
        break;
    }
    case 3:
        StepSalamanderCarry(scene, actor, state);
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
        if (dz * dz + dx * dx <= 2.4837759f) {
            bodyExtra->pendingAnim = 4;
        }
        ComputeNormalizedDelta(&dir, &body->pos, &state->target);
        SteerHeadingToward(&heading, body, &dir, scene->frameDt);
        FaceBasisAlong(body->rot, &heading);
        if (bodyExtra->animIndex == 4) {
            if (state->sfxEmitter != NULL) {
                ReleasePoolNode(g_scene->actorPool, state->sfxEmitter);
                state->sfxEmitter = NULL;
            }
            if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 8);
            }
            state->timer = 0.0f;
            state->state = 6;
        }
        break;
    }
    case 6:
        StepSalamanderThrow(scene, actor, state);
        break;
    case 8:
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 10);
        }
        state->timer = 0.0f;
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
        state->timer = 0.0f;
        state->state = 0;
        break;
    }
    }
    if (state->state != 0 && state->state != 3 && HasRootMotion(ownerExtra)) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y, &owner->pos);
        if (rider != NULL) {
            for (i = 0; i < state->holderCount; i++) {
                Actor *holder = state->holders[i];

                if (holder != NULL && IsActorCounterByte0x1EZero(holder)) {
                    Vec gap;

                    f32 reach = holder->extentMax.z * holder->scale.x;

                    SubVecXZ(&gap, &rider->pos, &holder->pos);
                    if (ComputeXZDistance(&gap.x) < 0.5f + reach) {
                        HitComboTarget(holder, rider, &holder->pos);
                    }
                }
            }
        }
        if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
            f32 clock = state->eventClock + scene->frameDt;
            f32 whole;

            SplitFloatToFloat(&whole, clock);
            if (whole > state->eventClock) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 6, (s32) whole);
            }
            state->eventClock = clock;
        }
    }
    if (rider != NULL && (state->flags & 2)) {
        HoldRider(scene, actor, state, rider);
    }
    AdvanceAnimTimerAndEvaluate(owner, scene->frameDt);
    ownerExtra->unkEC = owner->pos;
}

/**
 * @note Address: 0x8008D69C
 * @note Size: 0x218
 * @note Match: 98.58% (fuzzy)
 *
 * State 6 of ACTOR_CODE_SALAMANDER, the creature putting the player down: keeps the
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
static s32 StepSalamanderThrow(Scene *scene, Actor *actor, SalamanderExtraData *state) {
    Actor *child = state->rider;
    RenderSlotExtraData *ownerExtra = state->owner->extraData;
    Actor *owner;
    Actor *player;
    Actor *partner;
    MotionSweep *part;

    ownerExtra->flags |= 0x40000000;
    if (ownerExtra->flags & 0x80000000) {
        state->timer = 0.0f;
        state->state = 8;
        return 1;
    }
    if (ownerExtra->animTime >= 0x1D7 && !(state->flags & 4)) {
        owner = state->owner;
        if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 0xB);
        }
        state->flags |= 4;
        PlaySfxAtPositionB(0x128, &state->owner->pos, 40.0f);
    }
    if (ownerExtra->animTime >= 0x2FC && (state->flags & 2)) {
        owner = state->owner;
        part = ((RenderSlotExtraData *) child->extraData)->sweep;
        part->anchor = owner->rot[2];
        child->rot[0] = state->owner->rot[0];
        child->rot[1] = state->owner->rot[1];
        child->rot[2] = state->owner->rot[2];
        player = g_levelData->player;
        partner = g_levelData->itemIcon;
        if (player != NULL) {
            player->flags &= ~ACTOR_FLAG_HIDDEN;
        }
        if (g_levelData->activeItem != -1) {
            partner->flags &= ~ACTOR_FLAG_HIDDEN;
        }
        ResetWalkerForLaunch(child, 0, 3.0f, -0.43633232f);
        state->rider = NULL;
        ((RenderSlotExtraData *) child->extraData)->sweep->angle = -1.0471976f;
        state->flags &= ~2;
        ownerExtra->flags |= 0x40000000;
        owner = state->owner;
        if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, owner->eventIndex, owner, 9);
        }
        PlaySfxAtPositionB(0x122, &state->owner->pos, 30.0f);
    }
    return 0;
}

/**
 * @note Address: 0x8008D8B4
 * @note Size: 0x48C
 * @note Match: 98.81% (fuzzy)
 *
 * State 3 of ACTOR_CODE_SALAMANDER, the carry: the creature faces the rider until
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
static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state) {
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    RenderSlotExtraData *ownerExtra = owner->extraData;
    Vec dir;
    Vec heading;

    state->timer = state->timer + scene->frameDt;
    state->stride = 1.0f;
    if (ownerExtra->animTime >= 0x2C0 && !(state->flags & 2)) {
        Actor *player;
        Actor *partner;

        ownerExtra->pendingAnim = 2;
        state->flags |= 2;
        SwitchAnimChannel(rider, 0);
        SetMovementPose(rider, 8);
        player = g_levelData->player;
        partner = g_levelData->itemIcon;
        if (player != NULL) {
            player->flags |= ACTOR_FLAG_HIDDEN;
        }
        if (g_levelData->activeItem != -1) {
            partner->flags |= ACTOR_FLAG_HIDDEN;
        }
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 3);
        }
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 0xB);
        }
        PlaySfxAtPositionB(0x120, &state->owner->pos, 40.0f);
    }
    if (state->flags & 2) {
        SubVecXZ(&dir, &state->target, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, scene->frameDt);
    } else {
        SubVecXZ(&dir, &rider->pos, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, scene->frameDt);
    }
    FaceBasisAlong(owner->rot, &heading);
    if (fabsf(ownerExtra->rootDelta.y) > 1e-07f) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y * state->stride, &owner->pos);
    }
    if (ownerExtra->animIndex == 2) {
        if (state->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, state->owner->eventIndex, state->owner, 4);
        }
        ownerExtra->flags &= 0xBFFFFFFF;
        state->timer = 0.0f;
        state->state = 4;
        state->sfxEmitter = SpawnSfxEmitterActor(0x121, state->owner, 20.0f);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008DD40
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Appends `b`
 * to a small array hanging off `a`: reads `a->0x74`'s own object, uses
 * its +0x21 byte as a running count/cursor (post-incrementing it in
 * place), and stores `b` into that object's own `+0x24 + count*4` slot.
 * Real object/array shape otherwise unconfirmed - part of a large
 * batch-mined "forward 2 values to a 2-arg target" opcode cluster (see
 * this file's sole real caller, game/ActorEventHandlerCluster_8002E934.c)
 * whose targets are mostly not independently landed/verified.
 *
 * The table is indexed from a base with its offset added, `((s32 *) (obj + 0x24))[count]`.
 */
void AppendToFieldArray(s32 a, s32 b) {
    u8 count;
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);

    count = *(u8 *) (obj + 0x21);

    *(u8 *) (obj + 0x21) = count + 1;
    ((s32 *) (obj + 0x24))[count] = b;
}

/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * `ctx` is a real `Actor *` (game/ Actor.h) - reaches into its own extra-data
 * buffer and copies 3 floats (a Vec3) from `values` into one of 2 possible
 * field slots depending on `mode`: mode==2 writes +0x74/+0x78/+0x7C, mode==1
 * writes +0x80/+0x84/+0x88, any other mode is a no-op. A plain `switch` here
 * (case 2 before case 1, matching m2c's own guess) reproduces retail's exact
 * branch chain and case-body layout order - an if/else chain compiles to a
 * different (non-matching) layout for this one, unlike some other 2-way
 * dispatchers in this project. Only one direct `bl` caller found:
 * `OpForwardSlotGroundPosition` (game/ActorEventHandlerCluster_8002E934.c,
 * 0x8002EAF8), which calls this at 0x8002EB2C. Real extra-data field names
 * and which slot means "position" vs "scale"/"rotation" unconfirmed.
 */
void SetSlotVec3Field(Actor *ctx, void *values, s32 mode) {
    u8 *dst = ctx->extraData;
    f32 *src = (f32 *) values;

    switch (mode) {
    case 2:
        *(f32 *) (dst + 0x74) = src[0];
        *(f32 *) (dst + 0x78) = src[1];
        *(f32 *) (dst + 0x7C) = src[2];
        break;
    case 1:
        *(f32 *) (dst + 0x80) = src[0];
        *(f32 *) (dst + 0x84) = src[1];
        *(f32 *) (dst + 0x88) = src[2];
        break;
    }
}

/**
 * @note Address: 0x8008DDB4
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * `parent` is a real `Actor *` (game/Actor.h) - confirmed by this
 * function's own field reads, which land exactly on Actor's already-
 * independently-confirmed fields: `+0x38/0x3C/0x40` (posX/Y/Z),
 * `+0x5C/0x60/0x64` (the rotation matrix's own 3rd row), `+0x74`
 * (extraData), `+0x10` (flags). Declared directly as the PARAMETER's own
 * type (not an internal `Actor *parent = (Actor *) parentArg;` local) -
 * that distinction matters: introducing an extra local regressed this
 * previously-TRUE-100%-confirmed function to 47 real diffs by forcing
 * an extra register shuffle (retail keeps `parent` in r30/`child` in
 * r31; the extra-local version swapped them). Retyping the parameter
 * itself instead reproduces retail's exact r30/r31 assignment - TRUE
 * 100% confirmed. Sets bits
 * 0x08000000/0x104 in parent's own flags, allocates a type-3 actor,
 * dispatches InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_SALAMANDER), then copies parent's position and
 * rotation 3rd row into the child's own extra-data sub-struct at
 * {0x5C,0x60,0x64} and {0x68,0x6C,0x70} respectively, along with a
 * back-pointer to parent at +0x58. Links the child into
 * parent->extraData->0x4, ORs bit 0x04000000 into parent->extraData->0,
 * clears bit 4 from parent's own flags, and initializes the child
 * sub-struct's +0x4C timer to 0.0f and +0x20 state byte to 9. Real
 * extra-data field names unconfirmed. Called from game/
 * ActorEventHandlerCluster_8002E934.c (0x8002EB40, part of the
 * g_actorEventOpcodeTable dispatch table) as a 1-arg getter whose return
 * value becomes dest->result.
 */
Actor *SpawnSalamanderController(Actor *parent) {
    Actor *child;
    void *sub;
    void *parentSub;

    parent->flags |= ACTOR_FLAG_ROTATED | 0x104;
    child = AllocActor(3, (s32) parent, -1);
    InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_SALAMANDER);
    sub = child->extraData;
    *(void **) ((u8 *) sub + 0x58) = parent;
    *(f32 *) ((u8 *) sub + 0x5C) = parent->pos.x;
    *(f32 *) ((u8 *) sub + 0x60) = parent->pos.y;
    *(f32 *) ((u8 *) sub + 0x64) = parent->pos.z;
    *(f32 *) ((u8 *) sub + 0x68) = parent->rot[2].x;
    *(f32 *) ((u8 *) sub + 0x6C) = parent->rot[2].y;
    *(f32 *) ((u8 *) sub + 0x70) = parent->rot[2].z;
    parentSub = parent->extraData;
    *(void **) ((u8 *) parentSub + 4) = child;
    *(s32 *) ((u8 *) parentSub + 0) |= 0x04000000;
    parent->flags &= ~ACTOR_FLAG_SOLID;
    *(f32 *) ((u8 *) sub + 0x4C) = 0.0f;
    *(s8 *) ((u8 *) sub + 0x20) = 9;
    return child;
}
