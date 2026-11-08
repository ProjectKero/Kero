#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/FlyingWhaleExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/DispatchActorHit.h"
#include <dolphin/mtx.h>
#include "game/FlyingWhale.h"
#include <stddef.h>
#include "game/KeroVM.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/FrogMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/BuildSideBasisFromDirection.h"
#include "game/CatmullRomSpline.h"
#include "game/Mtx44.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/EasingAndBasis.h"
#include "game/DinoBird.h"
#include "game/UnitAxes.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/ModelAnim.h"

/**
 * @note Address: 0x80074248
 * @note Size: 0xA4
 *
 * Allocates a Flying Whale's extra data (ACTOR_CODE_FLYING_WHALE) for `owner` (the actor it
 * draws and moves, which is flagged 0x8000000), sets it at `pos` and at its
 * first state (6, TickFlyingWhale puts it at rest), 2 points of pathB and no
 * colliders. Returns the new actor.
 */
Actor *InitFlyingWhale(Actor *owner, const Vec *pos) {
    Actor *newActor = AllocActor(ACTOR_TYPE_SHAPE, owner, -1);
    FlyingWhaleExtraData *extra;

    owner->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_FLYING_WHALE);

    extra = newActor->extraData;
    {
        typedef struct { u32 a; u32 b; } U32Pair;

        *(U32Pair *) &extra->home = *(const U32Pair *) pos;
    }
    *(u32 *) &extra->home.z = *(const u32 *) &pos->z;
    extra->flags = 0;
    extra->colliderCount = 0;
    extra->owner = owner;
    extra->state = FLYING_WHALE_STATE_RESET;
    extra->countB = 2;

    return newActor;
}

/**
 * @note Address: 0x800741E8
 * @note Size: 0x60
 *
 * Appends point `point` to the gadget's pathA, with time `time`.
 */
void AppendTimedPoint(Actor *actor, Vec *point, f32 time) {
    FlyingWhaleExtraData *sub = actor->extraData;

    sub->pathA[sub->countA].x = point->x;
    sub->pathA[sub->countA].y = point->y;
    sub->pathA[sub->countA].z = point->z;
    sub->timesA[sub->countA] = time;

    sub->countA += 1;
}

/**
 * @note Address: 0x80074188
 * @note Size: 0x60
 *
 * Appends point `point` to the gadget's pathB, and `time` as the time of the
 * segment that ends at it (one slot before the point's index).
 */
void AppendSecondTimedPoint(Actor *actor, Vec *point, f32 time) {
    FlyingWhaleExtraData *sub = actor->extraData;

    sub->pathB[sub->countB].x = point->x;
    sub->pathB[sub->countB].y = point->y;
    sub->pathB[sub->countB].z = point->z;
    sub->timesB[sub->countB - 1] = time; /* the time of the segment ending at this point */

    sub->countB += 1;
}

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 *
 * Stores `radius` into the shared g_flyingWhaleRingRadii table at index
 * `ring`, and `value + 1` (truncated to a byte) into the extra data's
 * ringValues[ring]. Sole caller: OpSetFlyingWhaleRing.
 *
 * The extra data is the ACTOR_CODE_FLYING_WHALE gadget's (FlyingWhaleExtraData).
 */
void SetFlyingWhaleRing(Actor *actor, s32 ring, f32 radius, s32 value) {
    FlyingWhaleExtraData *obj = actor->extraData;
    g_flyingWhaleRingRadii[ring] = radius;
    obj->ringValues[ring] = (value + 1);
}

/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 *
 * Appends `collider` to the actor's `colliders` (indexed by the byte counter
 * `colliderCount`), then advances the counter.
 *
 * The extra data is the ACTOR_CODE_FLYING_WHALE gadget's (FlyingWhaleExtraData); its
 * counter is only a byte, so the index wraps at 256 although `colliders`
 * holds 6.
 */
void AddFlyingWhaleCollider(Actor *actor, Actor *collider) {
    s32 index;
    FlyingWhaleExtraData *sub = actor->extraData;

    index = sub->colliderCount;
    sub->colliderCount = index + 1;
    sub->colliders[(u8) index] = collider;
}


f32 g_flyingWhaleRingRadii[4];

/* The gadget's three attach points {0, 1, 2}: where the carried player is
 * held, the up reference and the far end. */
u16 g_actorCode29AttachPoints[3] = {0, 1, 2};

/**
 * @note Address: 0x80073D8C
 * @note Size: 0x3B8
 *
 * A state handler (returns 1 when the state is over) of a gadget that waits
 * for the level player. When the player is standing (MOVEMENT_POSE_RESTING), not
 * MODEL_REWOUND, no round is ending (LEVEL_FLAGS_ROUND_ENDING) and within
 * g_flyingWhaleRingRadii[0] of the gadget on the ground, it is caught: held by
 * GrabFrog, its position noted, the owner actor turned to face
 * `lookAt` and put just past the player (by -6.927f along the way it faces,
 * raised by 7.327f), the ring worked out (the last of the three radii the player is
 * still inside, 0 if it is only inside the first) and its value taken from `ringValues`, the
 * visual's FLYING_WHALE_ANIM_EAT and flag 0x40000000, FLYING_WHALE_EVENT_CATCH and a sound. Otherwise a
 * sound timer counts to 10.0f seconds and plays a sound on a coin
 * flip. Returns 0 until a catch.
 */
s32 UpdateFlyingWhaleWaiting(Scene *scene, Actor *unused, FlyingWhaleExtraData *ctx) {
    Actor *player = g_levelData->player;
    Vec dir;
    f32 timer;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        ModelExtraData *playerExtra = player->extraData;

        if (!(playerExtra->flags & MODEL_REWOUND) && playerExtra->pose == MOVEMENT_POSE_RESTING) {
            if (SquareDistXZ(&ctx->home, &player->pos) <= g_flyingWhaleRingRadii[0] * g_flyingWhaleRingRadii[0]) {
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
                ctx->ring = 0;
                for (i = 0; i < 3; i++) {
                    if (!(SquareDistXZ(&ctx->home, &player->pos) < g_flyingWhaleRingRadii[i] * g_flyingWhaleRingRadii[i])) {
                        break;
                    }
                    ctx->ring = i;
                }
                ctx->ringValue = ctx->ringValues[ctx->ring];
                SwitchAnimChannel(ctx->owner, FLYING_WHALE_ANIM_EAT);
                ((ModelExtraData *) ctx->owner->extraData)->flags |= MODEL_ANIM_HOLD;
                ctx->flags &= ~FLYING_WHALE_FLAG_PATH_A;
                ctx->state = FLYING_WHALE_STATE_CATCH;
                visual = ctx->owner;
                StartActorEvent(visual, FLYING_WHALE_EVENT_CATCH);
                PlaySfxAtPositionB(SFX_FLYING_WHALE_STOP_WAIT, &ctx->owner->pos, 50.0f);
                return 1;
            }
        }
    }
    timer = ctx->soundTimer + scene->frameDt;
    ctx->soundTimer = timer;
    if (timer) {
        if (ctx->soundTimer >= 10.0f) {
            if (MTRandomSmall() & 1) {
                PlaySfxAtPositionB(SFX_FLYING_WHALE_CALL, &ctx->owner->pos, 40.0f);
            }
            ctx->soundTimer = 0.0f;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80073AFC
 * @note Size: 0x290
 *
 * Moves the owner of an ACTOR_CODE_FLYING_WHALE actor along its path for `dt` seconds:
 * copies the owner's position into its data (+0xEC), then, by the flags,
 * walks pathB once (flag 4, returning 0 and resetting when it runs out) or
 * pathA in a loop (flag 2), advancing through the segments whose time has
 * passed, placing the owner at the spline point and turning it toward its
 * direction (TurnBasisToward). With neither flag it just drifts the owner
 * along its velocity (+0x94/+0x98/+0x9C, turned to its direction) while
 * the speed (+0xA4) is above 1e-07f. Returns 1 while still going.
 */
s32 MoveFlyingWhaleOwner(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra, f32 dt) {
    s32 segment;
    ModelExtraData *ownerData = extra->owner->extraData;
    AlignedMtx44 basis;
    Vec drift;
    Vec pathBDir;
    Vec pathADir;

    ownerData->prevPos = extra->owner->pos;
    extra->time += dt;
    segment = extra->index;
    if (extra->flags & FLYING_WHALE_FLAG_PATH_B) {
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
    } else if (extra->flags & FLYING_WHALE_FLAG_PATH_A) {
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

/* Puts every collider of the Flying Whale back to rest. */
static inline void ResetFlyingWhaleColliders(Actor *actor) {
    s32 i;
    FlyingWhaleExtraData *self = actor->extraData;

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

/* How far the whale's owner is from `point`. */
static inline f32 OwnerDistanceFrom(FlyingWhaleExtraData *extra, Vec *point) {
    return DistanceBetween(&extra->owner->pos, point);
}

/* The player the whale is carrying. */
static inline Actor *GetCarriedPlayer(FlyingWhaleExtraData *extra) {
    return extra->player;
}

/* The model data of the whale's owner. */
static inline ModelExtraData *GetOwnerModelData(FlyingWhaleExtraData *extra) {
    return extra->owner->extraData;
}

/* Starts on entry `index` with both clocks at zero. */
static inline void StartFlyingWhaleIndex(FlyingWhaleExtraData *extra, s32 index) {
    extra->index = index;
    extra->timer = 0.0f;
    extra->time = 0.0f;
}

/* Once the owner's animation reaches tick 0xA64, starts the hold sound. Returns the owner's extra
 * data. */
static inline ModelExtraData *PlayFlyingWhaleHoldSound(FlyingWhaleExtraData *extra) {
    ModelExtraData *ownerExtra;

    ownerExtra = GetOwnerModelData(extra);
    if (!(extra->flags & FLYING_WHALE_FLAG_HOLD_SOUND) && ownerExtra->animTime >= 0xA64) {
        extra->flags |= FLYING_WHALE_FLAG_HOLD_SOUND;
        extra->sfx = PlaySfx(SFX_FLYING_WHALE_HOLD);
    }
    return ownerExtra;
}

/* TickFlyingWhale, FLYING_WHALE_STATE_CATCH. */
static inline void TickFlyingWhaleCatch(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra) {
    ModelExtraData *ownerExtra;

    ownerExtra = PlayFlyingWhaleHoldSound(extra);
    if (ownerExtra->flags & MODEL_ANIM_DONE) {
        StartActorEvent(extra->owner, FLYING_WHALE_EVENT_CARRY);
        extra->pathB[1] = extra->owner->pos;
        StartFlyingWhaleIndex(extra, 1);
        extra->flags |= FLYING_WHALE_FLAG_PATH_B;
        ownerExtra->pendingAnim = FLYING_WHALE_ANIM_FLY;
        ownerExtra->flags &= ~MODEL_ANIM_HOLD;
        extra->state = FLYING_WHALE_STATE_CARRY;
    }
}

/* TickFlyingWhale, FLYING_WHALE_STATE_CARRY. */
static inline void TickFlyingWhaleCarry(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra) {
    Actor *player;

    player = GetCarriedPlayer(extra);
    if (extra->index >= extra->ringValue) {
        GetOwnerModelData(extra)->pendingAnim = FLYING_WHALE_ANIM_SPIT;
        extra->state = FLYING_WHALE_STATE_THROW;
    } else if (player != NULL && g_resolvedCourseHandle.courseEventId != 0) {
        f32 whole;
        f32 next = extra->timer + scene->frameDt;

        SplitFloatToFloat(&whole, next);
        if (whole > extra->timer) {
            StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.courseEventId, COURSE_EVENT_FLYING_WHALE_SECOND, whole);
        }
        extra->timer = next;
    }
}

/* TickFlyingWhale, FLYING_WHALE_STATE_RESET. */
static inline void TickFlyingWhaleReset(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra) {
    StartFlyingWhaleIndex(extra, 0);
    extra->state = FLYING_WHALE_STATE_WAITING;
    extra->flags = FLYING_WHALE_FLAG_PATH_A;
    ResetFlyingWhaleColliders(actor);
    SwitchAnimChannel(extra->owner, FLYING_WHALE_ANIM_STAND);
    GetOwnerModelData(extra)->flags &= ~MODEL_ANIM_HOLD;
}

/* TickFlyingWhale, FLYING_WHALE_STATE_THROW. Returns 1 when the creature finishes its animation
 * without holding the player. */
static inline s32 TickFlyingWhaleThrow(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra) {
    Actor *player;
    ModelExtraData *ownerExtra;

    player = GetCarriedPlayer(extra);
    ownerExtra = GetOwnerModelData(extra);
    ownerExtra->flags |= MODEL_ANIM_HOLD;
    if (ownerExtra->flags & MODEL_ANIM_DONE) {
        if (extra->flags & FLYING_WHALE_FLAG_HOLD_SOUND) {
            ownerExtra->pendingAnim = FLYING_WHALE_ANIM_SPIT;
            ownerExtra->flags &= ~MODEL_ANIM_HOLD;
        } else {
            ownerExtra->flags |= MODEL_ANIM_HOLD;
            extra->state = FLYING_WHALE_STATE_THROWN;
            ownerExtra->pendingAnim = FLYING_WHALE_ANIM_SPIT_FLY;
            return 1;
        }
    }
    if ((extra->flags & FLYING_WHALE_FLAG_HOLD_SOUND) && ownerExtra->animIndex == FLYING_WHALE_ANIM_SPIT && ownerExtra->animTime >= 0x4EF) {
        Vec toward;
        f32 distance;

        SwitchAnimChannel(player, FROG_ANIM_AWAY);
        ComputeNormalizedDelta(&toward, &ownerExtra->prevPos, &extra->owner->pos);
        distance = OwnerDistanceFrom(extra, &ownerExtra->prevPos);
        LaunchFrogAlong(player, &extra->owner->rot[2], 0.5f * MTRandomFloat() + distance, -1.0f);
        if (extra->sfx != -1U) {
            KeyOffSfxVoice(extra->sfx);
        }
        PlaySfxAtPositionB(SFX_FROG_LET_GO_BIRD_WHALE, &player->pos, 50.0f);
        extra->player = NULL;
        extra->state = FLYING_WHALE_STATE_THROWN;
        extra->flags &= ~FLYING_WHALE_FLAG_HOLD_SOUND;
        ownerExtra->flags |= MODEL_ANIM_HOLD;
        StartActorEvent(extra->owner, FLYING_WHALE_EVENT_THROWN);
    }
    return 0;
}

/* Carries the held player between the owner's three attach points. */
static inline void CarryFlyingWhalePlayer(Actor *actor, FlyingWhaleExtraData *extra, Actor *player) {
    if (player != NULL && (extra->flags & FLYING_WHALE_FLAG_HOLD_SOUND)) {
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

/* The owner has run out of path: fires FLYING_WHALE_EVENT_RUN_END and resets. */
static inline void EndFlyingWhaleRun(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra) {
    StartActorEvent(extra->owner, FLYING_WHALE_EVENT_RUN_END);
    extra->state &= ~FLYING_WHALE_STATE_THROWN;
    extra->state = FLYING_WHALE_STATE_RESET;
}

/**
 * @note Address: 0x80073530
 * @note Size: 0x5CC
 *
 * Per-frame update of the Flying Whale (ACTOR_CODE_FLYING_WHALE, InitFlyingWhale), which waits for the
 * level's player, catches it and flings it out. WAITING: waits for the
 * player (UpdateFlyingWhaleWaiting). CATCH: the creature's animation reaches
 * a point (animTime 0xA64) where a sound starts, and when it has finished
 * FLYING_WHALE_EVENT_CARRY runs, the player's position is noted and CARRY
 * begins. CARRY: counts the rounds; with one left for `ringValue` rounds the
 * creature goes to THROW, otherwise a timer of whole seconds runs the hazard
 * event. THROW: holds the player and, once the creature's animation has
 * reached its throwing frame, flings it (the walker launched along the
 * owner's forward at a random speed plus the distance carried), ending the
 * sound, and goes to THROWN. RESET: puts the creature back at rest (WAITING)
 * and un-holds its colliders. Every state, the player's bumps into the
 * colliders are tested, the owner is moved along its path
 * (MoveFlyingWhaleOwner, which ends at RESET) and, holding the player, the
 * player is carried between the owner's attach points.
 */
void TickFlyingWhale(Scene *scene, Actor *actor) {
    FlyingWhaleExtraData *extra = actor->extraData;
    s32 i;

    switch (extra->state) {
    case FLYING_WHALE_STATE_WAITING:
        UpdateFlyingWhaleWaiting(scene, actor, extra);
        break;
    case FLYING_WHALE_STATE_CATCH:
        TickFlyingWhaleCatch(scene, actor, extra);
        break;
    case FLYING_WHALE_STATE_CARRY:
        TickFlyingWhaleCarry(scene, actor, extra);
        break;
    case FLYING_WHALE_STATE_THROW:
        TickFlyingWhaleThrow(scene, actor, extra);
        break;
    case FLYING_WHALE_STATE_RESET:
        TickFlyingWhaleReset(scene, actor, extra);
        break;
    }
    if (extra->player != NULL) {
        for (i = 0; i < extra->colliderCount; i++) {
            Actor *collider = extra->colliders[i];
            f32 reach = collider->extentMax.z * collider->scale.x;

            if (DistanceBetween(&extra->player->pos, &collider->pos) < 2.2f + reach) {
                HitBonusBubble(collider, extra->player, &collider->pos);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(extra->owner, scene->frameDt);
    if (MoveFlyingWhaleOwner(scene, actor, extra, scene->frameDt) == 0) {
        EndFlyingWhaleRun(scene, actor, extra);
    }
    if (extra->flags & FLYING_WHALE_FLAG_HOLD_SOUND) {
        CarryFlyingWhalePlayer(actor, extra, GetCarriedPlayer(extra));
    }
}
