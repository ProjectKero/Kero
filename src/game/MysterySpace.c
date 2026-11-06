#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/DolphinRuntimeState.h"
#include "game/OctreeCollision.h"
#include "game/ProjectActorDecal.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Scene.h"
#include "game/MysterySpace.h"
#include "game/DistSqXZ.h"
#include <stddef.h>
#include "dolphin/mtx.h"
#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemList.h"
#include "game/DrawShapePrimitive.h"
#include "game/Mtx44.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/CameraMatrices.h"
#include "game/EasingAndBasis.h"
#include "game/SoundPlayback.h"
#include "game/CraneArmExtraData.h"
#include "game/KeroVM.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/PlainMtx44.h"
#include "game/ActorMovement.h"
#include "game/ParticleEffectPresets.h"
#include "perlin/noise.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/os/OSCache.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

Actor *g_gimmickModelActors[18];

/**
 * @note Address: 0x8007D4F0
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Same subtype-0x31 extra-data init as InitMysterySpace above, minus the
 * g_gimmickModelActors[0] template link and the trailing decal spawn - just sets
 * ctx->extentMinY (0x24) to the negated y-vs-nearest-node facing delta.
 *
 */
void InitMysterySpaceNoDecal(Actor *ctx, f32 radius) {
    MysterySpaceExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_MYSTERY_SPACE);
    extra = ctx->extraData;

    extra->radius = radius;
    extra->flags |= MYSTERY_SPACE_FLAG_ARMED;
    extra->mode = 0;
    extra->kind = 0;
    extra->model = g_gimmickModelActors[0];
    extra->home = ctx->pos;

    FindNearestNodeAndStoreResult(g_scene->octree, &ctx->pos.x, &extra->groundY);

    ctx->extentMin.y = -(ctx->pos.y - extra->groundY);
}

/**
 * @note Address: 0x8007D40C
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Initializes ctx's own subtype-0x31 extra data at ctx->extraData: sets
 * +0x2c to `radius`, ORs bit 0x1 into +0x22, clears +0x23/+0x21, records the
 * shared g_gimmickModelActors[0] template pointer at +0x24, copies ctx's own
 * position into +0x34/0x38/0x3c, resolves the nearest scene node
 * (FindNearestNodeAndStoreResult), computes a facing-angle delta from
 * ctx's own z minus the resolved node's own +0x40 (scaled by 1.05f,
 * negated) into ctx->0x24, links `link` into extra->0x48, and finally spawns
 * a marker decal slot on the scene.
 *
 */
void InitMysterySpace(Actor *ctx, Actor *link, f32 radius) {
    MysterySpaceExtraData *extra;
    f32 outDist;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_MYSTERY_SPACE);
    extra = ctx->extraData;

    extra->radius = radius;
    extra->flags |= MYSTERY_SPACE_FLAG_ARMED;
    extra->mode = 0;
    extra->kind = 0;
    extra->model = g_gimmickModelActors[0];
    extra->home = ctx->pos;

    FindNearestNodeAndStoreResult(g_scene->octree, &ctx->pos.x, &extra->groundY);

    outDist = extra->groundY;
    ctx->extentMin.y = -(ctx->pos.y - outDist);
    ((MysterySpaceExtraData *) ctx->extraData)->link = link;

    ProjectActorDecal(g_scene->octree, link, 1.05f * radius);
}

/**
 * @note Address: 0x8007D358
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Spawns 17 coded actor, one per slot at g_actorTable[0x12B + i]
 * (0x4AC / 4 == 0x12B), reading each slot's own sub-object's +0x14 u16 as
 * AllocActor's shapeIndex. Stores the new actor pointers into the shared
 * g_gimmickModelActors table (see SetMysterySpacePrize (game/MysterySpace.c)), gives each a
 * (9,9,9) scale, and OR's in flags 0x30000040.
 *
 */
void SpawnGimmickModels(void) {
    s32 i;

    for (i = 0; i < 17; i++) {
        Actor *model = g_actorTable[0x12B + i];
        Actor *actor = AllocActor(ACTOR_TYPE_SHAPE, 0, model->shapeIndex);

        g_gimmickModelActors[i] = actor;
        g_gimmickModelActors[i]->scale.x = 9.0f;
        g_gimmickModelActors[i]->scale.y = 9.0f;
        g_gimmickModelActors[i]->scale.z = 9.0f;
        g_gimmickModelActors[i]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_SCALED | ACTOR_FLAG_HIDDEN;
    }
}

/**
 * @note Address: 0x8007D334
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Gives the Mystery Space actor `actor` gimmick model `kind - 1` of the shared
 * g_gimmickModelActors table (MysterySpaceExtraData.model) and stores `kind` as
 * its kind. Sole caller: the script native OpSetMysterySpacePrize.
 */
void SetMysterySpacePrize(Actor *actor, s32 kind) {
    MysterySpaceExtraData *obj = actor->extraData;

    obj->model = g_gimmickModelActors[kind - 1];
    obj->kind = kind;
}

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the Mystery Space actor's kind (MysterySpaceExtraData +0x21, signed).
 */
s32 GetMysterySpaceKind(Actor *actor) {
    return ((MysterySpaceExtraData *) actor->extraData)->kind;
}

/**
 * @note Address: 0x8007D300
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Part of the Mystery Space cluster (between
 * GetMysterySpaceRadius (game/MysterySpace.c) and GetMysterySpaceKind (game/MysterySpace.c)).
 * Stores `value`'s low byte as the MysterySpaceExtraData mode; only when
 * `value == 1` does it ALSO set the actor's draw kind to 13 (0xD) - the
 * same 6-bit field InitWaterSplash sets (to 2 there).
 *
 * The low six bits of +0x1B are the node's draw kind (Actor.drawKind).
 */
void SetMysterySpaceBobMode(void *actor, s32 value) {
    MysterySpaceExtraData *extraData = ((Actor *) actor)->extraData;

    extraData->mode = value;
    if (value != 1) {
        return;
    }
    ((Actor *) actor)->drawKind = 0xD;
}

/**
 * @note Address: 0x8007D2F4
 * @note Size: 0xC
 * @note Match: 100%
 */
f32 GetMysterySpaceRadius(Actor *actor) {
    MysterySpaceExtraData *extraData = actor->extraData;
    return extraData->radius;
}

/**
 * @note Address: 0x8007D2A0
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Moves `dest` to a position built from the Mystery Space `source`'s extra
 * data: x and z from its home, y from groundY plus `lift`. Nothing happens if either actor is
 * NULL.
 */
void PlaceActorOnMysterySpace(Actor *source, Actor *dest, f32 lift) {
    if (source != NULL && dest != NULL) {
        MysterySpaceExtraData *extraData = source->extraData;
        Vec pos;

        pos.x = extraData->home.x;
        pos.y = extraData->groundY + lift;
        pos.z = extraData->home.z;
        dest->pos = pos;
    }
}

/* One corner of the string's ribbon as it is staged before being sent. */
typedef struct BalloonStringVertex {
    Vec pos;           /* 0x00 */
    S16Vec normal;     /* 0x0C */
    s16 normalW;       /* 0x12 */
    s16 u;             /* 0x14 */
    s16 v;             /* 0x16 */
} BalloonStringVertex;

/* The model offset of each gimmick kind from its Mystery Space (indexed by
 * kind - 1). */
Vec kGimmickModelOffsets[18] = {
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.3f, 0.0f },
    { 0.0f, 0.1f, 0.0f },
    { 0.0f, 0.0f, 0.1f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.1f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.2f, 0.0f },
    { 0.0f, -0.1f, 0.0f },
    { 0.0f, -0.4f, 0.0f },
};

/* The texture coordinates of the corners of a Mystery Space's balloon string
 * (DrawBalloonString); the fourth corner reads the entry of the third twice. */
s16 kBalloonStringUv[8] = {
    0x300, 0x000, 0x400, 0x000, 0x400, 0x400, 0x300, 0x400,
};

/* TickMysterySpace, MYSTERY_SPACE_STATE_WAITING. */
static inline void TickMysterySpaceWaiting(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    Actor *player = g_levelData->player;

    if ((extra->flags & MYSTERY_SPACE_FLAG_ARMED) && player != NULL) {
        CarriedExtraData *playerExtra = player->extraData;

        if (!(((CarriedExtraData *) player->extraData)->flags & CARRIED_FLAG_NO_PICKUP) && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) && playerExtra->kind == 6) {
            Vec probe;
            f32 radiusSq;

            probe.x = extra->home.x;
            probe.y = extra->groundY;
            probe.z = extra->home.z;
            radiusSq = extra->radius * extra->radius;
            if (SquareDistVec(&player->pos, &probe) <= 2.0f * radiusSq
                && DistSqXZ(&player->pos, &actor->pos) <= radiusSq) {
                StartActorEventFiber(actor, MYSTERY_SPACE_EVENT_GRAB, &extra->event);
                PlaySfxAtPositionB(SFX_MYSTERY_SPACE_GRAB, &actor->pos, 40.0f);
                GrabFrog(player, -1, 1);
                extra->target = player;
                extra->state = MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT;
            }
        }
    }
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT. */
static inline void TickMysterySpaceWaitGrabEvent(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    if (extra->event != NULL) {
        if (extra->event->waitFlags & KERO_WAIT_ENDED) {
            extra->event = NULL;
        }
    } else {
        StartActorEvent(actor, MYSTERY_SPACE_EVENT_GRABBED);
        extra->state = MYSTERY_SPACE_STATE_PAUSE;
    }
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_PAUSE. */
static inline void TickMysterySpacePause(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 0.5f) {
        extra->timer = 0.0f;
        extra->state = MYSTERY_SPACE_STATE_POP;
    }
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_POP. */
static inline void TickMysterySpacePop(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    Actor *burst;

    StartActorEvent(actor, MYSTERY_SPACE_EVENT_POP);
    PlaySfxAtPositionB(SFX_MYSTERY_SPACE_EVENT, &actor->pos, 20.0f);
    actor->flags |= ACTOR_FLAG_HIDDEN;
    extra->model->flags &= ~ACTOR_FLAG_HIDDEN;
    AddVec(&extra->model->pos, &actor->pos, &kGimmickModelOffsets[extra->kind - 1]);
    burst = GetLevelEffectActor(0);
    if (burst != NULL) {
        Vec delta;
        Vec offset;

        offset.x = 0.0f;
        offset.y = 0.2f;
        offset.z = 0.0f;
        ComputeNormalizedDelta(&delta, &g_scene->activeView->camera.eye, &actor->pos);
        ScaleAddVec(&offset, &delta, -0.2f, &offset);
        AddVec(&burst->pos, &actor->pos, &offset);
        burst->flags |= ACTOR_FLAG_ROTATED;
    }
    extra->timer = 0.0f;
    extra->state = MYSTERY_SPACE_STATE_SPIN;
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_SPIN. */
static inline void TickMysterySpaceSpin(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 4.0f) {
        extra->timer = 0.0f;
        extra->state = MYSTERY_SPACE_STATE_SPIN_DONE;
    } else {
        PlainMtx44 turn;

        if (extra->timer >= 1.3333334f && !(extra->flags & MYSTERY_SPACE_FLAG_POP_SOUND_PLAYED)) {
            PlaySfxAtPositionB(SFX_MYSTERY_SPACE_TURN, &actor->pos, 20.0f);
            extra->flags |= MYSTERY_SPACE_FLAG_POP_SOUND_PLAYED;
        }
        RotYToMtx44(turn.m, 1.0471976f * scene->frameDt);
        RotateVectors(turn.m, &extra->model->rot[0], &extra->model->rot[0], 3);
    }
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_SPIN_DONE. */
static inline void TickMysterySpaceSpinDone(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    extra->timer = 0.0f;
    extra->state = MYSTERY_SPACE_STATE_HIDE_MODEL;
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_HIDE_MODEL. */
static inline void TickMysterySpaceHideModel(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    StartActorEvent(actor, MYSTERY_SPACE_EVENT_HIDE_MODEL);
    extra->timer = 0.0f;
    extra->model->flags |= ACTOR_FLAG_HIDDEN;
    extra->state = MYSTERY_SPACE_STATE_SETTLE;
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_SETTLE. */
static inline void TickMysterySpaceSettle(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    extra->timer = 0.0f;
    extra->state = MYSTERY_SPACE_STATE_RELEASE;
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_RELEASE. */
static inline void TickMysterySpaceRelease(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    StartActorEvent(actor, MYSTERY_SPACE_EVENT_RELEASE);
    AbandonGroundMovement(extra->target, extra->target->extraData);
    extra->target = NULL;
    actor->flags |= ACTOR_FLAG_DISABLED;
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_SHOW_BALLOON. */
static inline void TickMysterySpaceShowBalloon(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    if (g_levelData->player == NULL) {
        actor->flags &= ~ACTOR_FLAG_HIDDEN;
    }
}

/* TickMysterySpace, MYSTERY_SPACE_STATE_RESET. */
static inline void TickMysterySpaceReset(Scene *scene, Actor *actor, MysterySpaceExtraData *extra) {
    if (g_levelData->player == NULL) {
        extra->timer = 0.0f;
        extra->model = NULL;
        extra->kind = -1;
        extra->unused30 = 0.0f;
        extra->state = MYSTERY_SPACE_STATE_WAITING;
    }
}

/**
 * @note Address: 0x8007CD00
 * @note Size: 0x5A0
 * @note Match: 100%
 *
 * Tick of a Mystery Space (actor code 0x31, the red ? balloon; InitMysterySpace).
 * 0: armed and the level's player (a kind-6 carriable the level lets act)
 * lands inside its radius: runs event 0 with a sound, takes hold of the
 * player and goes to 1. 1: waits for that event, runs event 1 and goes to 2.
 * 2: waits 0.5f seconds. 3: event 2 with a sound, the balloon hides
 * and its gimmick model is shown at its place (moved by the row of
 * kGimmickModelOffsets for its kind), with a burst actor set in front of the
 * balloon towards the camera. 4: the model turns about the vertical for
 * 4.0f seconds, a sound playing partway. 5-7 step on (the model is
 * hidden again at 6, with event 3). 8: event 4, lets the player go
 * (AbandonGroundMovement) and stops ticking (flag 0x20000000). 9 un-hides the balloon
 * once the level has no player; 10 puts it back to its start. Except while
 * popped, in modes 1 and 2 the balloon bobs about its home on perlin noise
 * during states 0-2.
 */
void TickMysterySpace(Scene *scene, Actor *actor) {
    MysterySpaceExtraData *extra = actor->extraData;

    switch (extra->state) {
    case MYSTERY_SPACE_STATE_WAITING:
        TickMysterySpaceWaiting(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT:
        TickMysterySpaceWaitGrabEvent(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_PAUSE:
        TickMysterySpacePause(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_POP:
        TickMysterySpacePop(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_SPIN:
        TickMysterySpaceSpin(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_SPIN_DONE:
        TickMysterySpaceSpinDone(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_HIDE_MODEL:
        TickMysterySpaceHideModel(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_SETTLE:
        TickMysterySpaceSettle(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_RELEASE:
        TickMysterySpaceRelease(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_SHOW_BALLOON:
        TickMysterySpaceShowBalloon(scene, actor, extra);
        break;
    case MYSTERY_SPACE_STATE_RESET:
        TickMysterySpaceReset(scene, actor, extra);
        break;
    }
    if (!(actor->flags & ACTOR_FLAG_DISABLED) && !(actor->flags & ACTOR_FLAG_HIDDEN) && (extra->mode == 1 || extra->mode == 2)
        && (extra->state == MYSTERY_SPACE_STATE_WAITING || extra->state == MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT || extra->state == MYSTERY_SPACE_STATE_PAUSE)) {
        actor->pos.x = 0.5f * noise2(extra->home.x, scene->elapsedTime / 2.0f) + extra->home.x;
        actor->pos.y = 0.1f * noise2(extra->home.y, scene->elapsedTime / 2.0f) + extra->home.y;
        actor->pos.z = 0.5f * noise2(extra->home.z, scene->elapsedTime / 2.0f) + extra->home.z;
    }
}

/**
 * @note Address: 0x8007CBF0
 * @note Size: 0x110
 * @note Match: 100%
 *
 * Makes `node` a crane arm (code 0x32), saves its
 * orientation and position in it, and resets it to them (which also clears
 * the elapsed time and the mode).
 */
void InitCraneArm(Actor *node) {
    CraneArmExtraData *state;

    InitCtxSubtypeAndAllocExtraData(node, ACTOR_CODE_CRANE_ARM);
    state = node->extraData;
    state->savedBasis[0] = node->rot[0];
    state->savedBasis[1] = node->rot[1];
    state->savedBasis[2] = node->rot[2];
    state->savedPos = node->pos;
    ResetCraneArm(node);
}

/**
 * @note Address: 0x8007CB70
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Puts `node` back to the orientation and position it saved and stops
 * its turn (mode 0). Does nothing for NULL. StartCraneArm inlines it.
 */
void ResetCraneArm(Actor *node) {
    if (node != NULL) {
        CraneArmExtraData *state = node->extraData;

        node->rot[0] = state->savedBasis[0];
        node->rot[1] = state->savedBasis[1];
        node->rot[2] = state->savedBasis[2];
        node->pos = state->savedPos;
        state->elapsed = 0.0f;
        state->mode = CRANE_ARM_MODE_IDLE;
    }
}

/**
 * @note Address: 0x8007CABC
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Restores the saved orientation and position, starts `node` turning
 * (mode 1) and plays its sound. Does nothing for NULL.
 */
void StartCraneArm(Actor *node) {
    if (node != NULL) {
        CraneArmExtraData *state = node->extraData;

        ResetCraneArm(node);
        state->mode = CRANE_ARM_MODE_TURNING;
        PlaySfxAtPositionB(SFX_CRANE_ARM_START, &node->pos, 20.0f);
    }
}

/**
 * @note Address: 0x8007CA00
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Per-frame update of a crane arm (code 0x32), the robotic bird that holds a
 * Mystery Space: while its mode is 1 the elapsed
 * time grows by the frame time; at two seconds the mode becomes 2 and a sound
 * plays; before that the node's three basis vectors are the saved ones
 * rotated about the first saved vector by the eased fraction of a
 * quarter turn.
 */
void TickCraneArm(Scene *scene, Actor *node) {
    CraneArmExtraData *state = node->extraData;

    switch (state->mode) {
    case CRANE_ARM_MODE_IDLE:
        break;
    case CRANE_ARM_MODE_TURNING:
        state->elapsed += scene->frameDt;
        if (state->elapsed >= 2.0f) {
            state->mode = CRANE_ARM_MODE_STOPPED;
            PlaySfxAtPositionB(SFX_CRANE_ARM_TWO_SECONDS, &node->pos, 20.0f);
            return;
        }
        {
            Mtx44 turn;

            AxisAngleToMtx44(turn, &state->savedBasis[0], -1.5707964f * EvaluateEasingCurve(0, state->elapsed, 2.0f));
            RotateVectors(turn, &node->rot[0], &state->savedBasis[0], 3);
        }
        break;
    case CRANE_ARM_MODE_STOPPED:
        break;
    }
}

/**
 * @note Address: 0x8007C4D4
 * @note Size: 0x4F4
 * @note Match: 100%
 *
 * Draws a Mystery Space node (the red ? balloon) (kind 11 of the node-item draw table): the
 * balloon's own primitive, then its string, a ribbon turned to face the camera
 * that runs from the balloon down to the ground below its home. The camera's
 * position is the channel 1 matrix's translation taken back through its
 * rotation. Nothing more is drawn when the camera is farther than 400.0f
 * (squared) from the balloon; the ribbon is drawn at 80% alpha out to
 * 150.0f and 50% beyond it, and with an unset alpha when the camera is
 * closer than 100.0f. The node's draw item list is copied, given that alpha and set
 * before the ribbon, which is sent as four corners of a position, normal
 * and texture coordinate each.
 */
void DrawBalloonString(Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    DrawItemList list;
    BalloonStringVertex corners[4];
    Vec normal;
    Vec eye;
    Vec side;
    Vec away;
    MysterySpaceExtraData *extra;
    f32 alpha;
    f32 distSq;

    DrawShapePrimitive(node, item);
    Mtx44Identity(cameraMtx.m);
    SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
    extra = node->extraData;
    GetChannelMtx(1, cameraMtx.m);
    eye.x = cameraMtx.m[3][0];
    eye.y = cameraMtx.m[3][1];
    eye.z = cameraMtx.m[3][2];
    cameraMtx.m[3][2] = cameraMtx.m[3][1] = cameraMtx.m[3][0] = 0.0f;
    TransposeMtx44InPlace(cameraMtx.m);
    TransformPoint(&eye, &eye, cameraMtx.m);
    eye.x = -eye.x;
    eye.y = -eye.y;
    eye.z = -eye.z;
    distSq = SquareDistVec(&eye, &node->pos);
    if (!(400.0f < distSq)) {
        u8 *color;

        if (100.0f < distSq) {
            if (distSq < 150.0f) {
                alpha = 0.8f;
            } else {
                alpha = 0.5f;
            }
        }
        list = *g_renderState.drawItemList;
        color = (u8 *) &list.defaultChanColor;
        list.defaultChanColor.packed = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8)
            | (u8) (255.0f * alpha);
        SetDrawItemList(&list);
        SubVecXZ(&away, &node->pos, &eye);
        NormalizeVec3(&away);
        CrossVec(&g_unitAxes[1], &away, &side);
        NormalizeVec3(&side);
        normal.x = away.x;
        normal.y = away.y;
        normal.z = away.z;
        ScaleVec(&side, &side, 0.05f);
        normal.x = -normal.x;
        normal.y = -normal.y;
        normal.z = -normal.z;
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
        SetGQR6(PSVEC_GQR6_FIXED14);
        corners[0].pos.x = node->pos.x - side.x;
        corners[0].pos.y = node->pos.y;
        corners[0].pos.z = node->pos.z - side.z;
        VecToS16VecGQR6(&corners[0].normal, &normal);
        corners[0].u = kBalloonStringUv[0];
        corners[0].v = kBalloonStringUv[1];
        corners[1].pos.x = node->pos.x + side.x;
        corners[1].pos.y = node->pos.y;
        corners[1].pos.z = node->pos.z + side.z;
        VecToS16VecGQR6(&corners[1].normal, &normal);
        corners[1].u = kBalloonStringUv[2];
        corners[1].v = kBalloonStringUv[3];
        corners[2].pos.x = extra->home.x + side.x;
        corners[2].pos.y = extra->groundY;
        corners[2].pos.z = extra->home.z + side.z;
        VecToS16VecGQR6(&corners[2].normal, &normal);
        corners[2].u = kBalloonStringUv[4];
        corners[2].v = kBalloonStringUv[5];
        corners[3].pos.x = extra->home.x - side.x;
        corners[3].pos.y = extra->groundY;
        corners[3].pos.z = extra->home.z - side.z;
        VecToS16VecGQR6(&corners[3].normal, &normal);
        corners[3].v = corners[3].u = kBalloonStringUv[6];
        DCFlushRange(corners, 0x60);
        FlushChannelState();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(corners[0].pos.x, corners[0].pos.y, corners[0].pos.z);
        GXNormal3s16(corners[0].normal.x, corners[0].normal.y, corners[0].normal.z);
        GXTexCoord2s16(corners[0].u, corners[0].v);
        GXPosition3f32(corners[1].pos.x, corners[1].pos.y, corners[1].pos.z);
        GXNormal3s16(corners[1].normal.x, corners[1].normal.y, corners[1].normal.z);
        GXTexCoord2s16(corners[1].u, corners[1].v);
        GXPosition3f32(corners[2].pos.x, corners[2].pos.y, corners[2].pos.z);
        GXNormal3s16(corners[2].normal.x, corners[2].normal.y, corners[2].normal.z);
        GXTexCoord2s16(corners[2].u, corners[2].v);
        GXPosition3f32(corners[3].pos.x, corners[3].pos.y, corners[3].pos.z);
        GXNormal3s16(corners[3].normal.x, corners[3].normal.y, corners[3].normal.z);
        GXTexCoord2s16(corners[3].u, corners[3].v);
        if (node->flags & ACTOR_FLAG_SCALED) {
            SetRenderOption(RENDER_OPTION_NOP_8F, 0);
        }
        GXEnd();
    }
}
