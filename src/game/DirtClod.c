#include <dolphin/types.h>
#include <stddef.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/DirtClodExtraData.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/GetSceneTextureId.h"
#include "game/RenderPipeline.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/DirtClod.h"
#include "game/ParticleEmitter.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/Mtx44.h"
#include "game/ParticleBlades.h"
#include "game/ActorTreeOps.h"
#include "game/LevelPlayerProximity.h"
#include "game/GameState.h"
#include "game/FollowAnimation.h"
#include "game/SoundPlayback.h"
#include "game/DrawPlayerMarkerBillboard.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/DrawItemList.h"
#include "game/SpunQuadCorners.h"
#include "game/AlphaBlend.h"
#include "game/SfxIds.h"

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
    sub->state = DIRT_CLOD_STATE_IDLE;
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
 * space (SpawnFollowAnimation) with a particle actor carrying a task (AllocParticleTaskFromPreset, table
 * entry 6, or 8 when the clod has a dust texture) whose callbacks StopDirtClodDust and
 * IsDirtClodDustDone are registered by StartFollowLimitTimer, plays SFX_DIRT_CLOD_PUFF and
 * goes to 2. State 2 returns to 0 when the player is gone and to 1 when it
 * moves away. Returns 0.
 */
s32 TickDirtClod(Scene *scene, Actor *actor) {
    switch (((DirtClodExtraData *) actor->extraData)->state) {
    case DIRT_CLOD_STATE_IDLE:
        if (g_levelData->player != NULL) {
            if (IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
                ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_NEAR;
            } else {
                ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_AWAY;
            }
        }
        break;
    case DIRT_CLOD_STATE_AWAY:
        if (g_levelData->player == NULL) {
            ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_IDLE;
        } else if (IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
            ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_NEAR;
            PuffDirtClodDust(actor);
            PlaySfxAtPositionB(SFX_DIRT_CLOD_PUFF, &actor->pos, 20.0f);
        }
        break;
    case DIRT_CLOD_STATE_NEAR:
        if (g_levelData->player == NULL) {
            ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_IDLE;
        } else if (!IsLevelPlayerNear(actor, 0.6f, 0.5f)) {
            ((DirtClodExtraData *) actor->extraData)->state = DIRT_CLOD_STATE_AWAY;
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
    ParticleEmitter *item;

    if (emitter == NULL) {
        return 0;
    }
    item = emitter->particleTasks[0];
    if (item != NULL) {
        item->header.flags |= PARTICLE_TASK_PAUSED;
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
    ParticleEmitter *item;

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
 * A second copy of AddPerpendicularXZ: adds the ground-plane perpendicular
 * of `point` minus `origin`'s position to `out`
 * (`out->x += point->z - origin->pos.z`, `out->z -= point->x - origin->pos.x`).
 */
void AddPerpendicularXZ3C(Actor *origin, Vec *point, Vec *out) {
    f32 dz = point->x - origin->pos.x;

    out->x += point->z - origin->pos.z;
    out->z -= dz;
}

/* Spawns a dust emitter at `actor`'s space origin (half a unit up) with
 * a particle actor carrying its task, stopped by StopDirtClodDust and
 * IsDirtClodDustDone. */
static void PuffDirtClodDust(Actor *actor) {
    DirtClodExtraData *self = actor->extraData;
    Actor *emitter;
    Actor *carrier;
    ParticleEmitter *task;

    emitter = SpawnFollowAnimation(actor, 0.0f, 0.5f, 0.0f);
    emitter->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    emitter->flags |= ACTOR_FLAG_DYNAMIC;
    carrier = AllocActor(ACTOR_TYPE_PARTICLE, emitter, -1);
    if (self->dustTexture == NO_TEXTURE) {
        task = AllocParticleTaskFromPreset(carrier, 6, 6, &emitter->pos, emitter);
    } else {
        task = AllocParticleTaskFromPreset(carrier, 8, 6, &emitter->pos, emitter);
    }
    carrier->particleTasks[0] = task;
    carrier->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    carrier->flags |= ACTOR_FLAG_DYNAMIC;
    StartFollowLimitTimer(emitter, 1.0f, StopDirtClodDust, IsDirtClodDustDone);
}

/* Sets the alpha-tested, blended, unlit state the billboards draw with,
 * bound to the owner's texture, with depth writes per the task's flag 0x2000.
 * Returns whether fog was on (it is switched off). */
static inline s32 SetBillboardBlendState(ParticleEmitter *task, DirtClodExtraData *owner) {
    s32 fogWasOn;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
    if (fogWasOn != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    BindTexture(owner->dustTexture);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    EnableAlphaBlend();
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (task->header.flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    return fogWasOn;
}

/**
 * @note Address: 0x8008F4C8
 * @note Size: 0x460
 * @note Match: 100%
 *
 * Draw callback of a ParticleEmitter whose particles are drawn as plain white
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

    if (((ParticleEmitter *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = SetBillboardBlendState(item, owner->extraData);
        if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = ((ParticleEmitter *) item)->particles;
        for (i = 0; i < ((ParticleEmitter *) item)->header.count; i++, p++) {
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
                    SetSpunQuadCorners(in, a, b);
                } else {
                    f32 s = p->size;

                    SetSpunQuadCorners(in, s, s);
                }
                if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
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
