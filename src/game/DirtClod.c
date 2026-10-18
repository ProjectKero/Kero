#include <dolphin/types.h>
#include <stddef.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/DirtClodExtraData.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/GetSceneTextureId.h"
#include "game/InitDirtClod.h"
#include "game/RenderPipeline.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/DirtClod.h"
#include "game/ParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/TransformPoints.h"
#include "game/ParticleBlades.h"
#include "game/ActorTreeOps.h"
#include "game/LevelPlayerProximity.h"
#include "game/GameState.h"
#include "game/StartFollowLimitTimer.h"
#include "game/SfxEmitters.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/DrawPlayerMarkerBillboard.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/DrawItemList.h"

/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Makes `ctx` a Dirt Clod (code 0x3C), waiting for the player. Its dust is
 * picked by the texture of `dustSource`, or the plain preset with none.
 * Returns `ctx`.
 */
void *InitDirtClod(void *ctx, void *dustSource) {
    DirtClodExtraData *sub;
    s32 result;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_DIRT_CLOD);
    sub = ((Actor *) ctx)->extraData;
    sub->state = 0;
    if (dustSource != NULL) {
        result = GetSceneTextureId(((Actor *) dustSource)->shapeIndex);
    } else {
        result = NO_TEXTURE;
    }
    sub->dustTexture = result;
    return ctx;
}

static void PuffDirtClodDust(Actor *actor);

/**
 * @note Address: 0x8008FA00
 * @note Size: 0x3F4
 * @note Match: 100%
 *
 * Tick of a Dirt Clod. State 0 waits for a level player and picks state 2 if
 * it is near, else 1. State 1 returns to 0 when the player is gone; when it
 * comes near the clod puffs dust: it spawns a sound-emitter actor at the origin of its
 * space (SpawnPositionedEmitter) with a particle actor carrying a task (AllocParticleTask, table
 * entry 6, or 8 when the clod has a dust texture) whose callbacks StopDirtClodDust and
 * IsDirtClodDustDone are registered by StartFollowLimitTimer, plays sound 0x129 and
 * goes to 2. State 2 returns to 0 when the player is gone and to 1 when it
 * moves away. Returns 0.
 */
s32 TickDirtClod(Scene *scene, Actor *actor) {
    switch (((DirtClodExtraData *) actor->extraData)->state) {
    case 0:
        if (g_levelData->player != NULL) {
            if (IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
                ((DirtClodExtraData *) actor->extraData)->state = 2;
            } else {
                ((DirtClodExtraData *) actor->extraData)->state = 1;
            }
        }
        break;
    case 1:
        if (g_levelData->player == NULL) {
            ((DirtClodExtraData *) actor->extraData)->state = 0;
        } else if (IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
            ((DirtClodExtraData *) actor->extraData)->state = 2;
            PuffDirtClodDust(actor);
            PlaySfxAtPositionB(0x129, &actor->pos, 20.0f);
        }
        break;
    case 2:
        if (g_levelData->player == NULL) {
            ((DirtClodExtraData *) actor->extraData)->state = 0;
        } else if (!IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
            ((DirtClodExtraData *) actor->extraData)->state = 1;
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x8008F9CC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Pauses the dust task of `ctx`'s emitter (its child), if any. Returns 0.
 */
s32 StopDirtClodDust(void *ctx) {
    Actor *emitter = ((Actor *) ctx)->child;
    ParticleTask *item;

    if (emitter == NULL) {
        return 0;
    }
    item = emitter->particleTasks[0];
    if (item != NULL) {
        item->flags |= PARTICLE_TASK_PAUSED;
    }
    return 0;
}

/**
 * @note Address: 0x8008F994
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Whether the dust of `ctx`'s emitter (its child) has all died away; true
 * when there is no emitter or task.
 */
s32 IsDirtClodDustDone(void *ctx) {
    Actor *emitter = ((Actor *) ctx)->child;
    ParticleTask *item;

    if (emitter == NULL) {
        return 1;
    }
    item = emitter->particleTasks[0];
    if (item == NULL) {
        return 1;
    }
    return item->liveCount == 0;
}

/**
 * @note Address: 0x8008F95C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Colours a dust particle dirt brown (0.61, 0.32, 0.11), with no colour
 * change over its life. `owner` and `scale` are not read.
 */
void SetDirtClodDustColor(void *owner, TaskParticle *particle, f32 scale) {

    particle->color[0] = 0.61f;
    particle->colorStep[0] = 0.0f;
    particle->color[1] = 0.32f;
    particle->colorStep[1] = 0.0f;
    particle->color[2] = 0.11f;
    particle->colorStep[2] = 0.0f;
    particle->color[3] = 1.0f;
    particle->colorStep[3] = 0.0f;
}

/**
 * @note Address: 0x8008F928
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Byte-identical twin of AddPerpendicularXZ's own function (same
 * instruction sequence) - accumulates a 2D delta
 * from `origin`'s own +0x38/+0x40 (an x/z-style position pair) against `point`'s
 * own +0x0/+0x8 fields into `out`'s own +0x0/+0x8 fields: `out->0 +=
 * b->8 - a->0x40`, `out->8 -= b->0 - a->0x38`. Was previously
 * unclaimed; 4 real call sites confirmed (0x800885f0 and 3 siblings),
 * all themselves still fully unclaimed.
 */
void AddPerpendicularXZ3C(Actor *origin, Vec *point, Vec *out) {
    f32 dz = point->x - origin->pos.x;

    out->x += point->z - origin->pos.z;
    out->z -= dz;
}

/* Spawns a dust emitter at `actor`'s space origin (half a unit up) with
 * a particle actor carrying its task, stopped by StopDirtClodDust and
 * IsDirtClodDustDone. A plain static here, as retail's pool shows: compiled
 * between DrawParticleBillboards and SetDirtClodDustColor (deferred
 * functions go in reverse), then inlined into TickDirtClod; the linker
 * strips the unused copy. */
static void PuffDirtClodDust(Actor *actor) {
    DirtClodExtraData *self = actor->extraData;
    Actor *emitter;
    Actor *carrier;
    ParticleTask *task;

    emitter = SpawnPositionedEmitter(actor, 0.0f, 0.5f, 0.0f);
    emitter->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    emitter->flags |= ACTOR_FLAG_DYNAMIC;
    carrier = AllocActor(ACTOR_TYPE_PARTICLE, emitter, -1);
    if (self->dustTexture == NO_TEXTURE) {
        task = AllocParticleTask(carrier, 6, 6, &emitter->pos, emitter);
    } else {
        task = AllocParticleTask(carrier, 8, 6, &emitter->pos, emitter);
    }
    carrier->particleTasks[0] = task;
    carrier->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    carrier->flags |= ACTOR_FLAG_DYNAMIC;
    StartFollowLimitTimer(emitter, 1.0f, StopDirtClodDust, IsDirtClodDustDone);
}

/* Sets the alpha-tested, blended, unlit state the billboards draw with,
 * bound to the owner's texture, with depth writes per the task's flag 0x2000.
 * Returns whether fog was on (it is switched off). */
static inline s32 SetBillboardBlendState(ParticleTask *task, DirtClodExtraData *owner) {
    s32 fogWasOn;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
    if (fogWasOn != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTexture(owner->dustTexture);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (task->flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    return fogWasOn;
}

/**
 * @note Address: 0x8008F4C8
 * @note Size: 0x460
 * @note Match: 100%
 *
 * Draw callback of a ParticleTask whose particles are drawn as plain white
 * quads that face the camera: `size` either side of the particle's position,
 * turned by its `roll` angle when that is not 0, with the whole texture on
 * each. The texture is the one in the extra data of the node's owner (two
 * pointers up). Fog and lighting are off and the blend is the usual source
 * alpha one while it draws; Z is written when the task is PARTICLE_TASK_Z_WRITE.
 */
void DrawParticleBillboards(SceneView *view, Actor *node, void *item) {
    s32 fogWasOn;
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    Actor *owner;
    s32 i;
    TaskParticle *p;

    owner = **(Actor ***) node;

    if (((ParticleTask *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = SetBillboardBlendState(item, owner->extraData);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                PackedColor color;

                color.packed = 0xFFFFFFFF;

                if (p->roll) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->roll);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = 0.0f;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = 0.0f;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = 0.0f;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = 0.0f;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = 0.0f;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = 0.0f;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = 0.0f;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = 0.0f;
                }
                if (((ParticleTask *) item)->flags & 0x20) {
                    TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(color.rgba.r, color.rgba.g, color.rgba.b, color.rgba.a);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(color.rgba.r, color.rgba.g, color.rgba.b, color.rgba.a);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(color.rgba.r, color.rgba.g, color.rgba.b, color.rgba.a);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(color.rgba.r, color.rgba.g, color.rgba.b, color.rgba.a);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
        if (fogWasOn) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
