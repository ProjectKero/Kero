#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>

#include "game/DistSqXZ.h"
#include "game/Actor.h"
#include "game/ExplosionExtraData.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Mtx44.h"
#include "game/MeteorCrater.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/ModelExtraData.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PsVec.h"
#include "game/TrigPoly.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/MeteorCraterExtraData.h"
#include "game/MeteorSmokeExtraData.h"
#include "game/MotionSweep.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/EasingAndBasis.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/ActorMovement.h"
#include "game/KeroVM.h"
#include "game/UnitAxes.h"
#include "dolphin/gx/GXStruct.h"
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/GrabberFlags.h"

DrawItemList g_scratchDrawItemList;

/**
 * @note Address: 0x80078628
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Makes `actor` a type-0x2D actor tied to `target`: stores itself, the
 * target, `value` and a copy of its own position in its extra data, with
 * the +0x20/+0x34/+0x38 defaults, and returns it.
 */
Actor *InitMeteorCrater(Actor *actor, Actor *target, f32 value) {
    MeteorCraterExtraData *ext;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_METEOR_CRATER);
    ext = actor->extraData;
    actor->flags |= ACTOR_FLAG_NO_FADE;
    ext->marker = actor;
    ext->meteor = target;
    ext->radius = value;
    ext->from = actor->pos;
    ext->state = METEOR_CRATER_STATE_RESET;
    ext->launchAngle = -1;
    ext->launchSpeed = 3.0f;
    return actor;
}

/**
 * @note Address: 0x80078618
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Stores 2 values into the actor's own extra-data buffer at once - a s16
 * at +0x34 and a f32 at +0x38.
 */
void SetMeteorCraterLaunch(Actor *actor, s32 shortValue, f32 floatValue) {
    MeteorCraterExtraData *extraData = actor->extraData;
    extraData->launchAngle = shortValue;
    extraData->launchSpeed = floatValue;
}

/**
 * @note Address: 0x8007860C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a s32 from the actor's own extra-data buffer at +0x28.
 * Called by OpGetMeteorCraterMeteor, reached only through
 * g_keroNatives.
 */
s32 GetMeteorCraterMeteor(Actor *actor) {
    MeteorCraterExtraData *extraData = actor->extraData;
    return (s32) extraData->meteor;
}

/**
 * @note Address: 0x800785E4
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Returns 1 if the Meteor Crater `ctx`'s `radius` is at most 1.5f, else 2.
 * Called by OpGetMeteorCraterSize.
 */
s32 GetMeteorCraterSize(Actor *ctx) {
    MeteorCraterExtraData *extraData = ctx->extraData;

    if (extraData->radius <= 1.5f) {
        return 1;
    }
    return 2;
}

/* Moves on to state `next` with event `event`, the timer restarted. */
static inline void StartMeteorCraterStep(Actor *actor, s32 event, MeteorCraterExtraData *extra, s32 next) {
    StartActorEvent(actor, event);
    extra->timer = 0.0f;
    extra->state = next;
}

/* TickMeteorCrater, METEOR_CRATER_STATE_WAITING. */
static inline void TickMeteorCraterWaiting(Scene *scene, Actor *actor, MeteorCraterExtraData *extra) {
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING)) {
        ModelExtraData *playerExtra = player->extraData;

        if (playerExtra->pose == MOVEMENT_POSE_RESTING && !(playerExtra->flags & MODEL_REWOUND)) {
            Actor *center = extra->meteor;
            f32 radius = extra->radius;
            if (DistSqXZ(&player->pos, &center->pos) < radius * radius) {
                StartActorEventFiber(actor, METEOR_CRATER_EVENT_GRAB, &extra->event);
                extra->marker->flags &= ~ACTOR_FLAG_HIDDEN;
                actor->pos.x = 100.0f;
                actor->pos.y = 100.0f;
                actor->pos.z = 100.0f;
                GrabFrog(player, -1, 1);
                extra->held = player;
                extra->flags |= GRABBER_FLAG_HOLDING;
                extra->timer = 0.0f;
                extra->state = METEOR_CRATER_STATE_PULL_IN;
                PlaySfxAtPositionB(SFX_METEOR_CRATER_GRAB, &extra->meteor->pos, 150.0f);
            }
        }
    }
}

/* TickMeteorCrater, METEOR_CRATER_STATE_PULL_IN. */
static inline void TickMeteorCraterPullIn(Scene *scene, Actor *actor, MeteorCraterExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 4.0f) {
        StartMeteorCraterStep(actor, METEOR_CRATER_EVENT_PULL_IN_END, extra, METEOR_CRATER_STATE_LAUNCH);
        PlaySfxAtPositionB(SFX_METEOR_CRATER_LAUNCH, &extra->marker->pos, 50.0f);
    } else {
        if (extra->timer > 3.0f) {
            f32 ease = EvaluateEasingCurve(0, extra->timer - 3.0f, 1.0f);
            Vec dir;
            f32 dist = ComputeNormalizedDelta(&dir, &extra->from, &extra->meteor->pos);

            ScaleAddVec(&extra->marker->pos, &dir, dist * ease, &extra->from);
        }
        if (1.0f < extra->timer && !(extra->flags & METEOR_CRATER_FLAG_EVENT_1_RAN)) {
            StartActorEvent(actor, METEOR_CRATER_EVENT_PULL_IN_1S);
            extra->flags |= METEOR_CRATER_FLAG_EVENT_1_RAN;
        } else if (2.0f < extra->timer && !(extra->flags & METEOR_CRATER_FLAG_EVENT_2_RAN)) {
            StartActorEvent(actor, METEOR_CRATER_EVENT_PULL_IN_2S);
            extra->flags |= METEOR_CRATER_FLAG_EVENT_2_RAN;
        } else if (3.0f < extra->timer && !(extra->flags & METEOR_CRATER_FLAG_EVENT_3_RAN)) {
            StartActorEvent(actor, METEOR_CRATER_EVENT_PULL_IN_3S);
            extra->flags |= METEOR_CRATER_FLAG_EVENT_3_RAN;
        }
    }
}

/* TickMeteorCrater, METEOR_CRATER_STATE_LAUNCH. */
static inline void TickMeteorCraterLaunch(Scene *scene, Actor *actor, MeteorCraterExtraData *extra) {
    u16 flags;
    Actor *held;
    MotionSweep *sweep;

    extra->timer += scene->frameDt;
    flags = extra->flags;
    held = extra->held;
    if (flags & 2) {
        if (extra->event != NULL) {
            if (extra->event->waitFlags & KERO_WAIT_ENDED) {
                extra->event = NULL;
            }
            return;
        }
        if (extra->launchAngle == -1) {
            ResetWalkerForLaunch(held, 0, 3.0f, -1.0471976f);
        } else {
            Mtx44 rot;

            sweep = ((ModelExtraData *) held->extraData)->sweep;
            RotYToMtx44(rot, 3.1415927f * extra->launchAngle / 180.0f);
            RotatePoint(&sweep->anchor, &g_unitAxes[2], rot);
            ResetWalkerForLaunch(held, 0, extra->launchSpeed, -1.0471976f);
        }
        extra->held = NULL;
        extra->state = METEOR_CRATER_STATE_EVENT_6;
    } else if (flags & 1) {
        StartActorEventFiber(actor, METEOR_CRATER_EVENT_LAUNCH, &extra->event);
        extra->marker->flags |= ACTOR_FLAG_HIDDEN;
        extra->flags &= ~GRABBER_FLAG_HOLDING;
        extra->flags |= METEOR_CRATER_FLAG_LAUNCHING;
    }
}

/* TickMeteorCrater, METEOR_CRATER_STATE_RESET. */
static inline void TickMeteorCraterReset(Scene *scene, Actor *actor, MeteorCraterExtraData *extra) {
    extra->timer = 0.0f;
    extra->state = METEOR_CRATER_STATE_WAITING;
    extra->flags = 0;
}

/**
 * @note Address: 0x80078114
 * @note Size: 0x4D0
 * @note Match: 100%
 *
 * Per-frame update of a Meteor Crater (code 0x2D). State 0 waits for the
 * level player, standing (frog state 6), to come within `radius` of `meteor`: event 0 runs,
 * the marker is hidden, the actor is put at the origin, the player is handed
 * to GrabFrog and held, and a sound plays. State 1 pulls the
 * marker in: after 3.0f seconds it moves along the way from `from` to
 * `center`, events 1-3 run as the time passes their marks, and at
 * 4.0f seconds event 4 runs, a sound plays and the state goes to 2.
 * State 2 shows the marker again with event 5 and then, once that event is
 * over, launches the held player (at `launchAngle` degrees when that is not
 * -1) by ResetWalkerForLaunch and goes to 3; 3 runs event 6 and 4 resets.
 */
void TickMeteorCrater(Scene *scene, Actor *actor) {
    MeteorCraterExtraData *extra = actor->extraData;

    switch (extra->state) {
    case METEOR_CRATER_STATE_WAITING:
        TickMeteorCraterWaiting(scene, actor, extra);
        break;
    case METEOR_CRATER_STATE_PULL_IN:
        TickMeteorCraterPullIn(scene, actor, extra);
        break;
    case METEOR_CRATER_STATE_LAUNCH:
        TickMeteorCraterLaunch(scene, actor, extra);
        break;
    case METEOR_CRATER_STATE_EVENT_6:
        StartMeteorCraterStep(actor, METEOR_CRATER_EVENT_LAUNCHED, extra, METEOR_CRATER_STATE_RESET);
        break;
    case METEOR_CRATER_STATE_RESET:
        TickMeteorCraterReset(scene, actor, extra);
        break;
    }
}

/**
 * @note Address: 0x80077F6C
 * @note Size: 0x1A8
 * @note Match: 100%
 *
 * Sets up `actor` as a type 0x33 actor drawn by PreDrawExplosion (its callback):
 * allocates its extra data if it has none, flags it (0x10040000 set,
 * 0x20000040 cleared, low six bits of byte 0x1B set to 0xF), puts it at `pos`
 * (turned by `parent`'s matrix when there is one), keeps that as its home
 * and copies `tmpl` into its extra data. Then starts its fade values and
 * looks up the texture of its shape. Returns `actor`.
 */
Actor *InitExplosion(Actor *parent, Actor *actor, ExplosionTemplate *tmpl, Vec *pos) {
    ExplosionExtraData *extra;
    AlignedMtx44 mtx;

    if (actor->extraData == NULL) {
        InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_EXPLOSION);
    }
    extra = actor->extraData;
    extra->owner = actor;
    actor->flags |= (ACTOR_FLAG_SCALED | ACTOR_FLAG_DEFER_DRAW);
    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->drawKindByte = 0xF;
    actor->callback = PreDrawExplosion;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, parent);
        TransformPoint(&actor->pos, pos, mtx.m);
    } else {
        actor->pos = *pos;
    }
    extra->home = actor->pos;
    extra->v[0] = tmpl->v[0];
    extra->v[1] = tmpl->v[1];
    extra->v[2] = tmpl->v[2];
    extra->v[3] = tmpl->v[3];
    extra->v[4] = tmpl->v[4];
    extra->v[5] = tmpl->v[5];
    extra->unused4C = tmpl->unused1C;
    extra->words[1] = tmpl->words[0];
    extra->words[2] = tmpl->words[1];
    extra->words[3] = tmpl->words[2];
    extra->words[0] = tmpl->words[3];
    extra->stateTime = 0.0f;
    extra->state = EXPLOSION_STATE_SWELL;
    extra->texture = GetActorShape(actor)->firstPrimitive.textureId;
    GetTextureCacheSlot(g_renderState.texBindingCache, extra->texture);
    extra->linked = NULL;
    extra->linkedTime = 0.0f;
    return actor;
}

/**
 * @note Address: 0x80077EBC
 * @note Size: 0xB0
 * @note Match: 100%
 *
 * Makes `follower` a follower of `owner`: gives it extra data if it has
 * none (code 0x3F), stores it at +0xC0 of the owner's extra data, moves it
 * to the owner's position, clears its 0x20000000 flag, sets 0x40 and makes
 * ApplyOwnerAlphaToDrawList its callback, keeping the owner at +0x1C of its
 * extra data. Does nothing if either is NULL.
 */
void LinkAlphaFollower(Actor *owner, Actor *follower) {
    if (owner != NULL && follower != NULL) {
        if (follower->extraData == NULL) {
            InitCtxSubtypeAndAllocExtraData(follower, ACTOR_CODE_METEOR_SMOKE);
        }
        if (follower->extraData != NULL) {
            ((ExplosionExtraData *) owner->extraData)->linked = follower;
            follower->pos = owner->pos;
            follower->flags &= ~ACTOR_FLAG_DISABLED;
            follower->flags |= ACTOR_FLAG_HIDDEN;
            follower->callback = ApplyOwnerAlphaToDrawList;
            ((MeteorSmokeExtraData *) follower->extraData)->owner = owner;
        }
    }
}

/**
 * @note Address: 0x80077B4C
 * @note Size: 0x370
 * @note Match: 100%
 *
 * Tick callback of a code 0x33 actor, an effect that swells, holds and fades
 * (the actor and its `linked` node). The state byte picks the stage. In 0 the
 * time counts to v[2] seconds while the scale eases from v[0] to v[1] along a
 * cosine and the colour is faded from words[1] to words[2]; then the linked
 * node is flagged 0x20000040. In 1 it counts to v[3] seconds holding words[2]
 * as the colour (alpha 1). In 2 it counts to v[4] seconds with the alpha
 * falling from 1 and the colour faded from words[2] to words[3]; at the end
 * the owner is flagged 0x20000040. In 3 the alpha is 0. Every tick, while there
 * is a linked node, its own clock drives a sine pulse of linkedAlpha and of
 * the linked node's scale (linkedScale); the texture scroll matrix is reset and its scroll
 * advanced, the bound texture flips every fourth tick, and the actor is
 * shaken about its home by a random amount of its scale on each axis.
 */
void TickExplosion(Scene *scene, Actor *actor) {
    ExplosionExtraData *extra = actor->extraData;
    f32 pulseScale;

    switch (extra->state) {
    case EXPLOSION_STATE_SWELL: {
        f32 t;

        extra->stateTime += scene->frameDt;
        if (extra->stateTime >= extra->v[2]) {
            if (extra->linked != NULL) {
                extra->linked->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            extra->stateTime = 0.0f;
            extra->state = EXPLOSION_STATE_HOLD;
            break;
        }
        t = extra->stateTime / extra->v[2];
        t = 1.0f - CosPoly(3.1415927f * t / 2.0f);
        extra->alpha = 1.0f;
        LerpColor(&extra->color, (GXColor *) &extra->words[1], (GXColor *) &extra->words[2], t);
        {
            f32 scale = (t * (extra->v[1] - extra->v[0])) + extra->v[0];

            actor->scale.z = scale;
            actor->scale.y = scale;
            actor->scale.x = scale;
        }
        break;
    }
    case EXPLOSION_STATE_HOLD: {
        f32 angle;

        extra->stateTime += scene->frameDt;
        if (extra->stateTime >= extra->v[3]) {
            extra->stateTime = 0.0f;
            extra->state = EXPLOSION_STATE_FADE;
            break;
        }
        angle = 3.1415927f * (extra->stateTime / extra->v[3]);
        extra->color = *(GXColor *) &extra->words[2];
        SinPoly(angle / 2.0f);
        break;
    }
    case EXPLOSION_STATE_FADE: {
        f32 t;

        extra->stateTime += scene->frameDt;
        if (extra->stateTime >= extra->v[4]) {
            extra->stateTime = 0.0f;
            extra->state = EXPLOSION_STATE_OVER;
            extra->linkedTime = 0.0f;
            extra->owner->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            break;
        }
        t = extra->stateTime / extra->v[4];
        extra->alpha = 1.0f - t;
        LerpColor(&extra->color, (GXColor *) &extra->words[2], (GXColor *) &extra->words[3], t);
        break;
    }
    case EXPLOSION_STATE_OVER:
        extra->alpha = 0.0f;
        break;
    }
    extra->unused27 = 0;
    if (extra->linked != NULL) {
        f32 pulse;

        extra->linkedTime += scene->frameDt;
        pulse = extra->linkedTime / (extra->v[4] + (extra->v[2] + extra->v[3]));
        pulse = SinPoly(3.1415927f * pulse / 2.0f);
        pulseScale = -0.48f;
        extra->linkedAlpha = pulse * pulseScale + 0.5f;
        extra->linkedScale = 1.5f * extra->owner->scale.x * pulse + extra->owner->scale.x;
    }
    extra->jitterTime += scene->frameDt;
    Mtx44Identity(extra->mtx);
    extra->mtx[2][1] = SplitFloatToFloat(&extra->mtx[2][1], extra->jitterTime);
    if (extra->scrollTicks++ >= 3) {
        s32 nextFlip = extra->flip + 1;
        extra->flip = nextFlip;
        extra->flip = nextFlip & 1;
        extra->scrollTicks = 0;
    }
    actor->pos.x = 0.5f * (actor->scale.x * (0.1f * MTRandomFloat())) + extra->home.x;
    actor->pos.y = 0.5f * (actor->scale.y * (0.1f * MTRandomFloat())) + extra->home.y;
    actor->pos.z = 0.5f * (actor->scale.z * (0.1f * MTRandomFloat())) + extra->home.z;
}

/**
 * @note Address: 0x80077AB8
 * @note Size: 0x94
 * @note Match: 100%
 *
 * A draw callback for a primitive: finds the explosion that owns `node` (a
 * Meteor Smoke, see LinkAlphaFollower), takes the primitive's draw list,
 * replaces the alpha of its color `tevColor0` with the explosion's
 * linkedAlpha times 255, and draws
 * with it (after resetting the list). Always returns 1.
 */
BOOL ApplyOwnerAlphaToDrawList(Actor *node, void *item) {
    Actor *owner = ((MeteorSmokeExtraData *) node->extraData)->owner;
    ExplosionExtraData *ownerState = owner->extraData;
    DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, ((ShapePrimitive *) item)->textureId);
    u8 *color = &list->tevColor0.rgba.r;

    list->tevColor0.packed = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8) | (u8) (255.0f * ownerState->linkedAlpha);
    SetDrawItemList(NULL);
    SetDrawItemList(list);
    return 1;
}

/**
 * @note Address: 0x800779CC
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * A pre-draw callback of the node draw functions: takes the node's matrix at
 * extraData+0x60 as channel 6's, turns on texture coordinate generation,
 * copies the texture binding of the cache slot extraData+0xA0 names into a
 * scratch DrawItemList, sets its material alpha to extraData+0x28 (0 to 1)
 * scaled to 255 and its +0x18 word from extraData+0xBC, binds the texture
 * extraData+0xA4[extraData+0xAC] to slot 1 and selects the scratch list.
 * Always returns 1.
 */
BOOL PreDrawExplosion(Actor *node, void *item) {
    ExplosionExtraData *extra = node->extraData;
    DrawItemList *slot;

    SetChannelMtx(RS_MTX_TEX_FIRST, extra->mtx);
    g_renderState.texMtxSlotMask |= 1;
    SetTexCoordGenMtx(0, GX_TEXMTX0);
    slot = GetTextureCacheSlot(g_renderState.texBindingCache, extra->texture);
    memcpy(&g_scratchDrawItemList, slot, sizeof(DrawItemList));
    {
        PackedColor *color = &g_scratchDrawItemList.defaultChanColor;

        color->packed = ((u8) color->rgba.r << 24) | ((u8) color->rgba.g << 16) | ((u8) color->rgba.b << 8) | (u8) (s32) (255.0f * extra->alpha);
    }
    g_scratchDrawItemList.tevColor0.rgba = extra->color;
    SetTexObjByIndex(1, extra->textures[extra->flip]);
    SetDrawItemList(&g_scratchDrawItemList);
    return 1;
}

/**
 * @note Address: 0x80077818
 * @note Size: 0x1B4
 * @note Match: 100%
 *
 * Draw callback of a type 0x33 actor (see InitExplosion): draws the node with
 * its own matrix, depth writes off, then, if it has a linked node, gives
 * that one the scale in extraData+0xC8, remembers the texture of its shape
 * and draws it the same way with its shape's first primitive. Depth writes
 * and blending are turned back on/off afterwards.
 */
void DrawExplosion(Actor *node, void *item) {
    ExplosionExtraData *extra = node->extraData;
    Mtx44 mtx;
    Mtx44 linkedMtx;
    Actor *linked;
    ShapePrimitive *prim;
    f32 size;

    GetChannelMtx(1, mtx);
    mtx[3][0] = 0.0f;
    mtx[3][1] = 0.0f;
    mtx[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(mtx, &node->scale);
    }
    mtx[3][0] = node->pos.x;
    mtx[3][1] = node->pos.y;
    mtx[3][2] = node->pos.z;
    SetChannelMtxMirrored(RS_MTX_MODEL, mtx, node->flags & ACTOR_FLAG_SCALED);
    SetChannelMtx(RS_MTX_MODEL, mtx);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    DrawShapePrimitive(node, item);
    if (extra->linked != NULL) {
        prim = &GetActorShape(extra->linked)->firstPrimitive;
        extra->linkedTexture = prim->textureId;
        size = extra->linkedScale;
        extra->linked->scale.z = size;
        extra->linked->scale.y = size;
        extra->linked->scale.x = size;
        linked = extra->linked;
        GetChannelMtx(1, linkedMtx);
        linkedMtx[3][0] = 0.0f;
        linkedMtx[3][1] = 0.0f;
        linkedMtx[3][2] = 0.0f;
        TransposeMtx44InPlace(linkedMtx);
        if (linked->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(linkedMtx, &linked->scale);
        }
        linkedMtx[3][0] = linked->pos.x;
        linkedMtx[3][1] = linked->pos.y;
        linkedMtx[3][2] = linked->pos.z;
        SetChannelMtxMirrored(RS_MTX_MODEL, linkedMtx, linked->flags & ACTOR_FLAG_SCALED);
        SetChannelMtx(RS_MTX_MODEL, linkedMtx);
        DrawShapePrimitive(extra->linked, prim);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
}
