#include <dolphin/types.h>
#include <stddef.h>

#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/ModelNodeDraw.h"
#include "game/TrigPoly.h"
#include "game/Mtx44.h"
#include "game/ParticleBlades.h"
#include "game/Slimy.h"
#include "game/BurstPool.h"
#include "game/AlignedMtx44.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/mtx.h"
#include "game/ShapeRecord.h"


#include "game/Actor.h"
#include "game/MathConstants.h"

#include "game/ActorAlloc.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SoundPlayback.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SlimyExtraData.h"
#include "game/ShapeSkinning.h"
#include "game/AnimationNodeState.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/FastSqrt.h"
#include "game/ActorMovement.h"
#include "game/OctreeCollision.h"
#include "game/DolphinRuntimeState.h"
#include "game/KeroVM.h"
#include "game/ActorCode.h"
#include "game/ActorTreeOps.h"
#include "game/GetSceneTextureId.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ActorSlots.h"
#include "game/macros.h"
#include "game/SpunQuadCorners.h"
#include "game/AlphaBlend.h"
#include "game/SfxIds.h"

static f32 DecayRelease(f32 t, f32 dt);

/* How far a vertex at `height` bends: rising from 0 at the ground to
 * `amount` at `peak`, then back to 0 at 15. */
static inline f32 PullBend(f32 height, f32 peak, f32 amount) {
    f32 weight;

    if (height <= 0.0f) {
        return 0.0f;
    }
    if (height <= peak) {
        weight = height / peak;
    } else {
        weight = (height < 15.0f && peak < 15.0f) ? (15.0f - height) / (15.0f - peak) : 0.0f;
    }
    return amount * weight;
}

/* Writes `pos` bent along (pullX, pullZ) by PullBend, through the caller's
 * `bend`, `x` and `z`. */
#define WRITE_PULLED_POSITION(pos, peak, amount, pullX, pullZ)                    \
    do {                                                                          \
        bend = PullBend((pos)->y, (peak), (amount));                              \
        x = (pullX) * bend + (pos)->x;                                            \
        z = (pullZ) * bend + (pos)->z;                                            \
        GXPosition3f32(x, (pos)->y, z);                                           \
    } while (0)

/* Sends the corner at `entry`: its pulled position from `verts[entry[0]]`, its
 * normal index entry[0] and its texture-coordinate index entry[1]. Uses the
 * caller's bend, x and z like WRITE_PULLED_POSITION. */
#define SEND_PULLED_UV_CORNER(verts, entry, peak, amount, pullX, pullZ)           \
    do {                                                                          \
        WRITE_PULLED_POSITION(&(verts)[(entry)[0]].pos, peak, amount, pullX, pullZ); \
        GXNormal1x16((entry)[0]);                                                 \
        GXTexCoord1x16((entry)[1]);                                               \
    } while (0)

/* SEND_PULLED_UV_CORNER for corners without texture coordinates. */
#define SEND_PULLED_CORNER(verts, entry, peak, amount, pullX, pullZ)              \
    do {                                                                          \
        WRITE_PULLED_POSITION(&(verts)[(entry)[0]].pos, peak, amount, pullX, pullZ); \
        GXNormal1x16((entry)[0]);                                                 \
    } while (0)

/* SEND_PULLED_UV_CORNER for vertices that carry their own texture
 * coordinates: one index, entry[0], for position, normal and texture
 * coordinate. */
#define SEND_PULLED_TEX_CORNER(verts, entry, peak, amount, pullX, pullZ)          \
    do {                                                                          \
        WRITE_PULLED_POSITION(&(verts)[(entry)[0]].pos, peak, amount, pullX, pullZ); \
        GXNormal1x16((entry)[0]);                                                 \
        GXTexCoord1x16((entry)[0]);                                               \
    } while (0)

/* Writes `pos` sunk into the dent around (centerX, centerZ): `depth` at its
 * middle, shallower toward its edges, and nothing 0.69 or more away on
 * either axis. */
static inline void WriteDentedPosition(Vec *pos, f32 centerX, f32 centerZ, f32 depth) {
    f32 dz;
    f32 z;
    f32 d;
    f32 dx;
    f32 x = pos->x;
    f32 dent;
    s32 outside;

    d = x - centerX;
    d = ABS(d);
    z = pos->z;
    dx = (10.0f / 3.0f) * d;
    d = z - centerZ;
    d = ABS(d);
    dz = (10.0f / 3.0f) * d;
    outside = dx > 2.3f || dz > 2.3f;
    if (outside) {
        dent = 0.0f;
    } else {
        dent = depth * ((2.3f - dx) * (2.3f - dz));
    }
    GXPosition3f32(x, pos->y - dent, z);
}

/* Shows `actor` in place of its copy and drops the callbacks of its child. */
static inline void ShowSlimyBody(Actor *actor, SlimyBody *body) {
    Actor *copy = body->copy;
    AnimationNodeState *childExtra = body->child->extraData;

    childExtra->u.frames.onFrame = NULL;
    childExtra->u.frames.onFrameArg = NULL;
    actor->flags &= ~ACTOR_FLAG_HIDDEN;
    copy->flags |= ACTOR_FLAG_HIDDEN;
}

/* Whether `player` is on `actor`'s top: less than 0.2 above it and within
 * 2.3 of it across. Sets `actor`'s pull limit to 0.2 on the way. */
static inline s32 IsPlayerOnSlimy(Actor *player, Actor *actor) {
    if (player == NULL) {
        return 0;
    } else if (actor == NULL) {
        return 0;
    } else {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;
        f32 dy = player->pos.y - actor->pos.y;
        SlimyExtraData *actorExtra = actor->extraData;
        f32 dist;
        s32 reached;

        actorExtra->body.pullLimit = 0.2f;
        dist = FastSqrt(dx * dx + dz * dz);
        if (actorExtra->body.pullLimit < 0.0f) {
            actorExtra->body.pullLimit = 0.0f;
        }
        reached = 0;
        if (dy < 0.2f && dist < 2.3f) {
            reached = 1;
        }
        return reached != 0;
    }
}

/* Whether `player` is within the pull reach of `actor`: 2.1 across at its
 * height, narrowing to none 0.6 above it. */
static inline s32 IsPlayerInPullReach(Actor *player, Actor *actor) {
    if (player == NULL) {
        return 0;
    } else if (actor == NULL) {
        return 0;
    } else {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;
        f32 dy = player->pos.y - actor->pos.y;
        f32 dist = FastSqrt(dx * dx + dz * dz);
        f32 radius;

        if (dy > 0.6f) {
            radius = -0.0f;
        } else if (dy < 0.0f) {
            radius = -0.0f;
        } else {
            radius = 2.1f - ((1.5f * dy) / 0.6f);
        }
        if (dist < radius) {
            return 1;
        } else {
            return 0;
        }
    }
}

/* Whether `player` is within the hold reach of `actor`, a radius that
 * depends on how far above it the player is (none above 5.8). */
static inline s32 IsPlayerInHoldReach(Actor *player, Actor *actor) {
    if (player == NULL) {
        return 0;
    } else if (actor == NULL) {
        return 0;
    } else {
        f32 dx = player->pos.x - actor->pos.x;
        f32 dz = player->pos.z - actor->pos.z;
        f32 dy = player->pos.y - actor->pos.y;
        f32 dist = FastSqrt(dx * dx + dz * dz);
        f32 radius;

        if (dy > 5.8f) {
            radius = -0.0f;
        } else if (dy < 0.0f) {
            radius = -0.0f;
        } else if (dy < 0.9f) {
            radius = 0.45f;
        } else if (dy > 5.2f) {
            radius = 0.95f - ((0.36f * (dy - 5.2f)) / 0.6f);
        } else if (dy > 3.7f) {
            radius = 0.95f;
        } else {
            radius = 0.45f + ((0.5f * (dy - 0.9f)) / 2.8f);
        }
        if (dist < radius) {
            return 1;
        } else {
            return 0;
        }
    }
}

/**
 * @note Address: 0x80036EC0
 * @note Size: 0x278
 * @note Match: 100%
 *
 * Makes `owner` a Slimy (actor code 6, Bottle Cap #30). It gets a copy of itself (flagged 0x40, the
 * 0x60000000 flags cleared) and a child with a shape record buffer, and `slots` (two
 * rows of seven g_actorTable indices, then the texture's) is turned into the
 * shape indices and texture id the actor cycles through. `eventIndex` is kept.
 */
Actor *InitSlimy(Actor *owner, SlimySlots *slots, s32 eventIndex) {
    Actor *copy = AllocActor(ACTOR_TYPE_SHAPE, owner, -1);
    Actor *child;
    SlimyExtraData *extra;
    SlimyBody *body;
    s32 i;
    s32 j;

    copy->extentMin = owner->extentMin;
    copy->extentMax = owner->extentMax;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags |= ACTOR_FLAG_HIDDEN;
    copy->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED);
    copy->shapeIndex = owner->shapeIndex;
    child = AllocShapeFramesAnimation(copy);
    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_SLIMY);
    extra = owner->extraData;
    body = &extra->body;
    body->copy = copy;
    body->child = child;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            body->frames[i][j] = g_actorTable[slots->frames[i][j] - 1]->shapeIndex;
        }
    }
    body->texture = GetSceneTextureId(ActorInSlot(slots->texture)->shapeIndex);
    body->state = SLIMY_STATE_WAIT_ON_TOP;
    body->eventIndex = eventIndex;
    owner->drawKindByte = 2;
    owner->shapeIndex = body->frames[0][0];
    body->pull = 0.0f;
    body->randomizeLaunch = 0;
    body->launchSpeed = 1.5f;
    body->launchAngle = -1.0f;
    body->speedSpread = 0.0f;
    body->directionSpread = 0.0f;
    body->angleSpread = 0.0f;
    body->bounceSpeed = 5.0f;
    return owner;
}

/**
 * @note Address: 0x80036EAC
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeSlimy;
 * reached through g_keroNatives.
 */
void PauseSlimy(Actor *actor) {
    SlimyExtraData *extraData = actor->extraData;
    extraData->body.pauseCount += 1;
}

/**
 * @note Address: 0x80036E98
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseSlimy;
 * reached through g_keroNatives.
 */
void ResumeSlimy(Actor *actor) {
    SlimyExtraData *extraData = actor->extraData;
    extraData->body.pauseCount -= 1;
}

/**
 * @note Address: 0x80036E50
 * @note Size: 0x48
 * @note Match: 100%
 *
 * The AnimationFrames callback AnimateSlimyToSecondPose installs on the child
 * (onFrameArg is the Slimy actor): clears the child's callback, clears
 * flag 0x40 on the actor and sets it on the copy, sets body.state to 7 and the
 * actor's shape to frames[0][2]. The leading parameter is unused.
 */
void OnSlimySecondPoseReached(AnimationFrames *seq, void *data) {
    Actor *actor = data;
    SlimyExtraData *sub = actor->extraData;
    Actor *child = sub->body.child;
    Actor *other = sub->body.copy;
    AnimationNodeState *inner;

    inner = child->extraData;
    inner->u.frames.onFrame = NULL;
    inner->u.frames.onFrameArg = NULL;

    actor->flags &= ~ACTOR_FLAG_HIDDEN;
    other->flags |= ACTOR_FLAG_HIDDEN;

    sub->body.state = SLIMY_STATE_WAIT_REACH;
    actor->shapeIndex = sub->body.frames[0][2];
}

/**
 * @note Address: 0x80036DFC
 * @note Size: 0x54
 * @note Match: 100%
 *
 * The AnimationFrames callback AnimateSlimyToFirstPose installs on the child
 * (onFrameArg is the Slimy actor): clears the child's callback, clears flag
 * 0x40 on the actor and sets it on the copy, resets body.state to 0, sets the actor's
 * low 0x1B bits to 2 and its shape to the first pose's first frame. The
 * leading parameter is unused.
 */
void OnSlimyFirstPoseReached(AnimationFrames *seq, void *data) {
    Actor *actor = data;
    SlimyBody *body = &((SlimyExtraData *) actor->extraData)->body;
    AnimationNodeState *childExtra = body->child->extraData;
    Actor *copy = body->copy;

    childExtra->u.frames.onFrame = NULL;
    childExtra->u.frames.onFrameArg = NULL;

    actor->flags &= ~ACTOR_FLAG_HIDDEN;
    copy->flags |= ACTOR_FLAG_HIDDEN;

    body->state = SLIMY_STATE_WAIT_ON_TOP;
    actor->drawKindByte = 2;
    actor->shapeIndex = body->frames[0][0];
}

/**
 * @note Address: 0x80036C98
 * @note Size: 0x164
 * @note Match: 100%
 *
 * A AnimationFrames callback (onFrameArg is the Slimy actor): raises the
 * level's player by a fixed amount above `actor`, starts the actor's event
 * 0xD from body.eventIndex, shows the copy and hides `actor` (ACTOR_FLAG_HIDDEN), restarts the
 * child's frame sequence with eight entries from the pose shapes, clears
 * the child's callback and sets its short field 0x28 to 1. The leading
 * parameter is unused (as in OnSlimySecondPoseReached).
 */
void LiftFrogOntoSlimy(AnimationFrames *seq, void *arg) {
    SlimyExtraData *extra;
    Actor *player;
    Actor *first;
    AnimationNodeState *secondExtra;
    Actor *second;
    Actor *actor = arg;

    extra = actor->extraData;

    player = g_levelData->player;
    player->pos.y = 4.0f + actor->pos.y;
    extra->body.state = SLIMY_STATE_DIGEST_3;
    extra->body.stateTimer = 3.0f;
    StartKeroFiberAt(g_scene->vm, extra->body.eventIndex, (s32) actor, SLIMY_EVENT_DIGEST);
    first = extra->body.copy;
    second = extra->body.child;
    secondExtra = second->extraData;
    first->flags &= ~ACTOR_FLAG_HIDDEN;
    actor->flags |= ACTOR_FLAG_HIDDEN;
    ResetAnimationPlayback(second);
    AppendAnimationFrame(second, extra->body.frames[0][2], 2.8333333f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][4], 0.16666667f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][4], 0.06666667f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][5], 0.16666667f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][6], 0.13333334f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][5], 0.23333333f, 3);
    AppendAnimationFrame(second, extra->body.frames[1][5], 0.4f, 3);
    AppendAnimationFrame(second, extra->body.frames[0][2], 0.0f, 3);
    secondExtra->u.frames.onFrame = NULL;
    SetAnimationFramesRepeats(second, 1);
}

/**
 * @note Address: 0x80036A24
 * @note Size: 0x274
 * @note Match: 100%
 *
 * State handler of TickSlimy for SLIMY_STATE_WAIT_ON_TOP: the same reach test as
 * TickSlimyTryGrabResting, but a player in reach is grabbed at once (PRESSED when the
 * byte at +0x44 of its extra data is clear, else SINKING).
 */
void TickSlimyTryGrab(Scene *scene, Actor *actor, SlimyBody *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        near = IsPlayerOnSlimy(player, actor);
        if (near) {
            ModelExtraData *playerExtra = player->extraData;

            body->grabVecX = player->pos.x - actor->pos.x;
            body->grabVecZ = player->pos.z - actor->pos.z;
            body->pull = (actor->pos.y + body->pullLimit) - player->pos.y;
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            }
            {
                f32 az = body->grabVecZ;
                f32 ax = body->grabVecX;
                f32 hx = actor->rot[2].x;
                f32 hz = actor->rot[2].z;

                body->pullZ = az * hz + ax * hx;
                body->pullX = ax * hz - az * hx;
            }
            if (playerExtra->poseRepeats == 0) {
                playerExtra->pose = MOVEMENT_POSE_CARRIED;
                body->state = SLIMY_STATE_PRESSED;
                body->holdingPlayer = 1;
                PlaySfxAtPositionB(SFX_SLIMY_GRAB, &actor->pos, 20.0f);
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_PRESS);
                return;
            }
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            } else if (body->pull > body->pullLimit) {
                body->pull = body->pullLimit;
            }
            playerExtra->pose = MOVEMENT_POSE_CARRIED;
            body->holdingPlayer = 1;
            playerExtra->flags |= MODEL_PIN_ROOT;
            SwitchAnimChannel(player, 0);
            body->unused4C = 1.5f;
            body->state = SLIMY_STATE_SINKING;
            body->stateTimer = 0.5f;
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_SINK);
        }
    }
}

/* Enters state `next` with the body shown, starting its event fiber at
 * step `step`. */
static inline void EnterSlimyState(SlimyBody *body, s32 next, Actor *actor, s32 step) {
    body->state = next;
    ShowSlimyBody(actor, body);
    StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, step);
}

/**
 * @note Address: 0x800367B4
 * @note Size: 0x270
 * @note Match: 100%
 *
 * State handler of TickSlimy for SLIMY_STATE_WAIT_ON_TOP_RESTING: with no player the actor
 * goes back to WAIT_ON_TOP and the callbacks of its child are dropped; otherwise
 * it tests whether the player is within reach (a flat radius of 2.3 and a
 * height of at most 0.2 above it) and starts the grab.
 */
void TickSlimyTryGrabResting(Scene *scene, Actor *actor, SlimyBody *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player == NULL) {
        EnterSlimyState(body, SLIMY_STATE_WAIT_ON_TOP, actor, SLIMY_EVENT_RESET);
        return;
    }
    near = IsPlayerOnSlimy(player, actor);
    if (near) {
        ModelExtraData *playerExtra = player->extraData;

        body->grabVecX = player->pos.x - actor->pos.x;
        body->grabVecZ = player->pos.z - actor->pos.z;
        body->pull = (actor->pos.y + body->pullLimit) - player->pos.y;
        if (body->pull < 0.0f) {
            body->pull = 0.0f;
        }
        {
            f32 az = body->grabVecZ;
            f32 ax = body->grabVecX;
            f32 hx = actor->rot[2].x;
            f32 hz = actor->rot[2].z;

            body->pullZ = az * hz + ax * hx;
            body->pullX = ax * hz - az * hx;
        }
        if (playerExtra->pose == MOVEMENT_POSE_RESTING) {
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            } else if (body->pull > body->pullLimit) {
                body->pull = body->pullLimit;
            }
            playerExtra->pose = MOVEMENT_POSE_CARRIED;
            body->holdingPlayer = 1;
            playerExtra->flags |= MODEL_PIN_ROOT;
            SwitchAnimChannel(player, 0);
            body->unused4C = 1.5f;
            body->state = SLIMY_STATE_SINKING;
            body->stateTimer = 0.5f;
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_SINK);
        }
    }
}

/**
 * @note Address: 0x800363A8
 * @note Size: 0x40C
 * @note Match: 100%
 *
 * State handler of TickSlimy: while the level has a player and no
 * input lock, tests whether the player is within a flat radius that depends
 * on how far above `actor` it is, first for the grab (PULLING_IN) and then
 * for the second test that turns `actor` towards the player (SWALLOW).
 */
void TickSlimyTryPull(Scene *scene, Actor *actor, SlimyBody *body) {
    ModelExtraData *heldExtra;
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        ModelExtraData *playerExtra = player->extraData;
        s32 near;

        near = IsPlayerInPullReach(player, actor);
        if (near) {
            playerExtra->pose = MOVEMENT_POSE_CARRIED;
            body->state = SLIMY_STATE_PULLING_IN;
            body->stateTimer = 0.5f;
            body->holdingPlayer = 1;
            PlaySfxAtPositionB(SFX_SLIMY_GRAB, &actor->pos, 20.0f);
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_PULL_IN);
            return;
        }
        near = IsPlayerInHoldReach(player, actor);
        if (near) {
            f32 dx = actor->pos.x - player->pos.x;
            f32 dz = actor->pos.z - player->pos.z;
            f32 inv = FastInvSqrt(dx * dx + dz * dz);

            body->holdDirX = dx * inv;
            body->holdDirZ = dz * inv;
            heldExtra = player->extraData;
            actor->shapeIndex = body->frames[0][2];
            heldExtra->pose = MOVEMENT_POSE_CARRIED;
            body->holdingPlayer = 1;
            body->state = SLIMY_STATE_SWALLOW;
            body->pull = 0.0f;
            body->bounce = 0.0f;
            body->heldPlayerX = player->pos.x;
            body->heldPlayerZ = player->pos.z;
            body->grabVecX = player->rot[2].x;
            body->grabVecZ = player->rot[2].z;
            {
                f32 az = body->grabVecZ;
                f32 ax = body->grabVecX;
                f32 hx = actor->rot[2].x;
                f32 hz = actor->rot[2].z;

                body->pullZ = az * hz + ax * hx;
                body->pullX = ax * hz - az * hx;
            }
            body->pullHeight = player->pos.y - actor->pos.y;
            ShowSlimyBody(actor, body);
            PlaySfxAtPositionB(SFX_SLIMY_PULL, &actor->pos, 20.0f);
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_SWALLOW);
        }
    }
}

/* Puts the player above the slimy and launches it, with a random spread on the direction, speed
 * and angle when the slimy randomizes its launches. The player and the scratch values are the
 * caller's locals. */
static inline void LaunchPlayerFromSlimy(Actor **player, SlimyBody *body, Actor *actor, ModelExtraData **extraData7, MotionSweep **sweep2, f32 *sinAngle, f32 *cosAngle, f32 *launchDirZ2, f32 *launchDirX2) {
    f32 savedAngle;
    f32 savedSpeed;

    *player = g_levelData->player;
    body->state = SLIMY_STATE_SPIT_WAIT;
    (*player)->pos.y = (6.8f + actor->pos.y);
    (*player)->flags = ((*player)->flags & ~ACTOR_FLAG_HIDDEN);
    savedAngle = body->launchAngle;
    savedSpeed = body->launchSpeed;
    if (body->randomizeLaunch != 0) {
        *extraData7 = (*player)->extraData;
        *sweep2 = (*extraData7)->sweep;
        SinCosPoly(sinAngle, cosAngle, RANDOM_SPREAD(body->directionSpread));
        *launchDirZ2 = body->launchDirZ;
        *launchDirX2 = body->launchDirX;
        (*sweep2)->anchor.x = ((*launchDirX2 * *cosAngle) - (*launchDirZ2 * *sinAngle));
        (*sweep2)->anchor.y = 0.0f;
        (*sweep2)->anchor.z = ((*launchDirZ2 * *cosAngle) + (*launchDirX2 * *sinAngle));
        savedSpeed += RANDOM_SPREAD(body->speedSpread);
        savedAngle += RANDOM_SPREAD(body->angleSpread);
    }
    ResetWalkerForLaunch(*player, 0, savedSpeed, savedAngle);
}

/* SLIMY_STATE_HELD: holds the player while it stays on the Slimy; lets go (WAIT_ON_TOP_RESTING)
 * when it leaves, or resets when there is no player. */
static inline void TickSlimyHeld(Scene *scene, Actor *actor, SlimyBody *body) {
    f32 dt = scene->frameDt;
    Actor *player;
    s32 inRange;

    player = g_levelData->player;
    if (player == NULL) {
        EnterSlimyState(body, SLIMY_STATE_WAIT_ON_TOP, actor, SLIMY_EVENT_RESET);
    } else {
        body->stateTimer -= dt;
        inRange = IsPlayerOnSlimy(player, actor);
        if (inRange == 0) {
            body->stateTimer = 0.0f;
            body->pull = 0.0f;
            body->state = SLIMY_STATE_WAIT_ON_TOP_RESTING;
            ShowSlimyBody(actor, body);
            PlaySfxAtPositionB(SFX_SLIMY_APPEAR, &actor->pos, 20.0f);
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_RESTING_ON_TOP);
        } else {
            body->pull -= 0.2f * body->pull;
        }
    }
}

/* SLIMY_STATE_PULLED: waits while the player stays within pull reach; moves on to
 * WAIT_REACH_AGAIN when it leaves, or to WAIT_REACH when there is no player. */
static inline void TickSlimyPulled(Actor *actor, SlimyBody *body) {
    Actor *player;
    s32 inRange;

    player = g_levelData->player;
    if (player == NULL) {
        body->state = SLIMY_STATE_WAIT_REACH;
        StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_RESET_AFTER_PULL);
    } else {
        inRange = IsPlayerInPullReach(player, actor);
        if (inRange == 0) {
            body->state = SLIMY_STATE_WAIT_REACH_AGAIN;
            StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_OUT_OF_PULL_REACH);
        }
    }
}

/**
 * @note Address: 0x80035650
 * @note Size: 0xD58
 * @note Match: 100%
 *
 * Per-frame update of a Slimy (code 6) actor while its pause byte
 * (body.pauseCount) is clear: a switch on its state (a SlimyState). Most states count
 * a timer (body.stateTimer) down by the frame time, move to the next state once
 * it runs out or the player leaves the reach tests (IsPlayerOnSlimy,
 * IsPlayerInPullReach, IsPlayerInHoldReach), and start the matching script
 * entry with StartKeroFiberAt. WAIT_ON_TOP, WAIT_ON_TOP_RESTING and WAIT_REACH_BOUNCED
 * run TickSlimyTryGrab, TickSlimyTryGrabResting and TickSlimyTryPull. UNUSED_11,
 * SWALLOW_ANIM and UNUSED_21 have no body of their own.
 */
s32 TickSlimy(Scene *scene, Actor *actor) {
    Actor *player;
    f32 height; /* the ground height from FindNearestNodeAndStoreResult, or the pull before this frame's */
    f32 pullStep; /* also receives the ground height from FindNearestNodeAndStoreResult */
    f32 sinAngle;
    f32 cosAngle;
    f32 pullAmount;
    f32 pull4;
    f32 maxPull;
    f32 pull6;
    f32 launchDirZ2;
    f32 launchDirX2;
    s32 inRange2;
    s32 inRange3;
    MotionSweep *sweep2;
    SlimyBody *body;
    Actor *child3;
    AnimationNodeState *extraData2;
    Actor *child2;
    ModelExtraData *extraData7;
    Actor *copy2;
    Actor *copy6;
    MotionSweep *playerSweep;

    body = &((SlimyExtraData *) actor->extraData)->body;
    if (body->pauseCount == 0) {
        switch (body->state) {
        case SLIMY_STATE_WAIT_ON_TOP:
            TickSlimyTryGrab(scene, actor, body);
            break;
        case SLIMY_STATE_SINKING:
            player = g_levelData->player;
            body->stateTimer = (body->stateTimer - scene->frameDt);
            if (body->stateTimer < 0.0f) {
                body->stateTimer = 1.0f;
                if (FindNearestNodeAndStoreResult(g_scene->octree, &player->pos, &height) != 0) {
                    player->pos.y = height;
                }
                ResetWalkerForLaunch(player, 0, 2.0f, -1.0f);
                child3 = body->child;
                copy2 = body->copy;
                body->state = SLIMY_STATE_UNUSED_21;
                copy2->flags = (copy2->flags & ~ACTOR_FLAG_HIDDEN);
                actor->flags = (actor->flags | ACTOR_FLAG_HIDDEN);
                ResetAnimationPlayback(child3);
                AppendAnimationFrame(child3, body->frames[0][0], 0.2f, 3);
                AppendAnimationFrame(child3, body->frames[0][4], 0.1f, 3);
                AppendAnimationFrame(child3, body->frames[0][3], 0.2f, 3);
                AppendAnimationFrame(child3, body->frames[0][0], 0.0f, 3);
                SetAnimationFramesRepeats(child3, 1);
                body->state = SLIMY_STATE_HELD;
                body->holdingPlayer = 0U;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_LET_OUT);
            } else {
                height = body->pull;
                body->pull = 2.0f * (body->pullLimit * body->stateTimer);
                player->pos.y += (body->pull - height);
            }
            break;
        case SLIMY_STATE_HELD:
            TickSlimyHeld(scene, actor, body);
            break;
        case SLIMY_STATE_WAIT_ON_TOP_RESTING:
            TickSlimyTryGrabResting(scene, actor, body);
            break;
        case SLIMY_STATE_PRESSED:
            pullAmount = scene->frameDt * body->pullLimit;
            player = g_levelData->player;
            pullStep = pullAmount;
            pull4 = body->pull;
            maxPull = body->pullLimit;
            if ((pullAmount + pull4) >= maxPull) {
                inRange2 = 1;
                pullStep = maxPull - pull4;
            } else {
                inRange2 = 0;
            }
            body->pull = (body->pull + pullStep);
            player->pos.y = (player->pos.y - pullStep);
            if (inRange2 != 0) {
                if (FindNearestNodeAndStoreResult(g_scene->octree, &player->pos, &pullStep) != 0) {
                    player->pos.y = pullStep;
                }
                ResetWalkerForLaunch(player, 0, body->bounceSpeed, -1.0f);
                body->holdingPlayer = 0U;
                body->stateTimer = 1.0f;
                body->state = SLIMY_STATE_SETTLING;
                PlaySfxAtPositionB(SFX_SLIMY_APPEAR, &actor->pos, 20.0f);
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_BOUNCE_OFF);
            }
            break;
        case SLIMY_STATE_SETTLING:
            body->pull -= 0.3f * body->pull;
            if (body->pull < 0.01f) {
                EnterSlimyState(body, SLIMY_STATE_WAIT_ON_TOP_AGAIN, actor, SLIMY_EVENT_SETTLED);
            }
            break;
        case SLIMY_STATE_WAIT_ON_TOP_AGAIN:
            if (g_levelData->player == NULL) {
                EnterSlimyState(body, SLIMY_STATE_WAIT_ON_TOP, actor, SLIMY_EVENT_RESET_AFTER_SETTLE);
            } else {
                TickSlimyTryGrab(scene, actor, body);
            }
            break;
        case SLIMY_STATE_WAIT_REACH:
            TickSlimyTryPull(scene, actor, body);
            break;
        case SLIMY_STATE_SWALLOW:
            player = g_levelData->player;
            player->flags = (player->flags | ACTOR_FLAG_HIDDEN);
            body->bounce = 0.0f;
            body->state = SLIMY_STATE_SWALLOW_ANIM;
            copy6 = body->copy;
            child2 = body->child;
            extraData2 = child2->extraData;
            copy6->flags = (copy6->flags & ~ACTOR_FLAG_HIDDEN);
            actor->flags = (actor->flags | ACTOR_FLAG_HIDDEN);
            ResetAnimationPlayback(child2);
            AppendAnimationFrame(child2, body->frames[0][2], (1.0f / 30.0f), 3);
            AppendAnimationFrame(child2, body->frames[0][2], 0.0f, 3);
            extraData2->u.frames.onFrame = LiftFrogOntoSlimy;
            extraData2->u.frames.onFrameArg = actor;
            SetAnimationFramesRepeats(child2, 1);
            break;
        case SLIMY_STATE_BOUNCE: {
            f32 dt = scene->frameDt;

            player = g_levelData->player;
            if (player == NULL) {
                body->state = SLIMY_STATE_WAIT_REACH;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_RESET_AFTER_BOUNCE);
            } else {
                body->bounce = DecayRelease(body->bounce, dt);
                body->pull = ((player->pos.y - actor->pos.y) * (0.17241378f * (2.5f * (body->bounce * CosPoly(PI_F * (10.0f * (1.0f - body->bounce)))))));
                if (body->bounce <= 0.0f) {
                    body->bounce = 0.0f;
                    inRange3 = IsPlayerInHoldReach(player, actor);
                    if (inRange3 == 0) {
                        body->state = SLIMY_STATE_WAIT_REACH_BOUNCED;
                        StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_OUT_OF_HOLD_REACH);
                    }
                }
            }
            break;
        }
        case SLIMY_STATE_WAIT_REACH_BOUNCED:
            if (g_levelData->player == NULL) {
                body->state = SLIMY_STATE_WAIT_REACH;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_RESET_AFTER_BOUNCE);
            } else {
                TickSlimyTryPull(scene, actor, body);
            }
            break;
        case SLIMY_STATE_PULLING_IN:
            player = g_levelData->player;
            body->stateTimer = (body->stateTimer - scene->frameDt);
            if (body->stateTimer < 0.0f) {
                playerSweep = ((ModelExtraData *) player->extraData)->sweep;
                body->stateTimer = 0.0f;
                playerSweep->anchor.x = -playerSweep->anchor.x;
                playerSweep->anchor.z = -playerSweep->anchor.z;
                ResetWalkerForLaunch(player, 0, 2.0f, -0.7f);
                body->state = SLIMY_STATE_PULLED;
                body->holdingPlayer = 0U;
                PlaySfxAtPositionB(SFX_SLIMY_APPEAR, &actor->pos, 20.0f);
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_PULLED_BACK);
            }
            pull6 = body->pull;
            body->pull = (2.0f * (body->pullLimit * body->stateTimer));
            player->pos.y = (player->pos.y + (body->pull - pull6));
            break;
        case SLIMY_STATE_PULLED:
            TickSlimyPulled(actor, body);
            break;
        case SLIMY_STATE_WAIT_REACH_AGAIN:
            if (g_levelData->player == NULL) {
                body->state = SLIMY_STATE_WAIT_REACH;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_RESET_AFTER_PULL);
            } else {
                TickSlimyTryPull(scene, actor, body);
            }
            break;
        case SLIMY_STATE_DIGEST_3:
            body->stateTimer = (body->stateTimer - scene->frameDt);
            if (body->stateTimer <= 2.0f) {
                body->state = SLIMY_STATE_DIGEST_2;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_DIGEST_2S);
            }
            break;
        case SLIMY_STATE_DIGEST_2:
            body->stateTimer = (body->stateTimer - scene->frameDt);
            if (body->stateTimer <= 1.0f) {
                body->state = SLIMY_STATE_DIGEST_1;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_DIGEST_1S);
            }
            break;
        case SLIMY_STATE_DIGEST_1:
            body->stateTimer = (body->stateTimer - scene->frameDt);
            if (body->stateTimer <= 0.0f) {
                body->state = SLIMY_STATE_SPIT;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_SPIT);
            }
            break;
        case SLIMY_STATE_SPIT:
            LaunchPlayerFromSlimy(&player, body, actor, &extraData7, &sweep2, &sinAngle, &cosAngle, &launchDirZ2, &launchDirX2);
            body->holdingPlayer = 0U;
            break;
        case SLIMY_STATE_SPIT_WAIT:
            if (g_levelData->player == NULL) {
                body->state = SLIMY_STATE_WAIT_REACH;
                StartKeroFiberAt(g_scene->vm, body->eventIndex, (s32) actor, SLIMY_EVENT_SPIT_DONE);
            }
            break;
        case SLIMY_STATE_UNUSED_11:
        case SLIMY_STATE_SWALLOW_ANIM:
        case SLIMY_STATE_UNUSED_21:
            break;
        }
    }
    if (body->holdingPlayer != 0) {
        ((ModelExtraData *) g_levelData->player->extraData)->pose = MOVEMENT_POSE_CARRIED;
    }
    return 0;
}

/**
 * @note Address: 0x80035574
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * AnimateSlimyToFirstPose's twin for the other state (byte extraData+0x1C not 7): the
 * same hand-over with the history entries in the opposite order (ids from
 * +0x88, +0x8A and +0x8C with times 1/3, 1/6 and 0) and OnSlimySecondPoseReached as the
 * callback.
 */
void AnimateSlimyToSecondPose(Actor *actor) {
    SlimyExtraData *extra = actor->extraData;

    if (extra->body.state != SLIMY_STATE_WAIT_REACH) {
        AnimationNodeState *otherExtra;
        Actor *other = extra->body.child;
        Actor *first = extra->body.copy;

        otherExtra = other->extraData;

        extra->body.state = SLIMY_STATE_UNUSED_21;
        first->flags &= ~ACTOR_FLAG_HIDDEN;
        actor->flags |= ACTOR_FLAG_HIDDEN;
        ResetAnimationPlayback(other);
        AppendAnimationFrame(other, extra->body.frames[0][0], 0.33333334f, 3);
        AppendAnimationFrame(other, extra->body.frames[0][1], 0.16666667f, 3);
        AppendAnimationFrame(other, extra->body.frames[0][2], 0.0f, 3);
        otherExtra->u.frames.onFrame = OnSlimySecondPoseReached;
        otherExtra->u.frames.onFrameArg = actor;
        SetAnimationFramesRepeats(other, 1);
    }
}

/**
 * @note Address: 0x80035498
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * When the actor's state byte (extraData+0x1C) is not 0: sets it to 0x15,
 * drops the 0x40 flag of the actor at +0x80 and sets it on this one,
 * releases the actor at +0x84, gives that actor three history entries (ids
 * from +0x8C, +0x8A and +0x88 with kind 3 and times 1/6, 1/3 and 0),
 * installs OnSlimyFirstPoseReached as its callback with this actor as its owner
 * (extraData+0xC8/+0xCC) and sets its short field 0x28 to 1.
 */
void AnimateSlimyToFirstPose(Actor *actor) {
    SlimyExtraData *extra = actor->extraData;

    if (extra->body.state != SLIMY_STATE_WAIT_ON_TOP) {
        AnimationNodeState *otherExtra;
        Actor *other = extra->body.child;
        Actor *first = extra->body.copy;

        otherExtra = other->extraData;

        extra->body.state = SLIMY_STATE_UNUSED_21;
        first->flags &= ~ACTOR_FLAG_HIDDEN;
        actor->flags |= ACTOR_FLAG_HIDDEN;
        ResetAnimationPlayback(other);
        AppendAnimationFrame(other, extra->body.frames[0][2], 0.16666667f, 3);
        AppendAnimationFrame(other, extra->body.frames[0][1], 0.33333334f, 3);
        AppendAnimationFrame(other, extra->body.frames[0][0], 0.0f, 3);
        otherExtra->u.frames.onFrame = OnSlimyFirstPoseReached;
        otherExtra->u.frames.onFrameArg = actor;
        SetAnimationFramesRepeats(other, 1);
    }
}

/**
 * @note Address: 0x80035474
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Reads the actor's own extra-data +0x1C byte and returns 1 if it is >= 7,
 * else 0.
 */
s32 IsSlimyInSecondPose(void *actor) {
    SlimyExtraData *extraData = ((Actor *) actor)->extraData;
    u8 state = extraData->body.state;
    return state >= 7;
}

/**
 * @note Address: 0x800353D8
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Sets up the launch of a Slimy toward (targetX, targetZ) in x and z: the unit
 * direction from `outer` to that point, and the launch's speed, angles
 * (degrees in, radians stored, the first negated) and spreads. `outer` is
 * the Slimy actor, passed as a script word.
 */
void SetSlimyLaunchParams(s32 outer, f32 targetX, f32 targetZ, f32 speed, f32 angle, f32 directionSpread, f32 speedSpread, f32 angleSpread) {
    f32 dy = targetZ - ((Actor *) outer)->pos.z;
    f32 dx = targetX - ((Actor *) outer)->pos.x;
    SlimyExtraData *sub = ((Actor *) outer)->extraData;
    f32 scale = DEG_TO_RAD(1.0f);
    f32 rsqrt = FastInvSqrt(dx * dx + dy * dy);

    sub->body.launchDirX = dx * rsqrt;
    sub->body.launchDirZ = dy * rsqrt;
    sub->body.launchSpeed = speed;
    sub->body.launchAngle = scale * -angle;
    sub->body.speedSpread = speedSpread;
    sub->body.directionSpread = scale * directionSpread;
    sub->body.angleSpread = scale * angleSpread;
    sub->body.randomizeLaunch = 1;
}

static f32 DecayRelease(f32 t, f32 dt) {
    return t - 0.4f * dt;
}

/**
 * @note Address: 0x800353CC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Sets the Slimy's bounce speed (body.bounceSpeed, extra data +0x78).
 */
void SetSlimyBounceSpeed(Actor *actor, f32 value) {
    SlimyExtraData *extraData = actor->extraData;
    extraData->body.bounceSpeed = value;
}

/* How deep the slimy's body is pulled in. */
static inline f32 GetPullDepth(SlimyBody *body) {
    return body->pull;
}


/* Sends the corner at `entry`: its position from `verts[entry[0]]`, sunk into
 * the dent, its normal index entry[0] and its texture-coordinate index entry[1]. */
#define SEND_DENTED_UV_CORNER(verts, entry, centerX, centerZ, depth)             \
    do {                                                                          \
        WriteDentedPosition(&(verts)[(entry)[0]].pos, centerX, centerZ, depth);   \
        GXNormal1x16((entry)[0]);                                                 \
        GXTexCoord1x16((entry)[1]);                                               \
    } while (0)

/* SEND_DENTED_UV_CORNER for corners without texture coordinates. */
#define SEND_DENTED_CORNER(verts, entry, centerX, centerZ, depth)                \
    do {                                                                          \
        WriteDentedPosition(&(verts)[(entry)[0]].pos, centerX, centerZ, depth);   \
        GXNormal1x16((entry)[0]);                                                 \
    } while (0)

/* SEND_DENTED_UV_CORNER for vertices that carry their own texture
 * coordinates: one index, entry[0], for position, normal and texture
 * coordinate. */
#define SEND_DENTED_TEX_CORNER(verts, entry, centerX, centerZ, depth)            \
    do {                                                                          \
        WriteDentedPosition(&(verts)[(entry)[0]].pos, centerX, centerZ, depth);   \
        GXNormal1x16((entry)[0]);                                                 \
        GXTexCoord1x16((entry)[0]);                                               \
    } while (0)

/**
 * @note Address: 0x800343F8
 * @note Size: 0xFD4
 * @note Match: 100%
 *
 * DrawDepthSortedDraws' handler for render kind 2: draws `item`, a
 * primitive of a Slimy's (code 6) model, dented where the player stands on
 * it: each vertex sinks into a dent around the player's actor-local
 * position (pullX, pullZ), `pull` deep at the middle. Drawn like
 * DrawPulledShapePrimitive otherwise.
 */
s32 DrawDentedShapePrimitive(Actor *node, void *item) {
    f32 centerX, centerZ;
    ShapePrimitive *prim = item;
    SlimyBody *body = &((SlimyExtraData *) node->extraData)->body;
    s32 i;
    u16 quadCount;
    u16 triangleCount;
    u16 *indices;
    f32 depth = GetPullDepth(body);
    centerX = body->pullX;
    centerZ = body->pullZ;
    BindTexture(prim->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    if (!(prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
        u16 *stream;
        u16 *idx;
        ShapeSkinVertex *verts;

        verts = (ShapeSkinVertex *) prim->vertices;
        stream = (u16 *) (verts + prim->vertexCount);

        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
            s16 (*uvs)[2] = (s16 (*)[2]) stream;

            idx = (u16 *) (uvs + prim->uvCount);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);
            GXSetArray(GX_VA_TEX0, uvs, sizeof(*uvs));
            triangleCount = idx[0];
            quadCount = idx[1];
            idx += 2;
            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < triangleCount; i++) {
                    SEND_DENTED_UV_CORNER(verts, &idx[0], centerX, centerZ, depth);
                    SEND_DENTED_UV_CORNER(verts, &idx[2], centerX, centerZ, depth);
                    SEND_DENTED_UV_CORNER(verts, &idx[4], centerX, centerZ, depth);
                    idx += 6;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    SEND_DENTED_UV_CORNER(verts, &idx[0], centerX, centerZ, depth);
                    SEND_DENTED_UV_CORNER(verts, &idx[2], centerX, centerZ, depth);
                    SEND_DENTED_UV_CORNER(verts, &idx[4], centerX, centerZ, depth);
                    SEND_DENTED_UV_CORNER(verts, &idx[6], centerX, centerZ, depth);
                    idx += 8;
                }
                GXEnd();
            }
        } else {
            u16 triangleCount = stream[0];
            u16 quadCount = stream[1];

            stream += 2;

            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < triangleCount; i++) {
                    SEND_DENTED_CORNER(verts, &stream[0], centerX, centerZ, depth);
                    SEND_DENTED_CORNER(verts, &stream[1], centerX, centerZ, depth);
                    SEND_DENTED_CORNER(verts, &stream[2], centerX, centerZ, depth);
                    stream += 3;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    SEND_DENTED_CORNER(verts, &stream[0], centerX, centerZ, depth);
                    SEND_DENTED_CORNER(verts, &stream[1], centerX, centerZ, depth);
                    SEND_DENTED_CORNER(verts, &stream[2], centerX, centerZ, depth);
                    SEND_DENTED_CORNER(verts, &stream[3], centerX, centerZ, depth);
                    stream += 4;
                }
                GXEnd();
            }
        }
    } else {
        /* Texture coordinates in the vertices, set
         * with a 0x14 stride although the vertices are 0x18 bytes. */
        ShapeVertex *verts = prim->vertices;

        indices = (u16 *) (verts + prim->vertexCount);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_TEX0, &verts->u, sizeof(ShapeSkinVertex));
        triangleCount = indices[0];
        quadCount = indices[1];
        indices += 2;
        if ((s32) triangleCount > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
            for (i = 0; i < triangleCount; i++) {
                SEND_DENTED_TEX_CORNER(verts, &indices[0], centerX, centerZ, depth);
                SEND_DENTED_TEX_CORNER(verts, &indices[1], centerX, centerZ, depth);
                SEND_DENTED_TEX_CORNER(verts, &indices[2], centerX, centerZ, depth);
                indices += 3;
            }
            GXEnd();
        }
        if ((s32) quadCount > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
            for (i = 0; i < quadCount; i++) {
                SEND_DENTED_TEX_CORNER(verts, &indices[0], centerX, centerZ, depth);
                SEND_DENTED_TEX_CORNER(verts, &indices[1], centerX, centerZ, depth);
                SEND_DENTED_TEX_CORNER(verts, &indices[2], centerX, centerZ, depth);
                SEND_DENTED_TEX_CORNER(verts, &indices[3], centerX, centerZ, depth);
                indices += 4;
            }
            GXEnd();
        }
    }
    return 0;
}

/**
 * @note Match: 100%
 */
s32 DrawDentedShapePrimitiveFlagged(Actor *node, void *item) {

    return 0;

}

/**
 * @note Address: 0x80033380
 * @note Size: 0x1070
 * @note Match: 100%
 *
 * DrawDepthSortedDraws' handler for render kind 1: draws `item`, a
 * primitive of a Slimy's (code 6) model, bent toward the player who is
 * pulling it. Each vertex moves along the actor-local pull direction by
 * PullBend of its height: nothing at the ground, `pull` at the height the
 * player holds it (pullHeight), and nothing again at 15. Normals and
 * texture coordinates are drawn indexed from the primitive's arrays, with
 * the same three vertex layouts as DrawShapePrimitive.
 */
s32 DrawPulledShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    SlimyBody *body = &((SlimyExtraData *) node->extraData)->body;
    f32 amount = body->pull;
    f32 pullX = body->pullX;
    f32 pullZ = body->pullZ;
    f32 peak = body->pullHeight;
    s32 i;
    u16 quadCount;
    u16 triangleCount;
    u16 *indices;
    f32 bend;
    f32 x;
    f32 z;

    BindTexture(prim->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    if (!(prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
        u16 *stream;
        u16 *idx;
        ShapeSkinVertex *verts;

        verts = (ShapeSkinVertex *) prim->vertices;
        stream = (u16 *) (verts + prim->vertexCount);

        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
            s16 (*uvs)[2] = (s16 (*)[2]) stream;

            idx = (u16 *) (uvs + prim->uvCount);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);
            GXSetArray(GX_VA_TEX0, uvs, sizeof(*uvs));
            triangleCount = idx[0];
            quadCount = idx[1];
            idx += 2;
            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < triangleCount; i++) {
                    SEND_PULLED_UV_CORNER(verts, &idx[0], peak, amount, pullX, pullZ);
                    SEND_PULLED_UV_CORNER(verts, &idx[2], peak, amount, pullX, pullZ);
                    SEND_PULLED_UV_CORNER(verts, &idx[4], peak, amount, pullX, pullZ);
                    idx += 6;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    SEND_PULLED_UV_CORNER(verts, &idx[0], peak, amount, pullX, pullZ);
                    SEND_PULLED_UV_CORNER(verts, &idx[2], peak, amount, pullX, pullZ);
                    SEND_PULLED_UV_CORNER(verts, &idx[4], peak, amount, pullX, pullZ);
                    SEND_PULLED_UV_CORNER(verts, &idx[6], peak, amount, pullX, pullZ);
                    idx += 8;
                }
                GXEnd();
            }
        } else {
            u16 triangleCount = stream[0];
            u16 quadCount = stream[1];

            stream += 2;

            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < triangleCount; i++) {
                    SEND_PULLED_CORNER(verts, &stream[0], peak, amount, pullX, pullZ);
                    SEND_PULLED_CORNER(verts, &stream[1], peak, amount, pullX, pullZ);
                    SEND_PULLED_CORNER(verts, &stream[2], peak, amount, pullX, pullZ);
                    stream += 3;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    SEND_PULLED_CORNER(verts, &stream[0], peak, amount, pullX, pullZ);
                    SEND_PULLED_CORNER(verts, &stream[1], peak, amount, pullX, pullZ);
                    SEND_PULLED_CORNER(verts, &stream[2], peak, amount, pullX, pullZ);
                    SEND_PULLED_CORNER(verts, &stream[3], peak, amount, pullX, pullZ);
                    stream += 4;
                }
                GXEnd();
            }
        }
    } else {
        /* Texture coordinates in the vertices, set
         * with a 0x14 stride although the vertices are 0x18 bytes. */
        ShapeVertex *verts = prim->vertices;

        indices = (u16 *) (verts + prim->vertexCount);

        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_POS, verts, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_TEX0, &verts->u, sizeof(ShapeSkinVertex));
        triangleCount = indices[0];
        quadCount = indices[1];
        indices += 2;
        if ((s32) triangleCount > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
            for (i = 0; i < triangleCount; i++) {
                SEND_PULLED_TEX_CORNER(verts, &indices[0], peak, amount, pullX, pullZ);
                SEND_PULLED_TEX_CORNER(verts, &indices[1], peak, amount, pullX, pullZ);
                SEND_PULLED_TEX_CORNER(verts, &indices[2], peak, amount, pullX, pullZ);
                indices += 3;
            }
            GXEnd();
        }
        if ((s32) quadCount > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
            for (i = 0; i < quadCount; i++) {
                SEND_PULLED_TEX_CORNER(verts, &indices[0], peak, amount, pullX, pullZ);
                SEND_PULLED_TEX_CORNER(verts, &indices[1], peak, amount, pullX, pullZ);
                SEND_PULLED_TEX_CORNER(verts, &indices[2], peak, amount, pullX, pullZ);
                SEND_PULLED_TEX_CORNER(verts, &indices[3], peak, amount, pullX, pullZ);
                indices += 4;
            }
            GXEnd();
        }
    }
    return 0;
}

/**
 * @note Match: 100%
 */
s32 DrawPulledShapePrimitiveFlagged(Actor *node, void *item) {

    return 0;

}

/* The render state DrawParticleTexturedQuads draws with: no fog or
 * lighting, `owner`'s texture, blended over what is there. Returns whether
 * fog was on. */
static inline s32 SetSlimyParticleBlendState(BurstPool *pool, SlimyExtraData *owner) {
    s32 fogWasOn;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
    if (fogWasOn != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    BindTexture(owner->body.texture);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    EnableAlphaBlend();
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (pool->flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return fogWasOn;
}

/**
 * @note Address: 0x80032EF8
 * @note Size: 0x480
 * @note Match: 100%
 *
 * g_particleItemDrawFns[14]: draws a filled BurstPool as textured quads,
 * one per live particle (age >= 0), in the particle's own color (quantized
 * through GQR2) and `size` either side of its position, turned by its
 * angle when that is nonzero. The quads are laid out by
 * GetInverseViewRotation's matrix, in the node's space when the pool's
 * `flags` has bit 0x20. The texture is the one at +0xA4 of the extra data
 * of the node's grandparent. Fog is switched off while drawing and back on
 * afterwards if it was on.
 */
void DrawParticleTexturedQuads(SceneView *view, Actor *node, void *item) {
    BurstPool *pool = item;
    AlignedMtx44 viewMtx;
    AlignedMtx44 worldMtx;
    s32 fogWasOn;
    f32 quad[4][3];
    GXColor color;
    f32 sinA;
    f32 cosA;
    s32 i;
    f32 corners[4][3];
    BurstParticle *p;

    if (pool->filled > 0) {
        GetInverseViewRotation(item, node, viewMtx.m);
        fogWasOn = SetSlimyParticleBlendState(pool, node->parent->parent->extraData);
        if (pool->flags & BURST_POOL_FLAG_FILLED) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = pool->particles;
        for (i = 0; i < pool->count; i++, p++) {
            if (p->age >= 0.0f) {
                color = QuantizedColor(p->values);
                if (p->random) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->random);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    SetSpunQuadCorners(quad, a, b);
                } else {
                    f32 size = p->size;

                    SetSpunQuadCorners(quad, size, size);
                }
                if (pool->flags & BURST_POOL_FLAG_FILLED) {
                    TransformPoint(&viewMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    viewMtx.m[3][0] = p->pos.x;
                    viewMtx.m[3][1] = p->pos.y;
                    viewMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(viewMtx.m, corners, quad, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(corners[0][0], corners[0][1], corners[0][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(corners[1][0], corners[1][1], corners[1][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(corners[2][0], corners[2][1], corners[2][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(corners[3][0], corners[3][1], corners[3][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(0.0f, 1.0f);
                GXEnd();
            }
        }
        if (fogWasOn) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}
