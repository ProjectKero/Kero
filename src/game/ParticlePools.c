#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/AllocTask.h"
#include "game/PsVec.h"
#include "game/TrailPool.h"
#include "game/StepTrailPool.h"
#include "game/BuildWavePool.h"
#include "game/UpdateTrailPoolEmitter.h"
#include "game/BuildRibbonPool.h"
#include "game/BuildNoisePool.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedVec4.h"
#include "game/FloatSplitUtil.h"
#include "game/WavePool.h"
#include "game/SinCosPoly.h"
#include <dolphin/gx.h>
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawWavePool.h"
#include "game/FloatEpsilon.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/SetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/MtxRowConcat.h"
#include "game/ParticleTexCoords.h"
#include "game/RenderPipelineState.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/fabsf.h"
#include "game/SinPoly.h"
#include "game/StepWavePool.h"
#include "perlin/noise.h"
#include "game/DrawTrailPool.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/GetInverseViewRotation.h"
#include "game/AddScaledVec4.h"
#include "game/RibbonPool.h"
#include "game/UpdateRibbonPool.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawRibbonPool.h"
#include "game/NoisePool.h"
#include "game/DrawNoisePool.h"






/**
 * @note Address: 0x8003B620
 * @note Size: 0x1CC
 * @note Match: 96.34% (fuzzy)
 *
 * Operates on the trail pool `owner`'s table holds at `index` (owner+0x68):
 * mode 0 runs BuildNoisePool, 2 BuildRibbonPool and 4 BuildWavePool on it with
 * `params`; mode 3 builds it. Building allocates a task for the pool
 * (UpdateTrailPoolEmitter is its callback), links it to `owner`, copies `params` in
 * (with three packed colors unpacked to floats and the per-step value at
 * +0x6C worked out from +0x68/+0x70) and marks every particle unused. Other
 * modes do nothing.
 *
 * NonMatching: register numbering and instruction scheduling, and retail loads
 * the color scale pair once for all three unpacks where each UnpackColor4f
 * loads it itself.
 */
void StepTrailPool(Actor *owner, s32 index, s32 mode, void *params) {
    TrailPoolParams *p = (TrailPoolParams *) params;
    TrailPool *pool;
    TrailParticle *particle;
    s32 i;
    u32 packedC;
    u32 packedB;
    u32 packedA;

    switch (mode) {
    case 0:
        BuildNoisePool(owner, index, params);
        break;
    case 4:
        BuildWavePool(owner, index, params);
        break;
    case 2:
        BuildRibbonPool(owner, index, params);
        break;
    case 3:
        pool = AllocTask(p->taskCount, NULL, UpdateTrailPoolEmitter, 0, 0x50);
        if (pool != NULL) {
            ((TrailPool **) ((u8 *) owner + 0x68))[index] = pool;
            pool->bounds = (Actor *) owner;
            pool->flags = 0;
            pool->emitRate = p->unk4;
            pool->life = p->unk8;
            pool->lifeSpread = p->unkC;
            pool->tRate = p->unk10;
            pool->tRateSpread = p->unk14;
            pool->coneAngle = p->unk18;
            pool->tStart = p->unk1C;
            pool->tSpread = p->unk20;
            pool->size = p->unk24;
            pool->sizeEnd = p->unk28;
            pool->sizeSpread = 0.05f * (pool->sizeEnd - pool->size);
            packedA = p->colorA;
            UnpackColor4f(pool->colorStart, (u8 *) &packedA, g_colorByteScale);
            packedB = p->colorB;
            UnpackColor4f(pool->colorEnd, (u8 *) &packedB, g_colorByteScale);
            packedC = p->colorC;
            UnpackColor4f(pool->colorSpread, (u8 *) &packedC, g_colorByteScale);
            pool->vertexArray = p->unk38;
            pool->state = 6;
            particle = pool->particles;
            for (i = 0; i < pool->count; i++, particle++) {
                particle->age = -1.0f;
            }
        }
        break;
    }
}

/**
 * @note Address: 0x8003B7EC
 * @note Size: 0x49C
 * @note Match: 94.72% (fuzzy)
 *
 * Builds the wave pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (StepWavePool is the callback), links it to
 * `owner`, copies the values in and puts one particle on each of `count`
 * evenly spaced points of a ring of `radius` on the ground. Each particle's
 * two colors are the pool's own, or, per the color mode, the hue-shifting
 * versions of them: the hue of the first (mode 1), the second (mode 2) or
 * both (mode 3) steps a count-th of the way round the color wheel from one
 * particle to the next.
 */
void BuildWavePool(Actor *owner, s32 index, void *params) {
    WavePoolParams *p = (WavePoolParams *) params;
    WavePool *pool;
    NoiseParticle *particle;
    AlignedVec4 rgbA;
    AlignedVec4 rgbB;
    AlignedVec4 hsvA;
    AlignedVec4 hsvB;
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 hueStep;
    f32 angleStep;
    f32 radius;
    s32 i;

    pool = AllocTask(p->count, NULL, StepWavePool, 0, 0x18);
    if (pool != NULL) {
        ((WavePool **) ((u8 *) owner + 0x68))[index] = pool;
        pool->owner = owner;
        pool->vertexArray = p->vertexArray;
        pool->flags |= 0x180;
        pool->active = p->count;
        pool->time = 0.0f;
        pool->spin = 0.0f;
        pool->spinRate = 3.1415927f * p->spinSpeed / 5400.0f;
        pool->base = p->base;
        pool->peak = p->peak;
        pool->duration = p->duration;
        pool->amplitude = p->amplitude;
        pool->mode = p->mode;
        pool->color = p->colorA;
        pool->colorB = p->colorB;
        rgbA.v[0] = (f32) ((u8 *) &pool->color)[0] / 255.0f;
        rgbA.v[1] = (f32) ((u8 *) &pool->color)[1] / 255.0f;
        rgbA.v[2] = (f32) ((u8 *) &pool->color)[2] / 255.0f;
        rgbA.v[3] = (f32) ((u8 *) &pool->color)[3] / 255.0f;
        rgbB.v[0] = (f32) ((u8 *) &pool->colorB)[0] / 255.0f;
        rgbB.v[1] = (f32) ((u8 *) &pool->colorB)[1] / 255.0f;
        rgbB.v[2] = (f32) ((u8 *) &pool->colorB)[2] / 255.0f;
        rgbB.v[3] = (f32) ((u8 *) &pool->colorB)[3] / 255.0f;
        RgbToHsv(hsvA.v, rgbA.v);
        RgbToHsv(hsvB.v, rgbB.v);
        particle = pool->particles;
        angle = 0.0f;
        pool->hsv[0] = hsvA.v[0];
        pool->hsv[1] = hsvA.v[1];
        pool->hsv[2] = hsvA.v[2];
        pool->hsv[3] = hsvA.v[3];
        radius = p->radius;
        hueStep = 1.0f / (f32) p->count;
        angleStep = 6.2831855f / (f32) p->count;
        for (i = 0; i < p->count; i++, particle++) {
            SinCosPoly(&sinA, &cosA, angle);
            particle->pos.x = radius * cosA;
            particle->pos.y = 0.0f;
            particle->pos.z = radius * sinA;
            switch (p->mode & 7) {
            case 0:
            default:
                particle->colorA = pool->color;
                particle->colorB = pool->colorB;
                break;
            case 1: {
                u8 packed[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packed, rgbA.v);
                particle->colorA = *(u32 *) packed;
                particle->colorB = pool->colorB;
                break;
            }
            case 2: {
                u8 packed[4];

                HsvToRgb(rgbB.v, hsvB.v);
                particle->colorA = pool->color;
                QuantizeColor4f(packed, rgbB.v);
                particle->colorB = *(u32 *) packed;
                break;
            }
            case 3: {
                u8 packedA[4];
                u8 packedB[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packedA, rgbA.v);
                particle->colorA = *(u32 *) packedA;
                HsvToRgb(rgbB.v, hsvB.v);
                QuantizeColor4f(packedB, rgbB.v);
                particle->colorB = *(u32 *) packedB;
                break;
            }
            }
            AdvanceHue(hsvA.v, hueStep);
            AdvanceHue(hsvB.v, hueStep);
            particle->height = pool->base;
            angle = angle + angleStep;
        }
        pool->state = 0x12;
    }
}

/**
 * @note Address: 0x8003BC88
 * @note Size: 0x580
 * @note Match: 98.62% (fuzzy)
 *
 * Draw callback of a WavePool: a triangle strip with a pair of vertices per
 * particle, one on the ground at its position and one `height` above it, each
 * with a texture coordinate from the pool's `vertexArray` row (the row's two
 * corners, swapped every pair). The colors are the pool's own while its mode's
 * low three bits are 4 (the hue-shifting one) and each particle's otherwise.
 * The strip is drawn in the node's space turned about the vertical by `spin`,
 * with blending on, Z not written and the culled face flipped every draw
 * (flag 0x200); the first pair is repeated at the end to close the loop.
 *
 * NonMatching: retail walks the particles with a pointer that starts at
 * `particles` while this indexes them from `item`, which moves the loop's
 * registers around.
 */
void DrawWavePool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 spinMtx;
    s16 *row;
    s32 i;
    s32 corner;

    if (((WavePool *) item)->active > 0) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        if (fabsf(((WavePool *) item)->spin) > kFloatEpsilon) {
            RotYToMtx44(spinMtx.m, ((WavePool *) item)->spin);
            ConcatMtx44(worldMtx.m, spinMtx.m, worldMtx.m);
        }
        SetChannelMtx(0, worldMtx.m);
        if (((WavePool *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((WavePool *) item)->textureName);
        }
        BindTextTexture(-1);
        SetTexObjByIndex(0, ((WavePool *) item)->texture);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        if (((WavePool *) item)->flags & 0x200) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        } else {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
        }
        ((WavePool *) item)->flags ^= 0x200;
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        row = (s16 *) (g_ringUvRows + ((WavePool *) item)->vertexArray * 8);
        if ((((WavePool *) item)->mode & 7) == 4) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((WavePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((WavePool *) item)->count; i++) {
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                           ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y + ((WavePool *) item)->particles[i].height, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                           ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                       ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y + ((WavePool *) item)->particles[0].height, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->color)[0], ((u8 *) &((WavePool *) item)->color)[1],
                       ((u8 *) &((WavePool *) item)->color)[2], ((u8 *) &((WavePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        } else {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((WavePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((WavePool *) item)->count; i++) {
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->particles[i].colorA)[0], ((u8 *) &((WavePool *) item)->particles[i].colorA)[1], ((u8 *) &((WavePool *) item)->particles[i].colorA)[2], ((u8 *) &((WavePool *) item)->particles[i].colorA)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((WavePool *) item)->particles[i].pos.x, ((WavePool *) item)->particles[i].pos.y + ((WavePool *) item)->particles[i].height, ((WavePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((WavePool *) item)->particles[i].colorB)[0], ((u8 *) &((WavePool *) item)->particles[i].colorB)[1], ((u8 *) &((WavePool *) item)->particles[i].colorB)[2], ((u8 *) &((WavePool *) item)->particles[i].colorB)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->particles[0].colorA)[0], ((u8 *) &((WavePool *) item)->particles[0].colorA)[1], ((u8 *) &((WavePool *) item)->particles[0].colorA)[2], ((u8 *) &((WavePool *) item)->particles[0].colorA)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((WavePool *) item)->particles[0].pos.x, ((WavePool *) item)->particles[0].pos.y + ((WavePool *) item)->particles[0].height, ((WavePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((WavePool *) item)->particles[0].colorB)[0], ((u8 *) &((WavePool *) item)->particles[0].colorB)[1], ((u8 *) &((WavePool *) item)->particles[0].colorB)[2], ((u8 *) &((WavePool *) item)->particles[0].colorB)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    }
}

/**
 * @note Address: 0x8003C208
 * @note Size: 0x298
 * @note Match: 96.82% (fuzzy)
 *
 * Steps a wave pool by `dt`: while it is active, advances its noise time and
 * sets each particle's height from the noise at its position on top of a
 * base that eases from `base` to `peak` over `duration` seconds, growing the
 * owner's extents to hold the particle. Then advances the spin, wrapping it
 * between two limits, and in mode 4 cycles the hue and stores the color
 * packed into the pool. Returns 0.
 *
 * NonMatching: register numbering and the order of a few float loads.
 */
s32 StepWavePool(void *arg0, f32 dt) {
    WavePool *pool = (WavePool *) arg0;
    NoiseParticle *particle;
    Actor *owner = pool->owner;
    s32 i;
    Vec world;
    f32 top;
    f32 ratio;
    f32 shape;
    AlignedVec4 rgba;
    u32 packed;
    f32 spin;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time = pool->time + dt;
        for (; i < pool->count; i++, particle++) {
            ratio = pool->time / pool->duration;
            if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            shape = SinPoly(3.1415927f * ratio * 0.5f) * (pool->peak - pool->base) + pool->base;
            particle->height = pool->amplitude * noise3(particle->pos.x, pool->time, particle->pos.z) + shape;
            if (owner != NULL) {
                AddVec(&world, &owner->pos, &particle->pos);
                if (owner->vecA.x > world.x) {
                    owner->vecA.x = world.x;
                }
                if (owner->vecA.y > world.y) {
                    owner->vecA.y = world.y;
                }
                if (owner->vecA.z > world.z) {
                    owner->vecA.z = world.z;
                }
                if (owner->vecB.x < world.x) {
                    owner->vecB.x = world.x;
                }
                top = world.y + particle->height;
                if (owner->vecB.y < top) {
                    owner->vecB.y = top;
                }
                if (owner->vecB.z < world.z) {
                    owner->vecB.z = world.z;
                }
            }
        }
    }
    pool->spin = pool->spin + pool->spinRate;
    spin = pool->spin;
    if (spin > 6.2831855f) {
        pool->spin = spin - 6.2831855f;
    } else if (spin < -6.2831855f) {
        pool->spin = spin + 6.2831855f;
    }
    if ((pool->mode & 7) == 4) {
        AdvanceHue(pool->hsv, dt * 0.5f);
        HsvToRgb(rgba.v, pool->hsv);
        QuantizeColor4f((u8 *) &packed, rgba.v);
        pool->color = packed;
    }
    return 0;
}

/**
 * @note Address: 0x8003C4A0
 * @note Size: 0x340
 * @note Match: 99.52% (fuzzy)
 *
 * Draw callback of a TrailPool: every live particle is a quad facing the
 * camera, `size` either side of the point `origin + velocity * t`, in its
 * own color, with four of the texture-coordinate cells the pool's
 * `vertexArray` row picks. The camera matrix is moved to each particle, in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards if
 * SetActorTexturedBlendState had switched it off.
 */
void DrawTrailPool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    u32 packed;
    u8 color[4];
    u8 *c;
    s32 fogWasOn;
    s32 i;
    TrailParticle *p;

    if (((TrailPool *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = SetActorTexturedBlendState(item);
        if (((TrailPool *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows + ((TrailPool *) item)->vertexArray * 8, 4);
        p = ((TrailPool *) item)->particles;
        for (i = 0; i < ((TrailPool *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                ScaleAddVec((Vec *) in, &p->velocity, p->t, &p->origin);
                if (((TrailPool *) item)->flags & 0x20) {
                    TransformPoint(&cameraMtx.m[3][0], (Vec *) in, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = in[0][0];
                    cameraMtx.m[3][1] = in[0][1];
                    cameraMtx.m[3][2] = in[0][2];
                }
                in[0][0] = -p->size;
                in[0][1] = p->size;
                in[0][2] = 0.0f;
                in[1][0] = p->size;
                in[1][1] = p->size;
                in[1][2] = 0.0f;
                in[2][0] = p->size;
                in[2][1] = -p->size;
                in[2][2] = 0.0f;
                in[3][0] = -p->size;
                in[3][1] = -p->size;
                in[3][2] = 0.0f;
                TransformPoints(cameraMtx.m, in, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(in[0][0], in[0][1], in[0][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 0;
                GXPosition3f32(in[1][0], in[1][1], in[1][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 2;
                GXPosition3f32(in[2][0], in[2][1], in[2][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 3;
                GXPosition3f32(in[3][0], in[3][1], in[3][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x8003C7E0
 * @note Size: 0x300
 * @note Match: 100.00% (fuzzy)
 *
 * The task callback of a TrailPool: steps the particles (StepParticlePool),
 * works out how many to start this frame from emitRate and the unspent
 * fraction in emitAccum and, unless the pool is paused (flags bit 4), starts
 * that many free slots: each takes a lifetime, a color, a size, a t and a t
 * rate drawn from the pool's ranges, the rates that carry the color and size
 * to their end values over the lifetime, an origin at the emitter and a
 * direction picked inside the spawn cone. Always returns 0.
 */
s32 UpdateTrailPoolEmitter(void *arg0, f32 dt) {
    TrailPool *pool = (TrailPool *) arg0;
    s32 spawn;
    s32 i;
    f32 owed;
    TrailParticle *p;

    pool->liveCount = StepParticlePool(pool, dt);
    owed = (f32) pool->emitRate * dt + pool->emitAccum;
    spawn = (s32) owed;
    if (pool->bounds != NULL && !(pool->flags & 0x60)) {
        pool->pos = pool->bounds->pos;
    }
    if (!(pool->flags & 4)) {
        pool->emitAccum = owed - (f32) spawn;
    } else {
        pool->emitAccum = owed;
        spawn = 0;
    }

    p = pool->particles;
    for (i = 0; spawn > 0 && i < pool->count; i++, p++) {
        f32 invLife;
        f32 azimuth;
        f32 elevation;
        f32 elevationSin;
        f32 elevationCos;
        f32 azimuthSin;
        f32 azimuthCos;

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = IntegrateClampedValue(pool->life, pool->lifeSpread, 0.01f, 30.0f);
        invLife = 1.0f / p->lifetime;
        p->color[0] = IntegrateClampedValue(pool->colorStart[0], pool->colorSpread[0], 0.0f, 1.0f);
        p->color[1] = IntegrateClampedValue(pool->colorStart[1], pool->colorSpread[1], 0.0f, 1.0f);
        p->color[2] = IntegrateClampedValue(pool->colorStart[2], pool->colorSpread[2], 0.0f, 1.0f);
        p->color[3] = IntegrateClampedValue(pool->colorStart[3], pool->colorSpread[3], 0.0f, 1.0f);
        SubScaleFloat4(p->colorStep, pool->colorEnd, p->color, invLife);
        p->size = IntegrateClampedValue(pool->size, pool->sizeSpread, 0.001f, 10.0f);
        p->sizeRate = invLife * (pool->sizeEnd - p->size);
        p->t = IntegrateClampedValue(pool->tStart, pool->tSpread, 0.0f, 100.0f);
        azimuth = 2.0f * (3.1415927f * MTRandomFloat());
        elevation = (3.1415927f * (pool->coneAngle * MTRandomFloat())) / 180.0f;
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        p->tRate = IntegrateClampedValue(pool->tRate, pool->tRateSpread, -250.0f, 250.0f);
        spawn--;
        p->origin = pool->pos;
        pool->liveCount++;
    }
    return 0;
}

/**
 * @note Address: 0x8003CAE0
 * @note Size: 0x1B0
 * @note Match: 100% (fuzzy)
 *
 * Steps every particle of `pool` whose age is not negative by `dt` seconds:
 * ages it (retiring it once it reaches its lifetime), advances its `t`
 * (retiring it when that reaches 0) and its first channel, steps its color
 * (AddScaledVec4), places it at origin + velocity * t and grows the pool's
 * bounds to include that point. Returns how many were stepped.
 */
s32 StepParticlePool(TrailPool *pool, f32 dt) {
    f32 zero;
    TrailParticle *p;
    s32 i;
    s32 live;
    Actor *bounds = pool->bounds;
    Vec pos;
    f32 age;
    f32 t;

    p = pool->particles;
    zero = 0.0f;
    i = 0;
    live = 0;
    for (; i < pool->count; i++, p++) {
        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }
        p->t = p->t + p->tRate;
        if (p->t <= zero) {
            p->age = -1.0f;
            continue;
        }
        p->size = p->size + p->sizeRate;
        AddScaledVec4(p->color, p->colorStep, dt);
        if (bounds != NULL) {
            t = p->t;
            ScaleAddVec(&pos, &p->velocity, t, &p->origin);
            if (bounds->extentMin.x > pos.x) {
                bounds->extentMin.x = pos.x;
            }
            if (bounds->extentMin.y > pos.y) {
                bounds->extentMin.y = pos.y;
            }
            if (bounds->extentMin.z > pos.z) {
                bounds->extentMin.z = pos.z;
            }
            if (bounds->extentMax.x < pos.x) {
                bounds->extentMax.x = pos.x;
            }
            if (bounds->extentMax.y < pos.y) {
                bounds->extentMax.y = pos.y;
            }
            if (bounds->extentMax.z < pos.z) {
                bounds->extentMax.z = pos.z;
            }
        }
        live++;
    }
    return live;
}

/**
 * @note Address: 0x8003CC90
 * @note Size: 0x214
 * @note Match: 90.49% (fuzzy)
 *
 * Builds the ribbon pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (UpdateRibbonPool is the callback), links it to
 * `owner`, copies the values in (with two per-step values worked out from
 * the ranges at +0x48/+0x50 and +0x54/+0x5C), unpacks the six colors to
 * floats, clears two of the color slots and marks every particle unused.
 *
 * NonMatching: register numbering and scheduling - retail loads the color
 * scale pair once for all six unpacks where each UnpackColor4f loads it
 * itself.
 */
void BuildRibbonPool(Actor *owner, s32 index, void *params) {
    RibbonPoolParams *p = (RibbonPoolParams *) params;
    RibbonPool *pool;
    RibbonParticle *particle;
    s32 i;
    u32 packed0;
    u32 packed1;
    u32 packed2;
    u32 packed3;
    u32 packed4;
    u32 packed5;

    pool = AllocTask(p->taskCount, NULL, UpdateRibbonPool, 0, 0x80);
    if (pool != NULL) {
        ((RibbonPool **) ((u8 *) owner + 0x68))[index] = pool;
        pool->bounds = (Actor *) owner;
        pool->flags = 0;
        pool->emitRate = p->unk4;
        pool->life = p->unk8;
        pool->lifeSpread = p->unkC;
        pool->length = p->unk10;
        pool->lengthEnd = p->unk14;
        pool->lengthSpread = 0.25f * (pool->lengthEnd - pool->length);
        pool->width = p->unk18;
        pool->widthEnd = p->unk1C;
        pool->widthSpread = 0.25f * (pool->widthEnd - pool->width);
        pool->t = p->unk20;
        pool->tSpread = p->unk24;
        packed0 = p->colors[0];
        UnpackColor4f(pool->color[0], (u8 *) &packed0, g_colorByteScale);
        packed1 = p->colors[1];
        UnpackColor4f(pool->color[2], (u8 *) &packed1, g_colorByteScale);
        packed2 = p->colors[2];
        UnpackColor4f(pool->color[4], (u8 *) &packed2, g_colorByteScale);
        packed3 = p->colors[3];
        UnpackColor4f(pool->color[1], (u8 *) &packed3, g_colorByteScale);
        packed4 = p->colors[4];
        UnpackColor4f(pool->color[3], (u8 *) &packed4, g_colorByteScale);
        packed5 = p->colors[5];
        UnpackColor4f(pool->color[5], (u8 *) &packed5, g_colorByteScale);
        pool->color[2][0] = 0.0f;
        pool->color[2][1] = 0.0f;
        pool->color[2][2] = 0.0f;
        pool->color[2][3] = 0.0f;
        pool->color[3][0] = 0.0f;
        pool->color[3][1] = 0.0f;
        pool->color[3][2] = 0.0f;
        pool->color[3][3] = 0.0f;
        pool->vertexArray = p->unk40;
        pool->state = 5;
        particle = pool->particles;
        for (i = 0; i < pool->count; i++, particle++) {
            particle->age = -1.0f;
        }
    }
}

/**
 * @note Address: 0x8003CEA4
 * @note Size: 0x45C
 * @note Match: 96.17% (fuzzy)
 *
 * Draw callback of a RibbonPool: every live particle is a ribbon quad along
 * `origin + velocity * t` to `origin + velocity * (t + length)`, as seen
 * from the camera: the far end `width` either side of the line, the near end
 * a quarter of that, the far corners in the head color and the near ones in
 * the tail color. The camera matrix is moved to each particle's origin, in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards if
 * SetActorTexturedBlendState had switched it off.
 */
void DrawRibbonPool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 corners[4][3];
    Vec perp;
    u32 tailPacked;
    u32 headPacked;
    u8 tailColor[4];
    u8 headColor[4];
    u8 *tailBytes;
    u8 *headBytes;
    s32 fogWasOn;
    s32 i;
    RibbonParticle *p;

    if (((RibbonPool *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        fogWasOn = SetActorTexturedBlendState(item);
        if (((RibbonPool *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows + ((RibbonPool *) item)->vertexArray * 8, 4);
        p = ((RibbonPool *) item)->particles;
        for (i = 0; i < ((RibbonPool *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                f32 reach;
                f32 half;
                f32 wholeNeg;

                QuantizeColor4f(tailColor, p->tailColor);
                tailPacked = *(u32 *) tailColor;
                QuantizeColor4f(headColor, p->headColor);
                headPacked = *(u32 *) headColor;
                tailBytes = (u8 *) &tailPacked;
                headBytes = (u8 *) &headPacked;
                ScaleVec((Vec *) corners[0], &p->velocity, p->t);
                reach = p->length + p->t;
                ScaleVec((Vec *) corners[1], &p->velocity, reach);
                if (((RibbonPool *) item)->flags & 0x20) {
                    TransformPoint(&cameraMtx.m[3][0], &p->origin, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->origin.x;
                    cameraMtx.m[3][1] = p->origin.y;
                    cameraMtx.m[3][2] = p->origin.z;
                }
                ComputeNormalizedDelta((Vec *) corners[2], (Vec *) corners[0], (Vec *) corners[1]);
                perp.x = corners[2][1];
                perp.y = -corners[2][0];
                perp.z = 0.0f;
                half = 0.25f * p->width;
                wholeNeg = 0.25f * -p->width;
                ScaleAddVec((Vec *) corners[2], &perp, half, (Vec *) corners[0]);
                ScaleAddVec((Vec *) corners[3], &perp, wholeNeg, (Vec *) corners[0]);
                ScaleAddVec((Vec *) corners[0], &perp, -p->width, (Vec *) corners[1]);
                ScaleAddVec((Vec *) corners[1], &perp, p->width, (Vec *) corners[1]);
                TransformPoints(cameraMtx.m, corners, corners, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(corners[0][0], corners[0][1], corners[0][2]);
                GXColor4u8(headBytes[0], headBytes[1], headBytes[2], headBytes[3]);
                GXWGFifo.u8 = 0;
                GXPosition3f32(corners[1][0], corners[1][1], corners[1][2]);
                GXColor4u8(headBytes[0], headBytes[1], headBytes[2], headBytes[3]);
                GXWGFifo.u8 = 2;
                GXPosition3f32(corners[2][0], corners[2][1], corners[2][2]);
                GXColor4u8(tailBytes[0], tailBytes[1], tailBytes[2], tailBytes[3]);
                GXWGFifo.u8 = 3;
                GXPosition3f32(corners[3][0], corners[3][1], corners[3][2]);
                GXColor4u8(tailBytes[0], tailBytes[1], tailBytes[2], tailBytes[3]);
                GXWGFifo.u8 = 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x8003D300
 * @note Size: 0x4C4
 * @note Match: 97.66% (fuzzy)
 *
 * The task callback of a RibbonPool. Every live ribbon ages by `dt` (a ribbon
 * past its lifetime is freed), grows by its length and width rates and has its
 * colors advanced; the bounds of the owning actor are stretched over each far
 * end `origin + velocity * (t + length)`. Then the new ribbons owed this frame
 * (emitRate and the unspent fraction in emitAccum, none while paused, flags
 * bit 4) are started in free slots: each takes a lifetime, colors, a width,
 * a length and a t drawn from the pool's ranges, the rates that carry the
 * colors, width and length to their end values over the lifetime, the
 * emitter's position as its origin and a direction in the xy plane. Always
 * returns 0.
 */
s32 UpdateRibbonPool(void *arg0, f32 dt) {
    RibbonPool *pool = (RibbonPool *) arg0;
    RibbonParticle *particles = pool->particles;
    Actor *bounds = pool->bounds;
    RibbonParticle *p;
    s32 live;
    s32 spawn;
    s32 i;
    f32 owed;
    f32 age;

    live = 0;
    p = particles;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->age < 0.0f) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }
        p->length = p->lengthRate * dt + p->length;
        p->width = p->widthRate * dt + p->width;
        AddScaledVec4(p->tailColor, p->tailColorStep, dt);
        AddScaledVec4(p->headColor, p->headColorStep, dt);
        if (bounds != NULL) {
            f32 reach = p->length + p->t;
            Vec end;

            ScaleAddVec(&end, &p->velocity, reach, &p->origin);
            if (bounds->extentMin.x > end.x) {
                bounds->extentMin.x = end.x;
            }
            if (bounds->extentMin.y > end.y) {
                bounds->extentMin.y = end.y;
            }
            if (bounds->extentMin.z > end.z) {
                bounds->extentMin.z = end.z;
            }
            if (bounds->extentMax.x < end.x) {
                bounds->extentMax.x = end.x;
            }
            if (bounds->extentMax.y < end.y) {
                bounds->extentMax.y = end.y;
            }
            if (bounds->extentMax.z < end.z) {
                bounds->extentMax.z = end.z;
            }
        }
        live++;
    }
    pool->liveCount = live;

    owed = (f32) pool->emitRate * dt + pool->emitAccum;
    spawn = (s32) owed;
    if (pool->bounds != NULL && !(pool->flags & 0x60)) {
        pool->pos = pool->bounds->pos;
    }
    if (!(pool->flags & 4)) {
        pool->emitAccum = owed - (f32) spawn;
    } else {
        pool->emitAccum = owed;
        spawn = 0;
    }

    p = particles;
    for (i = 0; spawn > 0 && i < pool->count; i++, p++) {
        f32 invLife;
        f32 azimuth;
        f32 elevationSin;
        f32 elevationCos;
        f32 azimuthSin;
        f32 azimuthCos;

        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        p->lifetime = IntegrateClampedValue(pool->life, pool->lifeSpread, 0.01f, 30.0f);
        invLife = 1.0f / p->lifetime;
        p->tailColor[0] = IntegrateClampedValue(pool->color[0][0], pool->color[2][0], 0.0f, 1.0f);
        p->tailColor[1] = IntegrateClampedValue(pool->color[0][1], pool->color[2][1], 0.0f, 1.0f);
        p->tailColor[2] = IntegrateClampedValue(pool->color[0][2], pool->color[2][2], 0.0f, 1.0f);
        p->tailColor[3] = IntegrateClampedValue(pool->color[0][3], pool->color[2][3], 0.0f, 1.0f);
        SubScaleFloat4(p->tailColorStep, pool->color[4], p->tailColor, invLife);
        p->headColor[0] = IntegrateClampedValue(pool->color[1][0], pool->color[3][0], 0.0f, 1.0f);
        p->headColor[1] = IntegrateClampedValue(pool->color[1][1], pool->color[3][1], 0.0f, 1.0f);
        p->headColor[2] = IntegrateClampedValue(pool->color[1][2], pool->color[3][2], 0.0f, 1.0f);
        p->headColor[3] = IntegrateClampedValue(pool->color[1][3], pool->color[3][3], 0.0f, 1.0f);
        SubScaleFloat4(p->headColorStep, pool->color[5], p->headColor, invLife);
        p->width = IntegrateClampedValue(pool->width, pool->widthSpread, 0.001f, 10.0f);
        p->widthRate = invLife * (pool->widthEnd - p->width);
        p->length = IntegrateClampedValue(pool->length, pool->lengthSpread, 0.0f, 100.0f);
        p->lengthRate = invLife * (pool->lengthEnd - p->length);
        azimuth = 2.0f * (3.1415927f * MTRandomFloat());
        SinCosPoly(&elevationSin, &elevationCos, 3.1415927f * MTRandomFloat());
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = 0.0f;
        p->origin = pool->pos;
        p->t = IntegrateClampedValue(pool->t, pool->tSpread, 0.0f, 100.0f);
        spawn--;
        pool->liveCount++;
    }
    return 0;
}

/**
 * @note Address: 0x8003D7C4
 * @note Size: 0x488
 * @note Match: 93.47% (fuzzy)
 *
 * Builds the noise pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (StepNoisePool is the callback), links it to
 * `owner`, copies the values in and puts one particle on each of `count`
 * evenly spaced points of a ring of `radius` on the ground. Each particle's
 * two colors are the pool's own, or, per the color mode, the hue-shifting
 * versions of them: the hue of the first (mode 1), the second (mode 2) or
 * both (mode 3) steps a count-th of the way round the color wheel from one
 * particle to the next.
 */
void BuildNoisePool(Actor *owner, s32 index, void *params) {
    NoisePoolParams *p = (NoisePoolParams *) params;
    NoisePool *pool;
    NoiseParticle *particle;
    AlignedVec4 rgbA;
    AlignedVec4 rgbB;
    AlignedVec4 hsvA;
    AlignedVec4 hsvB;
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 hueStep;
    f32 angleStep;
    f32 radius;
    s32 i;

    pool = AllocTask(p->count, NULL, StepNoisePool, 0, 0x18);
    if (pool != NULL) {
        ((NoisePool **) ((u8 *) owner + 0x68))[index] = pool;
        pool->owner = owner;
        pool->vertexArray = p->vertexArray;
        pool->flags |= 0x180;
        pool->active = p->count;
        pool->time = 0.0f;
        pool->spin = 0.0f;
        pool->spinRate = 3.1415927f * p->spinSpeed / 5400.0f;
        pool->base = p->base;
        pool->scale = p->scale;
        pool->mode = p->mode;
        pool->color = p->colorA;
        pool->colorB = p->colorB;
        rgbA.v[0] = (f32) ((u8 *) &pool->color)[0] / 255.0f;
        rgbA.v[1] = (f32) ((u8 *) &pool->color)[1] / 255.0f;
        rgbA.v[2] = (f32) ((u8 *) &pool->color)[2] / 255.0f;
        rgbA.v[3] = (f32) ((u8 *) &pool->color)[3] / 255.0f;
        rgbB.v[0] = (f32) ((u8 *) &pool->colorB)[0] / 255.0f;
        rgbB.v[1] = (f32) ((u8 *) &pool->colorB)[1] / 255.0f;
        rgbB.v[2] = (f32) ((u8 *) &pool->colorB)[2] / 255.0f;
        rgbB.v[3] = (f32) ((u8 *) &pool->colorB)[3] / 255.0f;
        RgbToHsv(hsvA.v, rgbA.v);
        RgbToHsv(hsvB.v, rgbB.v);
        particle = pool->particles;
        angle = 0.0f;
        pool->hsv[0] = hsvA.v[0];
        pool->hsv[1] = hsvA.v[1];
        pool->hsv[2] = hsvA.v[2];
        pool->hsv[3] = hsvA.v[3];
        radius = p->radius;
        hueStep = 1.0f / (f32) p->count;
        angleStep = 6.2831855f / (f32) p->count;
        for (i = 0; i < p->count; i++, particle++) {
            SinCosPoly(&sinA, &cosA, angle);
            particle->pos.x = radius * cosA;
            particle->pos.y = 0.0f;
            particle->pos.z = radius * sinA;
            switch (p->mode) {
            case 0:
            default:
                particle->colorA = pool->color;
                particle->colorB = pool->colorB;
                break;
            case 1: {
                u8 packed[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packed, rgbA.v);
                particle->colorA = *(u32 *) packed;
                particle->colorB = pool->colorB;
                break;
            }
            case 2: {
                u8 packed[4];

                HsvToRgb(rgbB.v, hsvB.v);
                particle->colorA = pool->color;
                QuantizeColor4f(packed, rgbB.v);
                particle->colorB = *(u32 *) packed;
                break;
            }
            case 3: {
                u8 packedA[4];
                u8 packedB[4];

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(packedA, rgbA.v);
                particle->colorA = *(u32 *) packedA;
                HsvToRgb(rgbB.v, hsvB.v);
                QuantizeColor4f(packedB, rgbB.v);
                particle->colorB = *(u32 *) packedB;
                break;
            }
            }
            AdvanceHue(hsvA.v, hueStep);
            AdvanceHue(hsvB.v, hueStep);
            particle->height = pool->base;
            angle = angle + angleStep;
        }
        pool->state = 4;
    }
}

/**
 * @note Address: 0x8003DC4C
 * @note Size: 0x570
 * @note Match: 98.60% (fuzzy)
 *
 * Draw callback of a NoisePool: a triangle strip with a pair of vertices per
 * particle, one on the ground at its position and one `height` above it, each
 * with a texture coordinate from the pool's `vertexArray` row (the row's two
 * corners, swapped every pair). The colors are the pool's own while its mode
 * is 4 (the hue-shifting one) and each particle's otherwise. The strip is drawn
 * in the node's space turned about the vertical by `spin`, with blending on, Z
 * not written and the culled face flipped every draw (flag 0x200); the first
 * pair is repeated at the end to close the loop. DrawWavePool is the same draw
 * for the other pool.
 *
 * NonMatching: retail walks the particles with a pointer that starts at
 * `particles` while this indexes them from `item`, which moves the loop's
 * registers around.
 */
void DrawNoisePool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 spinMtx;
    s16 *row;
    s32 i;
    s32 corner;

    if (((NoisePool *) item)->active > 0) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        if (fabsf(((NoisePool *) item)->spin) > kFloatEpsilon) {
            RotYToMtx44(spinMtx.m, ((NoisePool *) item)->spin);
            ConcatMtx44(worldMtx.m, spinMtx.m, worldMtx.m);
        }
        SetChannelMtx(0, worldMtx.m);
        if (((NoisePool *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((NoisePool *) item)->textureName);
        }
        BindTextTexture(-1);
        SetTexObjByIndex(0, ((NoisePool *) item)->texture);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        if (((NoisePool *) item)->flags & 0x200) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        } else {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
        }
        ((NoisePool *) item)->flags ^= 0x200;
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        row = (s16 *) (g_ringUvRows + ((NoisePool *) item)->vertexArray * 8);
        if (((NoisePool *) item)->mode == 4) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((NoisePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((NoisePool *) item)->count; i++) {
                GXPosition3f32(((NoisePool *) item)->particles[i].pos.x, ((NoisePool *) item)->particles[i].pos.y, ((NoisePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((NoisePool *) item)->color)[0], ((u8 *) &((NoisePool *) item)->color)[1],
                           ((u8 *) &((NoisePool *) item)->color)[2], ((u8 *) &((NoisePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((NoisePool *) item)->particles[i].pos.x, ((NoisePool *) item)->particles[i].pos.y + ((NoisePool *) item)->particles[i].height, ((NoisePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((NoisePool *) item)->color)[0], ((u8 *) &((NoisePool *) item)->color)[1],
                           ((u8 *) &((NoisePool *) item)->color)[2], ((u8 *) &((NoisePool *) item)->color)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((NoisePool *) item)->particles[0].pos.x, ((NoisePool *) item)->particles[0].pos.y, ((NoisePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((NoisePool *) item)->color)[0], ((u8 *) &((NoisePool *) item)->color)[1],
                       ((u8 *) &((NoisePool *) item)->color)[2], ((u8 *) &((NoisePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((NoisePool *) item)->particles[0].pos.x, ((NoisePool *) item)->particles[0].pos.y + ((NoisePool *) item)->particles[0].height, ((NoisePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((NoisePool *) item)->color)[0], ((u8 *) &((NoisePool *) item)->color)[1],
                       ((u8 *) &((NoisePool *) item)->color)[2], ((u8 *) &((NoisePool *) item)->color)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        } else {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (((NoisePool *) item)->active + 1) * 2);
            corner = 0;
            for (i = 0; i < ((NoisePool *) item)->count; i++) {
                GXPosition3f32(((NoisePool *) item)->particles[i].pos.x, ((NoisePool *) item)->particles[i].pos.y, ((NoisePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((NoisePool *) item)->particles[i].colorA)[0], ((u8 *) &((NoisePool *) item)->particles[i].colorA)[1], ((u8 *) &((NoisePool *) item)->particles[i].colorA)[2], ((u8 *) &((NoisePool *) item)->particles[i].colorA)[3]);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(((NoisePool *) item)->particles[i].pos.x, ((NoisePool *) item)->particles[i].pos.y + ((NoisePool *) item)->particles[i].height, ((NoisePool *) item)->particles[i].pos.z);
                GXColor4u8(((u8 *) &((NoisePool *) item)->particles[i].colorB)[0], ((u8 *) &((NoisePool *) item)->particles[i].colorB)[1], ((u8 *) &((NoisePool *) item)->particles[i].colorB)[2], ((u8 *) &((NoisePool *) item)->particles[i].colorB)[3]);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(((NoisePool *) item)->particles[0].pos.x, ((NoisePool *) item)->particles[0].pos.y, ((NoisePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((NoisePool *) item)->particles[0].colorA)[0], ((u8 *) &((NoisePool *) item)->particles[0].colorA)[1], ((u8 *) &((NoisePool *) item)->particles[0].colorA)[2], ((u8 *) &((NoisePool *) item)->particles[0].colorA)[3]);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(((NoisePool *) item)->particles[0].pos.x, ((NoisePool *) item)->particles[0].pos.y + ((NoisePool *) item)->particles[0].height, ((NoisePool *) item)->particles[0].pos.z);
            GXColor4u8(((u8 *) &((NoisePool *) item)->particles[0].colorB)[0], ((u8 *) &((NoisePool *) item)->particles[0].colorB)[1], ((u8 *) &((NoisePool *) item)->particles[0].colorB)[2], ((u8 *) &((NoisePool *) item)->particles[0].colorB)[3]);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    }
}

/**
 * @note Address: 0x8003E1BC
 * @note Size: 0x218
 * @note Match: 97.81% (fuzzy)
 *
 * Steps a noise pool by `dt`: while it is active, advances its noise time
 * and sets each particle's height from the noise at its position, growing
 * the owner's extents to hold the particle (its height added to the top).
 * Then advances the spin, wrapping it between two limits, and in mode 4
 * cycles the hue (its value wraps at 1.0f) and stores the color
 * packed into the pool. Returns 0.
 *
 * NonMatching: register numbering and the order of a few float loads.
 */
s32 StepNoisePool(void *arg0, f32 dt) {
    NoisePool *pool = (NoisePool *) arg0;
    NoiseParticle *particle;
    Actor *owner = pool->owner;
    s32 i;
    Vec world;
    f32 top;
    AlignedVec4 rgba;
    u32 packed;
    f32 spin;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time = pool->time + dt;
        for (; i < pool->count; i++, particle++) {
            particle->height = pool->scale * noise3(particle->pos.x, pool->time, particle->pos.z) + pool->base;
            if (owner != NULL) {
                AddVec(&world, &owner->pos, &particle->pos);
                if (owner->vecA.x > world.x) {
                    owner->vecA.x = world.x;
                }
                if (owner->vecA.y > world.y) {
                    owner->vecA.y = world.y;
                }
                if (owner->vecA.z > world.z) {
                    owner->vecA.z = world.z;
                }
                if (owner->vecB.x < world.x) {
                    owner->vecB.x = world.x;
                }
                top = world.y + particle->height;
                if (owner->vecB.y < top) {
                    owner->vecB.y = top;
                }
                if (owner->vecB.z < world.z) {
                    owner->vecB.z = world.z;
                }
            }
        }
    }
    pool->spin = pool->spin + pool->spinRate;
    spin = pool->spin;
    if (spin > 6.2831855f) {
        pool->spin = spin - 6.2831855f;
    } else if (spin < -6.2831855f) {
        pool->spin = spin + 6.2831855f;
    }
    if (pool->mode == 4) {
        AdvanceHue(pool->hsv, dt * 0.5f);
        HsvToRgb(rgba.v, pool->hsv);
        QuantizeColor4f((u8 *) &packed, rgba.v);
        pool->color = packed;
    }
    return 0;
}
