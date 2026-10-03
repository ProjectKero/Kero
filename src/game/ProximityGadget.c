#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode29ExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorInitValueSecondHopTargets.h"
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
#include "game/ActorType41ExtraData.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/RotatePoint.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/BuildBasisFromDirection.h"
#include "game/TurnBasisToward.h"
#include "game/MTRandom.h"
#include "game/ProximityGadgetContext.h"
#include "game/SetActorStateAndForward.h"
#include "game/UnitAxes.h"

/* The gadget's three attach points {0, 1, 2}: where the carried player is
 * held, the up reference and the far end. */
extern u16 g_actorCode29AttachPoints[3];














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
void TickActorCode29(Scene *scene, Actor *actor) {
    ActorCode29ExtraData *extra = actor->extraData;
    RenderSlotExtraData *ownerExtra;
    Actor *player;
    s32 i;

    switch (extra->state) {
    case 0:
        UpdateProximityGadgetState(scene, actor, extra);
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
            extra->timer = 0.0f;
            extra->time = 0.0f;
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
            f32 next = extra->timer + scene->frameDt;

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
                StartWalkerLaunch(player, &extra->owner->rot[2], 0.5f * MTRandomFloat() + distance, -1.0f);
                if (extra->sfx != -1U) {
                    KeyOffSfxVoice(extra->sfx);
                }
                PlaySfxAtPositionB(0x154, &player->pos, 50.0f);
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
        extra->timer = 0.0f;
        extra->time = 0.0f;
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
            if (ComputeDistance3D(&between.x) < 2.2f + reach) {
                HitComboTarget(collider, extra->player, &collider->pos);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(extra->owner, scene->frameDt);
    if (MoveActorCode29Owner(scene, actor, extra, scene->frameDt) == 0) {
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

            GetAttachPointPositions(extra->owner, 3, g_actorCode29AttachPoints, points, 0);
            SubVec(&along, &points[2], &points[0]);
            ScaleAddVec(&player->pos, &along, 0.5f, &points[0]);
            SubVec(&player->rot[2], &points[2], &points[0]);
            NormalizeVec3(&player->rot[2]);
            SubVec(&player->rot[1], &points[1], &player->pos);
            NormalizeVec3(&player->rot[1]);
            CrossVec(&player->rot[1], &player->rot[2], &player->rot[0]);
            NormalizeVec3(&player->rot[0]);
        }
    }
}

/**
 * @note Address: 0x80073AFC
 * @note Size: 0x290
 * @note Match: 99.32% (fuzzy)
 *
 * Moves the owner of a type 0x29 actor along its path for `dt` seconds:
 * copies the owner's position into its data (+0xEC), then, by the flags,
 * walks pathB once (flag 4, returning 0 and resetting when it runs out) or
 * pathA in a loop (flag 2), advancing through the segments whose time has
 * passed, placing the owner at the spline point and turning it toward its
 * direction (TurnBasisToward). With neither flag it just drifts the owner
 * along its velocity (+0x94/+0x98/+0x9C, turned to its direction) while
 * the speed (+0xA4) is above 1e-07f. Returns 1 while still going.
 *
 * NonMatching: the int-to-float bias constant is this compile's own copy
 * (retail's shared lbl_8029E0F8), and retail walks pathB's segment times
 * with a pointer into the data itself (`p = extra + segment * 4`, offset
 * 0x1D8 in each load) where this compile adds 0x1D8 once.
 */
s32 MoveActorCode29Owner(Scene *scene, Actor *actor, ActorType41ExtraData *extra, f32 dt) {
    s32 segment;
    u8 *ownerData = (u8 *) extra->owner->extraData;
    f32 *segmentTime;
    AlignedMtx44 basis;
    Vec drift;
    Vec pathBDir;
    Vec pathADir;

    *(Vec *) (ownerData + 0xEC) = extra->owner->pos;
    extra->time = extra->time + dt;
    segment = extra->index;
    if (extra->flags & 4) {
        segmentTime = &extra->timesB[segment];
        while (*segmentTime < extra->time) {
            extra->time -= *segmentTime;
            segment++;
            segmentTime++;
            if (segment >= extra->countBSegments + 2) {
                extra->index = 0;
                return 0;
            }
        }
        EvaluateLoopingCatmullRomSpline(extra->countB, extra->pathB, &extra->owner->pos, segment + extra->time / extra->timesB[segment]);
        pathBDir = extra->owner->rot[2];
        TurnBasisToward((DirectionBasis *) extra->owner->rot, &pathBDir, &extra->owner->pos, (Vec *) (ownerData + 0xEC), scene->frameDt);
    } else if (extra->flags & 2) {
        while (extra->timesA[segment] < extra->time) {
            extra->time -= extra->timesA[segment];
            segment++;
            if (segment >= extra->countA) {
                segment = 0;
            }
        }
        EvaluateLoopingCatmullRomSpline(extra->countA, extra->pathA, &extra->owner->pos, segment + extra->time / extra->timesA[segment]);
        pathADir = extra->owner->rot[2];
        TurnBasisToward((DirectionBasis *) extra->owner->rot, &pathADir, &extra->owner->pos, (Vec *) (ownerData + 0xEC), scene->frameDt);
    } else if (fabsf(*(f32 *) (ownerData + 0xA4)) > 1e-07f) {
        drift.x = *(f32 *) (ownerData + 0x94);
        drift.y = *(f32 *) (ownerData + 0x9C);
        drift.z = *(f32 *) (ownerData + 0x98);
        BuildBasisFromDirection(&extra->owner->rot[2], basis.m);
        RotatePoint(&drift, &drift, basis.m);
        AddVec(&extra->owner->pos, &extra->origin, &drift);
    }
    extra->index = segment;
    return 1;
}

/**
 * @note Address: 0x80073D8C
 * @note Size: 0x3B8
 *
 * A state handler (returns 1 when the state is over) of a gadget that waits
 * for the level player. When the player is standing (pose 6), not in state
 * 0x80, no round is ending (level flags 0x820) and within
 * g_proximityTierRadii[0] of the gadget on the ground, it is caught: held by
 * SetActorStateAndForward, its position noted, the owner actor turned to face
 * `lookAt` and put just past the player (by -6.927f along the way it faces,
 * raised by 7.327f), the tier worked out (the last of the three radii the player is
 * still inside, 0 if it is only inside the first) and its value taken from `tierValues`, the
 * visual's animation 1 and flag 0x40000000, event 1 and a sound. Otherwise a
 * sound timer counts to 10.0f seconds and plays a sound on a coin
 * flip. Returns 0 until a catch.
 *
 * NonMatching: the float registers of the distance tests are numbered differently (retail keeps the first difference in f3 and the radius in f4).
 */
s32 UpdateProximityGadgetState(Scene *scene, void *unused, ProximityGadgetContext *ctx) {
    Actor *player = g_levelData->player;
    Vec dir;
    f32 timer;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        RenderSlotExtraData *playerExtra = player->extraData;

        if (!(playerExtra->flags & 0x80) && playerExtra->pose == 6) {
            f32 dx = ctx->home.x - player->pos.x;
            f32 dz = ctx->home.z - player->pos.z;

            if (dz * dz + dx * dx <= g_proximityTierRadii[0] * g_proximityTierRadii[0]) {
                Actor *visual;
                s32 i;

                SetActorStateAndForward(player, -1, 1);
                ctx->player = player;
                ctx->caughtPos = player->pos;
                ctx->caughtPos2 = ctx->caughtPos;
                SubVecXZ(&dir, &ctx->lookAt, &player->pos);
                NormalizeVec3(&dir);
                ctx->owner->rot[2] = dir;
                ctx->owner->rot[1] = g_unitAxes[1];
                CrossVec(&ctx->owner->rot[1], &ctx->owner->rot[2], &ctx->owner->rot[0]);
                NormalizeVec3(&ctx->owner->rot[0]);
                dir.x = -dir.x;
                dir.y = -dir.y;
                dir.z = -dir.z;
                ScaleAddVec(&ctx->owner->pos, &dir, -6.927f, &player->pos);
                ctx->owner->pos.y = ctx->owner->pos.y + 7.327f;
                ctx->tier = 0;
                for (i = 0; i < 3; i++) {
                    dx = ctx->home.x - player->pos.x;
                    dz = ctx->home.z - player->pos.z;
                    if (!(dz * dz + dx * dx < g_proximityTierRadii[i] * g_proximityTierRadii[i])) {
                        break;
                    }
                    ctx->tier = i;
                }
                ctx->tierValue = ctx->tierValues[ctx->tier];
                SwitchAnimChannel(ctx->owner, 1);
                ((RenderSlotExtraData *) ctx->owner->extraData)->flags |= 0x40000000;
                ctx->flags &= ~2;
                ctx->state = 1;
                visual = ctx->owner;
                if (visual->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, visual->unk18, visual, 1);
                }
                PlaySfxAtPositionB(0xEC, &ctx->owner->pos, 50.0f);
                return 1;
            }
        }
    }
    timer = ctx->soundTimer + scene->frameDt;
    ctx->soundTimer = timer;
    if (timer != 0.0f) {
        if (ctx->soundTimer >= 10.0f) {
            if (MTRandomSmall() & 1) {
                PlaySfxAtPositionB(0xED, &ctx->owner->pos, 40.0f);
            }
            ctx->soundTimer = 0.0f;
        }
    }
    return 0;
}
