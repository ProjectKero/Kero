#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitMountaintop.h"
#include "game/Actor.h"
#include "game/MountaintopExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "dolphin/mtx.h"
#include <dolphin/mtx.h>
#include "game/RingBufferEntryHelpers.h"
#include "game/Mountaintop.h"
#include <stddef.h>
#include "game/KeroVM.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/ActorMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/CatmullRomSpline.h"
#include "game/RotatePoint.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/DinoBird.h"
#include "game/UnitAxes.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x80074248
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Allocates a Mountaintop's extra data (code 0x29) for `owner` (the actor it
 * draws and moves, which is flagged 0x8000000), sets it at `pos` and at its
 * first state (6, TickMountaintop puts it at rest), 2 points of pathB and no
 * colliders. Returns the new actor.
 *
 * The `home` copy is an 8-byte block move of the first two words and then the
 * third: retail loads both source words before storing either.
 */
Actor *InitMountaintop(Actor *owner, const Vec *pos) {
    Actor *newActor = AllocActor(ACTOR_TYPE_CODED, owner, -1);
    MountaintopExtraData *extra;

    owner->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_MOUNTAINTOP);

    extra = newActor->extraData;
    {
        typedef struct { u32 a; u32 b; } U32Pair;

        *(U32Pair *) &extra->home = *(const U32Pair *) pos;
    }
    *(u32 *) &extra->home.z = *(const u32 *) &pos->z;
    extra->flags = 0;
    extra->colliderCount = 0;
    extra->owner = owner;
    extra->state = 6;
    extra->countB = 2;

    return newActor;
}

/**
 * @note Address: 0x800741E8
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Appends point `point` to the gadget's pathA, with time `time`.
 */
void AppendTimedPoint(s32 actorWord, Vec *point, f32 time) {
    MountaintopExtraData *sub = ((Actor *) actorWord)->extraData;

    sub->pathA[sub->countA].x = point->x;
    sub->pathA[sub->countA].y = point->y;
    sub->pathA[sub->countA].z = point->z;
    sub->timesA[sub->countA] = time;

    sub->countA += 1;
}

/**
 * @note Address: 0x80074188
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Appends point `point` to the gadget's pathB, and `time` as the time of the
 * segment that ends at it (retail stores it one slot before the point's
 * index).
 */
void AppendSecondTimedPoint(s32 actorWord, Vec *point, f32 time) {
    MountaintopExtraData *sub = ((Actor *) actorWord)->extraData;

    sub->pathB[sub->countB].x = point->x;
    sub->pathB[sub->countB].y = point->y;
    sub->pathB[sub->countB].z = point->z;
    sub->timesB[sub->countB - 1] = time; /* retail: 0x1D4 + countB * 4, the time of the segment ending at this point */

    sub->countB += 1;
}

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Stores `radius`
 * into the shared g_mountaintopTierRadii float table at index `tier`, and stores
 * `d+1` (truncated to a byte) into the extra data's tierValues[b]. Part of a large "forward 4 values to a 4-arg target"
 * opcode cluster (see this file's sole real caller, game/
 * KeroNatives_8002E934.c) whose targets are mostly not
 * independently landed/verified.
 *
 * The extra data is the code 0x29 gadget's (MountaintopExtraData).
 */
void SetMountaintopTier(s32 actorWord, s32 tier, f32 radius, s32 value) {
    MountaintopExtraData *obj = ((Actor *) actorWord)->extraData;
    g_mountaintopTierRadii[tier] = radius;
    obj->tierValues[tier] = (value + 1);
}

/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Appends `colliderWord` to the actor's `colliders` (indexed by the byte counter
 * `colliderCount`), then advances the counter.
 *
 * The extra data is the code 0x29 gadget's (MountaintopExtraData); its
 * counter is only a byte, so the index wraps at 256 although `colliders`
 * holds 6.
 */
void AppendS32RingBufferEntry(s32 actorWord, s32 colliderWord) {
    s32 index;
    MountaintopExtraData *sub = ((Actor *) actorWord)->extraData;

    index = sub->colliderCount;
    sub->colliderCount = index + 1;
    sub->colliders[index & 0xFF] = (Actor *) colliderWord;
}

// FIXME: I think we have misidentified this actor. The behaviors seem off. We need to re-investigate this. 

f32 g_mountaintopTierRadii[4];

/* The gadget's three attach points {0, 1, 2}: where the carried player is
 * held, the up reference and the far end. */
u16 g_actorCode29AttachPoints[3] = {0, 1, 2};

/**
 * @note Address: 0x80073D8C
 * @note Size: 0x3B8
 * @note Match: 99.33% (fuzzy) 20 (objcmp) 20 (rawdiff) equivalent
 *
 * A state handler (returns 1 when the state is over) of a gadget that waits
 * for the level player. When the player is standing (pose 6), not in state
 * 0x80, no round is ending (level flags 0x820) and within
 * g_mountaintopTierRadii[0] of the gadget on the ground, it is caught: held by
 * GrabFrog, its position noted, the owner actor turned to face
 * `lookAt` and put just past the player (by -6.927f along the way it faces,
 * raised by 7.327f), the tier worked out (the last of the three radii the player is
 * still inside, 0 if it is only inside the first) and its value taken from `tierValues`, the
 * visual's animation 1 and flag 0x40000000, event 1 and a sound. Otherwise a
 * sound timer counts to 10.0f seconds and plays a sound on a coin
 * flip. Returns 0 until a catch.
 *
 * NonMatching: in the distance tests the z difference and the radius swap
 * f2 and f4.
 */
s32 UpdateMountaintopWaiting(Scene *scene, void *unused, MountaintopExtraData *ctx) {
    Actor *player = g_levelData->player;
    Vec dir;
    f32 timer;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        RenderSlotExtraData *playerExtra = player->extraData;

        if (!(playerExtra->flags & 0x80) && playerExtra->pose == 6) {
            f32 dx = ctx->home.x;
            f32 dz = ctx->home.z;

            dx -= player->pos.x;
            dz -= player->pos.z;
            dx *= dx;
            dx += dz * dz;
            if (dx <= g_mountaintopTierRadii[0] * g_mountaintopTierRadii[0]) {
                Actor *visual;
                s32 i;

                GrabFrog(player, -1, 1);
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
                ctx->owner->pos.y += 7.327f;
                ctx->tier = 0;
                for (i = 0; i < 3; i++) {
                    dx = ctx->home.x;
                    dz = ctx->home.z;
                    dx -= player->pos.x;
                    dz -= player->pos.z;
                    dx *= dx;
                    dx += dz * dz;
                    if (!(dx < g_mountaintopTierRadii[i] * g_mountaintopTierRadii[i])) {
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
                    StartKeroEvent(g_scene->vm, visual->eventIndex, visual, 1);
                }
                PlaySfxAtPositionB(0xEC, &ctx->owner->pos, 50.0f);
                return 1;
            }
        }
    }
    timer = ctx->soundTimer + scene->frameDt;
    ctx->soundTimer = timer;
    if (timer) {
        if (ctx->soundTimer >= 10.0f) {
            if (MTRandomSmall() & 1) {
                PlaySfxAtPositionB(0xED, &ctx->owner->pos, 40.0f);
            }
            ctx->soundTimer = 0.0f;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80073AFC
 * @note Size: 0x290
 * @note Match: 100%
 *
 * Moves the owner of a type 0x29 actor along its path for `dt` seconds:
 * copies the owner's position into its data (+0xEC), then, by the flags,
 * walks pathB once (flag 4, returning 0 and resetting when it runs out) or
 * pathA in a loop (flag 2), advancing through the segments whose time has
 * passed, placing the owner at the spline point and turning it toward its
 * direction (TurnBasisToward). With neither flag it just drifts the owner
 * along its velocity (+0x94/+0x98/+0x9C, turned to its direction) while
 * the speed (+0xA4) is above 1e-07f. Returns 1 while still going.
 */
s32 MoveMountaintopOwner(Scene *scene, Actor *actor, MountaintopExtraData *extra, f32 dt) {
    s32 segment;
    RenderSlotExtraData *ownerData = extra->owner->extraData;
    AlignedMtx44 basis;
    Vec drift;
    Vec pathBDir;
    Vec pathADir;

    ownerData->prevPos = extra->owner->pos;
    extra->time += dt;
    segment = extra->index;
    if (extra->flags & 4) {
        while (extra->timesB[segment] < extra->time) {
            extra->time -= extra->timesB[segment];
            segment++;
            if (segment >= extra->countBSegments + 2) {
                extra->index = 0;
                return 0;
            }
        }
        EvaluateLoopingCatmullRomSpline(extra->countB, extra->pathB, &extra->owner->pos, segment + extra->time / extra->timesB[segment]);
        pathBDir = extra->owner->rot[2];
        TurnBasisToward((DirectionBasis *) extra->owner->rot, &pathBDir, &extra->owner->pos, &ownerData->prevPos, scene->frameDt);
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
        TurnBasisToward((DirectionBasis *) extra->owner->rot, &pathADir, &extra->owner->pos, &ownerData->prevPos, scene->frameDt);
    } else if (fabsf(ownerData->rootDelta.y) > 1e-07f) {
        drift.x = ownerData->rootPos.x;
        drift.y = ownerData->rootPos.z;
        drift.z = ownerData->rootPos.y;
        BuildBasisFromDirection(&extra->owner->rot[2], basis.m);
        RotatePoint(&drift, &drift, basis.m);
        AddVec(&extra->owner->pos, &extra->origin, &drift);
    }
    extra->index = segment;
    return 1;
}

/* Puts every collider of the Mountaintop back to rest. */
static inline void ResetMountaintopColliders(Actor *actor) {
    MountaintopExtraData *self = actor->extraData;
    s32 i;

    for (i = 0; i < self->colliderCount; i++) {
        ResetBonusBubble(self->colliders[i]);
    }
}

/* The distance from `b` to `a`. */
static inline f32 DistanceBetween(Vec *a, Vec *b) {
    Vec delta;

    SubVec(&delta, a, b);
    return ComputeDistance3D(&delta.x);
}

/**
 * @note Address: 0x80073530
 * @note Size: 0x5CC
 * @note Match: 99.35% (fuzzy) 47 (objcmp) 47 (rawdiff) equivalent
 *
 * Per-frame update of the Mountaintop (code 0x29, InitMountaintop), which waits for the
 * level's player, catches it and flings it out. 0: waiting for the player
 * (UpdateMountaintopWaiting). 1: the creature's animation reaches a point
 * (animTime 0xA64) where a sound starts, and when it has finished its event 2
 * runs, the player's position is noted and state 2 begins. 2: counts the
 * rounds; with one left for `tierValue` rounds the creature goes to state 3,
 * otherwise a timer of whole seconds runs the hazard event. 3: holds the
 * player and, once the creature's animation has reached its throwing frame,
 * flings it (the walker launched along the owner's forward at a random speed
 * plus the distance carried), ending the sound; state 4. 6: puts the creature
 * back at rest (state 0) and un-holds its colliders. Every state, the
 * player's bumps into the colliders are tested, the owner is moved along its
 * path (MoveMountaintopOwner, which ends at state 6) and, holding the player, the
 * player is carried between the owner's attach points.
 *
 * State 6's collider reset is an inline helper, which is why retail reads
 * the extra data pointer again there, and the throw distance goes through
 * DistanceBetween for retail's stack layout. NonMatching: r30 and r31 are
 * swapped between the owner's extra data and the player / reset counter;
 * declaration orders and per-case locals did not fix it.
 */
void TickMountaintop(Scene *scene, Actor *actor) {
    MountaintopExtraData *extra = actor->extraData;
    RenderSlotExtraData *ownerExtra;
    Actor *player;
    s32 i;

    switch (extra->state) {
    case 0:
        UpdateMountaintopWaiting(scene, actor, extra);
        break;
    case 1:
        ownerExtra = extra->owner->extraData;
        if (!(extra->flags & 1) && ownerExtra->animTime >= 0xA64) {
            extra->flags |= 1;
            extra->sfx = PlaySfx(0xF0);
        }
        if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
            if (extra->owner->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, extra->owner->eventIndex, extra->owner, 2);
            }
            extra->pathB[1] = extra->owner->pos;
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
        player = extra->player;
        if (extra->index >= extra->tierValue) {
            ((RenderSlotExtraData *) extra->owner->extraData)->pendingAnim = 3;
            extra->state = 3;
        } else if (player != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
            f32 whole;
            f32 next = extra->timer + scene->frameDt;

            SplitFloatToFloat(&whole, next);
            if (whole > extra->timer) {
                StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, (void *) 5, whole);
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
            } else {
                ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
                extra->state = 4;
                ownerExtra->pendingAnim = 4;
                break;
            }
        }
        if ((extra->flags & 1) && ownerExtra->animIndex == 3 && ownerExtra->animTime >= 0x4EF) {
            Vec toward;
            f32 distance;

            SwitchAnimChannel(player, 0x10);
            ComputeNormalizedDelta(&toward, &ownerExtra->prevPos, &extra->owner->pos);
            distance = DistanceBetween(&extra->owner->pos, &ownerExtra->prevPos);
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
                StartKeroEvent(g_scene->vm, extra->owner->eventIndex, extra->owner, 3);
            }
        }
        break;
    case 6: {
        extra->index = 0;
        extra->timer = 0.0f;
        extra->time = 0.0f;
        extra->state = 0;
        extra->flags = 2;
        ResetMountaintopColliders(actor);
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
                HitBonusBubble(collider, extra->player, &collider->pos);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(extra->owner, scene->frameDt);
    if (MoveMountaintopOwner(scene, actor, extra, scene->frameDt) == 0) {
        if (extra->owner->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, extra->owner->eventIndex, extra->owner, 4);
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
