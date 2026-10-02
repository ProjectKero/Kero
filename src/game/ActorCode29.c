#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode29ExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorTick.h"
#include "game/AlignToTrackSegment.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DispatchActorMovementState.h"
#include "game/FloatSplitUtil.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/MTRandomFloat.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/StartWalkerLaunch.h"
#include "game/TickActorCode29.h"
#include "game/UpdateProximityGadgetState.h"
#include "game/Vec3NormalizeH.h"
#include "game/HitComboTarget.h"
#include "game/MoveActorCode29Owner.h"

extern const f32 lbl_8029E0E0;
extern const f32 lbl_8029E0E4;
extern const f32 lbl_8029E0E8;
extern const f32 lbl_8029E0EC;
extern const f32 lbl_8029E0F0;

/**
 * @note Address: 0x80073530
 * @note Size: 0x5CC
 * @note Match: 96.54% (fuzzy)
 *
 * Tick of a code 0x29 actor (InitActorCode29), a creature that waits for the
 * level's player, catches it and flings it out. 0: waiting for the player
 * (UpdateProximityGadgetState). 1: the creature's animation reaches a point
 * (animTime 0xA64) where a sound starts, and when it has finished its event 2
 * runs, the player's position is noted and state 2 begins. 2: counts the
 * rounds; with one left for `tierValue` rounds the creature goes to state 3,
 * otherwise a timer of whole seconds runs the hazard event. 3: holds the
 * player and, once the creature's animation has reached its throwing frame,
 * flings it (the walker launched along the owner's forward at a random speed
 * plus the distance carried), ending the sound; state 4. 6: puts the creature
 * back at rest (state 0) and un-holds its colliders. Every state, the
 * player's bumps into the colliders are tested, the owner is moved along its
 * path (MoveActorCode29Owner, which ends at state 6) and, holding the player, the
 * player is carried between the owner's attach points.
 *
 * NonMatching: register numbering, and retail reads the extra data pointer
 * again in state 6 where this keeps the first read.
 */
void TickActorCode29(ActorTick *tick, Actor *actor) {
    ActorCode29ExtraData *extra = actor->extraData;
    RenderSlotExtraData *ownerExtra;
    Actor *player;
    s32 i;

    switch (extra->state) {
    case 0:
        UpdateProximityGadgetState(tick, actor, extra);
        break;
    case 1:
        ownerExtra = extra->owner->extraData;
        if (!(extra->flags & 1) && ownerExtra->animTime >= 0xA64) {
            extra->flags |= 1;
            extra->sfx = PlaySfx(0xF0);
        }
        if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
            if (extra->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, extra->owner->eventIndex, extra->owner, 2);
            }
            extra->caughtPos = extra->owner->pos;
            extra->index = 1;
            extra->timer = lbl_8029E0E0;
            extra->time = lbl_8029E0E0;
            extra->flags |= 4;
            ownerExtra->pendingAnim = 2;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra->state = 2;
        }
        break;
    case 2:
        if (extra->index >= extra->tierValue) {
            ((RenderSlotExtraData *) extra->owner->extraData)->pendingAnim = 3;
            extra->state = 3;
        } else if (extra->player != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
            f32 whole;
            f32 next = extra->timer + tick->dt;

            SplitFloatToFloat(&whole, next);
            if (whole > extra->timer) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 5, (s32) whole);
            }
            extra->timer = next;
        }
        break;
    case 3:
        player = extra->player;
        ownerExtra = extra->owner->extraData;
        ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
            if (extra->flags & 1) {
                ownerExtra->pendingAnim = 3;
                ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
                goto fling;
            }
            ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            extra->state = 4;
            ownerExtra->pendingAnim = 4;
        } else {
        fling:
            if ((extra->flags & 1) && ownerExtra->animIndex == 3 && ownerExtra->animTime >= 0x4EF) {
                Vec toward;
                Vec carried;
                f32 distance;

                SwitchAnimChannel(player, 0x10);
                ComputeNormalizedDelta(&toward, &ownerExtra->unkEC, &extra->owner->pos);
                SubVec(&carried, &extra->owner->pos, &ownerExtra->unkEC);
                distance = ComputeDistance3D(&carried.x);
                StartWalkerLaunch(player, &extra->owner->rot[2], lbl_8029E0E4 * MTRandomFloat() + distance, lbl_8029E0E8);
                if (extra->sfx != -1U) {
                    ForwardToThunk800CD3A8(extra->sfx);
                }
                PlaySfxAtPositionB(0x154, &player->pos, lbl_8029E0EC);
                extra->player = NULL;
                extra->state = 4;
                extra->flags &= ~1;
                ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
                if (extra->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, extra->owner->eventIndex, extra->owner, 3);
                }
            }
        }
        break;
    case 6: {
        ActorCode29ExtraData *self = actor->extraData;

        extra->index = 0;
        extra->timer = lbl_8029E0E0;
        extra->time = lbl_8029E0E0;
        extra->state = 0;
        extra->flags = 2;
        for (i = 0; i < self->colliderCount; i++) {
            ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(self->colliders[i]);
        }
        SwitchAnimChannel(extra->owner, 0);
        ((RenderSlotExtraData *) extra->owner->extraData)->flags &= ~RENDER_SLOT_ANIM_HOLD;
        break;
    }
    }
    if (extra->player != NULL) {
        for (i = 0; i < extra->colliderCount; i++) {
            Actor *collider = extra->colliders[i];
            f32 reach = collider->extentMax.z * collider->scale.x;
            Vec between;

            SubVec(&between, &extra->player->pos, &collider->pos);
            if (ComputeDistance3D(&between.x) < lbl_8029E0F0 + reach) {
                HitComboTarget(collider, extra->player, &collider->pos);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(extra->owner, tick->dt);
    if (MoveActorCode29Owner(tick, actor, extra, tick->dt) == 0) {
        if (extra->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, extra->owner->eventIndex, extra->owner, 4);
        }
        extra->state &= ~4;
        extra->state = 6;
    }
    if (extra->flags & 1) {
        player = extra->player;
        if (player != NULL && (extra->flags & 1)) {
            Vec points[3];
            Vec along;

            GetAttachPointPositions(extra->owner, 3, g_trackSegmentPoints, points, 0);
            SubVec(&along, &points[2], &points[0]);
            ScaleAddVec(&player->pos, &along, lbl_8029E0E4, &points[0]);
            SubVec(&player->rot[2], &points[2], &points[0]);
            NormalizeVec3(&player->rot[2]);
            SubVec(&player->rot[1], &points[1], &player->pos);
            NormalizeVec3(&player->rot[1]);
            CrossVec(&player->rot[1], &player->rot[2], &player->rot[0]);
            NormalizeVec3(&player->rot[0]);
        }
    }
}
