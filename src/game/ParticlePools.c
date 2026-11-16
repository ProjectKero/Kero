#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/ParticleTasks.h"
#include "game/ParticleEmitter.h"
#include "game/PsVec.h"
#include "game/TrailPool.h"
#include "game/ParticlePools.h"
#include "game/WavePool.h"
#include "game/RibbonPool.h"
#include "game/NoisePool.h"
#include "game/Actor.h"
#include "game/AlignedVec4.h"
#include "game/HsvConversion.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/TrigPoly.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/CameraMatrices.h"
#include "game/RenderPipeline.h"
#include "game/MathConstants.h"
#include "game/Mtx44.h"
#include "game/ParticleBlades.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/fabsf.h"
#include "perlin/noise.h"
#include "game/Vec3Math.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>

/* The parameters of mode 3 (build a pool). */
typedef struct TrailPoolParams {
    s32 taskCount;   /* 0x00: the AllocParticleTask count */
    s32 emitRate;    /* 0x04: particles per second */
    f32 life;        /* 0x08: seconds */
    f32 lifeSpread;  /* 0x0C */
    f32 tRate;       /* 0x10 */
    f32 tRateSpread; /* 0x14 */
    f32 coneAngle;   /* 0x18: half-angle of the spawn cone in degrees */
    f32 tStart;      /* 0x1C */
    f32 tSpread;     /* 0x20 */
    f32 size;        /* 0x24 */
    f32 sizeEnd;     /* 0x28 */
    GXColor colorA;  /* 0x2C: the pool's colorStart */
    GXColor colorB;  /* 0x30: its colorEnd */
    GXColor colorC;  /* 0x34: its colorSpread */
    s32 vertexArray; /* 0x38: narrowed to the pool's u16 vertexArray */
} TrailPoolParams;

/* Turns the hue of `hsva` on by `delta` of the color wheel (the hue runs from
 * 0 to 1 and wraps). */
static inline void AdvanceHue(f32 *hsva, f32 delta) {
    hsva[0] = hsva[0] + delta;
    if (hsva[0] >= 1.0f) {
        hsva[0] = hsva[0] - 1.0f;
    }
}

/**
 * @note Address: 0x8003E1BC
 * @note Size: 0x218
 *
 * Steps a noise pool by `dt`: while it is active, advances its noise time
 * and sets each particle's height from the noise at its position, growing
 * the owner's extents to hold the particle (its height added to the top).
 * Then advances the spin, wrapping it between two limits, and in mode 4
 * cycles the hue (its value wraps at 1.0f) and stores the color
 * packed into the pool. Returns 0.
 */
s32 StepNoisePool(void *data, f32 dt) {
    NoisePool *pool = data;
    NoiseParticle *particle;
    Actor *owner = pool->header.bounds;
    s32 i;
    Vec world;
    AlignedVec4 rgba;
    GXColor packed;
    f32 spin;
    f32 *hsvV;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time += dt;
        for (; i < pool->header.count; particle++, i++) {
            particle->height = pool->scale * noise3(particle->pos.x, pool->time, particle->pos.z) + pool->base;
            if (owner != NULL) {
                AddVec(&world, &owner->pos, &particle->pos);
                if (owner->extentMin.x > world.x) {
                    owner->extentMin.x = world.x;
                }
                if (owner->extentMin.y > world.y) {
                    owner->extentMin.y = world.y;
                }
                if (owner->extentMin.z > world.z) {
                    owner->extentMin.z = world.z;
                }
                if (owner->extentMax.x < world.x) {
                    owner->extentMax.x = world.x;
                }
                if (owner->extentMax.y < world.y + particle->height) {
                    owner->extentMax.y = world.y + particle->height;
                }
                if (owner->extentMax.z < world.z) {
                    owner->extentMax.z = world.z;
                }
            }
        }
    }
    pool->spin += pool->spinRate;
    spin = pool->spin;
    if (spin > 2.0f * PI_F) {
        pool->spin = spin - 2.0f * PI_F;
    } else if (spin < -2.0f * PI_F) {
        pool->spin += 2.0f * PI_F;
    }
    if (pool->mode == POOL_MODE_CYCLE_COLOR) {
        hsvV = pool->hsv.v;
        AdvanceHue(hsvV, dt / 2.0f);
        HsvToRgb(rgba.v, hsvV);
        QuantizeColor4f(&packed, rgba.v);
        pool->color = packed;
    }
    return 0;
}

/**
 * @note Address: 0x8003DC4C
 * @note Size: 0x570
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
 */
void DrawNoisePool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    NoiseParticle *p;
    s32 j;
    AlignedMtx44 spinMtx;
    s16 *row;
    s32 i;
    NoisePool *pool;

    pool = item;
    if (pool->active > 0) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        if (fabsf(pool->spin) > kFloatEpsilon) {
            RotYToMtx44(spinMtx.m, pool->spin);
            ConcatMtx44(worldMtx.m, spinMtx.m, worldMtx.m);
        }
        SetChannelMtx(RS_MTX_MODEL, worldMtx.m);
        if (pool->header.texture == -1U) {
            ResolveParticleTaskManagerTexture(item, pool->header.textureName);
        }
        BindTexture(NO_TEXTURE);
        SetTexObjByIndex(0, pool->header.texture);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
        if (pool->header.flags & NOISE_POOL_FLAG_FLIP) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        } else {
            SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_FRONT);
        }
        pool->header.flags ^= NOISE_POOL_FLAG_FLIP;
        SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        SetTexCoordGenCount(1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        row = g_ringUvRows[pool->header.vertexArray];
        if (pool->mode == POOL_MODE_CYCLE_COLOR) {
            s32 corner;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (pool->active + 1) * 2);
            p = pool->particles;
            for (j = 0, corner = 0; j < pool->header.count; j++, p++) {
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(p->pos.x, p->pos.y + p->height, p->pos.z);
                GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y, pool->particles[0].pos.z);
            GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y + pool->particles[0].height, pool->particles[0].pos.z);
            GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
            GXEnd();
        } else {
            s32 corner;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (pool->active + 1) * 2);
            p = pool->particles;
            for (i = 0, corner = 0; i < pool->header.count; i++, p++) {
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(p->colorA.r, p->colorA.g, p->colorA.b, p->colorA.a);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(p->pos.x, p->pos.y + p->height, p->pos.z);
                GXColor4u8(p->colorB.r, p->colorB.g, p->colorB.b, p->colorB.a);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y, pool->particles[0].pos.z);
            GXColor4u8(pool->particles[0].colorA.r, pool->particles[0].colorA.g, pool->particles[0].colorA.b, pool->particles[0].colorA.a);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y + pool->particles[0].height, pool->particles[0].pos.z);
            GXColor4u8(pool->particles[0].colorB.r, pool->particles[0].colorB.g, pool->particles[0].colorB.b, pool->particles[0].colorB.a);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
            GXEnd();
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    }
}

/**
 * @note Address: 0x8003D7C4
 * @note Size: 0x488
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
void BuildNoisePool(Actor *owner, s32 index, NoisePoolParams *params) {
    NoisePool *pool;
    NoiseParticle *particle;
    AlignedVec4 rgbA;
    AlignedVec4 rgbB;
    AlignedVec4 hsvA;
    AlignedVec4 hsvB;
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 angleStep;
    f32 radius;
    f32 hueStep;
    s32 i;

    pool = AllocParticleTask(params->count, NULL, StepNoisePool, NULL, 0x18);
    if (pool != NULL) {
        owner->particleTasks[index] = pool;
        pool->header.bounds = owner;
        pool->header.vertexArray = params->vertexArray;
        pool->header.flags |= NOISE_POOL_FLAG_BUILT;
        pool->active = params->count;
        pool->time = 0.0f;
        pool->spin = 0.0f;
        pool->spinRate = PI_F * params->spinSpeed / 5400.0f;
        pool->base = params->base;
        pool->scale = params->scale;
        pool->mode = params->mode;
        pool->color = params->colorA;
        pool->colorB = params->colorB;
        rgbA.v[0] = pool->color.r / 255.0f;
        rgbA.v[1] = pool->color.g / 255.0f;
        rgbA.v[2] = pool->color.b / 255.0f;
        rgbA.v[3] = pool->color.a / 255.0f;
        rgbB.v[0] = pool->colorB.r / 255.0f;
        rgbB.v[1] = pool->colorB.g / 255.0f;
        rgbB.v[2] = pool->colorB.b / 255.0f;
        rgbB.v[3] = pool->colorB.a / 255.0f;
        RgbToHsv(hsvA.v, rgbA.v);
        RgbToHsv(hsvB.v, rgbB.v);
        particle = pool->particles;
        angle = 0.0f;
        pool->hsv = hsvA;
        radius = params->radius;
        hueStep = 1.0f / params->count;
        angleStep = 2.0f * PI_F / params->count;
        for (i = 0; i < (s32) params->count; i++, particle++) {
            SinCosPoly(&sinA, &cosA, angle);
            particle->pos.x = radius * cosA;
            particle->pos.y = 0.0f;
            particle->pos.z = radius * sinA;
            switch (params->mode) {
            case 0:
            default:
                particle->colorA = pool->color;
                particle->colorB = pool->colorB;
                break;
            case 1: {
                GXColor packed;

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(&packed, rgbA.v);
                particle->colorA = packed;
                particle->colorB = pool->colorB;
                break;
            }
            case 2: {
                GXColor packed;

                PsPair scale;

                HsvToRgb(rgbB.v, hsvB.v);
                scale = PsLoadPair(g_colorQuantizeScale255);
                particle->colorA = pool->color;
                QuantizeColor4fK(&packed, rgbB.v, scale);
                particle->colorB = packed;
                break;
            }
            case 3: {
                GXColor packedA;
                GXColor packedB;

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(&packedA, rgbA.v);
                particle->colorA = packedA;
                HsvToRgb(rgbB.v, hsvB.v);
                QuantizeColor4f(&packedB, rgbB.v);
                particle->colorB = packedB;
                break;
            }
            }
            AdvanceHue(hsvA.v, hueStep);
            AdvanceHue(hsvB.v, hueStep);
            particle->height = pool->base;
            angle += angleStep;
        }
        pool->header.kind = NOISE_POOL_BUILT;
    }
}

/**
 * @note Address: 0x8003D300
 * @note Size: 0x4C4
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
s32 UpdateRibbonPool(void *data, f32 dt) {
    RibbonPool *pool = data;
    Actor *bounds = pool->header.bounds;
    RibbonParticle *particles = pool->particles;
    s32 spawn;
    s32 live;
    s32 i;
    RibbonParticle *slot;
    RibbonParticle *p;
    s32 j;
    f32 owed;
    f32 age;

    p = particles;
    for (i = 0, live = 0; i < pool->header.count; i++, p++) {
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

    owed = pool->emitRate * dt + pool->emitAccum;
    spawn = owed;
    if (pool->header.bounds != NULL && !(pool->header.flags & PARTICLE_TASK_FIXED_POS)) {
        pool->pos = pool->header.bounds->pos;
    }
    if (!(pool->header.flags & PARTICLE_TASK_PAUSED)) {
        pool->emitAccum = owed - spawn;
    } else {
        pool->emitAccum = owed;
        spawn = 0;
    }

    slot = particles;
    for (j = 0; spawn > 0 && j < pool->header.count; j++, slot++) {
        f32 invLife;
        f32 azimuth;
        f32 elevationSin;
        f32 elevationCos;
        f32 azimuthSin;
        f32 azimuthCos;

        if (slot->age >= 0.0f) {
            continue;
        }
        slot->age = 0.0f;
        slot->lifetime = RandomSpreadClamped(pool->life, pool->lifeSpread, 0.01f, 30.0f);
        invLife = 1.0f / slot->lifetime;
        slot->tailColor[0] = RandomSpreadClamped(pool->color[0][0], pool->color[2][0], 0.0f, 1.0f);
        slot->tailColor[1] = RandomSpreadClamped(pool->color[0][1], pool->color[2][1], 0.0f, 1.0f);
        slot->tailColor[2] = RandomSpreadClamped(pool->color[0][2], pool->color[2][2], 0.0f, 1.0f);
        slot->tailColor[3] = RandomSpreadClamped(pool->color[0][3], pool->color[2][3], 0.0f, 1.0f);
        SubScaleFloat4(slot->tailColorStep, pool->color[4], slot->tailColor, invLife);
        slot->headColor[0] = RandomSpreadClamped(pool->color[1][0], pool->color[3][0], 0.0f, 1.0f);
        slot->headColor[1] = RandomSpreadClamped(pool->color[1][1], pool->color[3][1], 0.0f, 1.0f);
        slot->headColor[2] = RandomSpreadClamped(pool->color[1][2], pool->color[3][2], 0.0f, 1.0f);
        slot->headColor[3] = RandomSpreadClamped(pool->color[1][3], pool->color[3][3], 0.0f, 1.0f);
        SubScaleFloat4(slot->headColorStep, pool->color[5], slot->headColor, invLife);
        slot->width = RandomSpreadClamped(pool->width, pool->widthSpread, 0.001f, 10.0f);
        slot->widthRate = invLife * (pool->widthEnd - slot->width);
        slot->length = RandomSpreadClamped(pool->length, pool->lengthSpread, 0.0f, 100.0f);
        slot->lengthRate = invLife * (pool->lengthEnd - slot->length);
        azimuth = 2.0f * (PI_F * MTRandomFloat());
        SinCosPoly(&elevationSin, &elevationCos, PI_F * MTRandomFloat());
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        slot->velocity.x = elevationSin * azimuthSin;
        slot->velocity.y = elevationCos;
        slot->velocity.z = 0.0f;
        slot->origin = pool->pos;
        slot->t = RandomSpreadClamped(pool->t, pool->tSpread, 0.0f, 100.0f);
        spawn--;
        pool->liveCount++;
    }
    return 0;
}

/* Puts back what drawing a pool changed: fog when it was on, depth writes,
 * no blending, lighting. */
static inline void RestoreAfterPoolDraw(s32 fogWasOn) {
    if (fogWasOn != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
}

/**
 * @note Address: 0x8003CEA4
 * @note Size: 0x45C
 *
 * Draw callback of a RibbonPool: every live particle is a ribbon quad along
 * `origin + velocity * t` to `origin + velocity * (t + length)`, as seen
 * from the camera: the far end `width` either side of the line, the near end
 * a quarter of that, the far corners in the head color and the near ones in
 * the tail color. The camera matrix is moved to each particle's origin, in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards if
 * BeginAdditiveParticleDraw had switched it off.
 */
void DrawRibbonPool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    Vec corners[4];
    Vec perp;
    GXColor tailPacked;
    GXColor headPacked;
    s32 fogWasOn;
    s32 i;
    RibbonParticle *p;

    if (((RibbonPool *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        fogWasOn = BeginAdditiveParticleDraw(item);
        if (((RibbonPool *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[((RibbonPool *) item)->header.vertexArray], 4);
        p = ((RibbonPool *) item)->particles;
        for (i = 0; i < ((RibbonPool *) item)->header.count; i++, p++) {
            if (p->age >= 0.0f) {
                tailPacked = QuantizedColor(p->tailColor);
                headPacked = QuantizedColor(p->headColor);
                ScaleVec(&corners[0], &p->velocity, p->t);
                ScaleVec(&corners[1], &p->velocity, p->length + p->t);
                if (((RibbonPool *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                    TransformPoint(&cameraMtx.m[3][0], &p->origin, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->origin.x;
                    cameraMtx.m[3][1] = p->origin.y;
                    cameraMtx.m[3][2] = p->origin.z;
                }
                ComputeNormalizedDelta(&corners[2], &corners[0], &corners[1]);
                perp.x = corners[2].y;
                perp.y = -corners[2].x;
                perp.z = 0.0f;
                ScaleAddVec(&corners[3], &perp, 0.25f * -p->width, &corners[0]);
                ScaleAddVec(&corners[2], &perp, 0.25f * p->width, &corners[0]);
                ScaleAddVec(&corners[0], &perp, -p->width, &corners[1]);
                ScaleAddVec(&corners[1], &perp, p->width, &corners[1]);
                TransformPoints(cameraMtx.m, corners, corners, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(corners[0].x, corners[0].y, corners[0].z);
                GXColor4u8(headPacked.r, headPacked.g, headPacked.b, headPacked.a);
                GXTexCoord1x8(0);
                GXPosition3f32(corners[1].x, corners[1].y, corners[1].z);
                GXColor4u8(headPacked.r, headPacked.g, headPacked.b, headPacked.a);
                GXTexCoord1x8(2);
                GXPosition3f32(corners[2].x, corners[2].y, corners[2].z);
                GXColor4u8(tailPacked.r, tailPacked.g, tailPacked.b, tailPacked.a);
                GXTexCoord1x8(3);
                GXPosition3f32(corners[3].x, corners[3].y, corners[3].z);
                GXColor4u8(tailPacked.r, tailPacked.g, tailPacked.b, tailPacked.a);
                GXTexCoord1x8(1);
                GXEnd();
            }
        }
        RestoreAfterPoolDraw(fogWasOn);
    }
}

/* UnpackColor4fK with each half of the color addressed through its own
 * pointer: the red-green pair from `src`, `dst` and the blue-alpha pair from
 * `src + 2`, `dst + 2`. */
static inline void UnpackColorHalvesK(f32 *dst, void *src, register PsPair k) {
#ifdef __MWERKS__ // clang-format off
    register u8 *srcRG = src;
    register u8 *srcBA = srcRG + 2;
    register f32 *dstRG = dst;
    register f32 *dstBA = dst + 2;
    register f32 rg;
    register f32 ba;

    asm {
        psq_l    rg, 0(srcRG), 0, 2
        psq_l    ba, 0(srcBA), 0, 2
        ps_mul   rg, rg, k
        ps_mul   ba, ba, k
        psq_st   rg, 0(dstRG), 0, 0
        psq_st   ba, 0(dstBA), 0, 0
    }
#else // clang-format on
    UnpackColor4fK(dst, src, k);
#endif
}

/**
 * @note Address: 0x8003CC90
 * @note Size: 0x214
 *
 * Builds the ribbon pool of `owner` at `index` (owner+0x68 + index*4) from
 * `params`: allocates its task (UpdateRibbonPool is the callback), links it to
 * `owner`, copies the values in (with two per-step values worked out from
 * the ranges at +0x48/+0x50 and +0x54/+0x5C), unpacks the six colors to
 * floats, clears two of the color slots and marks every particle unused.
 */
void BuildRibbonPool(Actor *owner, s32 index, RibbonPoolParams *params) {
    RibbonPool *pool;
    RibbonParticle *particle;
    s32 i;
    GXColor packed0;
    GXColor packed1;
    GXColor packed2;
    GXColor packed3;
    GXColor packed4;
    GXColor packed5;
    PsPair scale;

    pool = AllocParticleTask(params->taskCount, NULL, UpdateRibbonPool, NULL, 0x80);
    if (pool != NULL) {
        owner->particleTasks[index] = pool;
        pool->header.bounds = owner;
        pool->header.flags = 0;
        pool->emitRate = params->emitRate;
        pool->life = params->life;
        pool->lifeSpread = params->lifeSpread;
        pool->length = params->length;
        pool->lengthEnd = params->lengthEnd;
        pool->lengthSpread = 0.25f * (pool->lengthEnd - pool->length);
        pool->width = params->width;
        pool->widthEnd = params->widthEnd;
        pool->widthSpread = 0.25f * (pool->widthEnd - pool->width);
        pool->t = params->t;
        pool->tSpread = params->tSpread;
        packed0 = params->colors[0];
        scale = UnpackColor4f(pool->color[0], &packed0, g_colorByteScale);
        packed1 = params->colors[1];
        UnpackColorHalvesK(pool->color[2], &packed1, scale);
        packed2 = params->colors[2];
        UnpackColorHalvesK(pool->color[4], &packed2, scale);
        packed3 = params->colors[3];
        UnpackColorHalvesK(pool->color[1], &packed3, scale);
        packed4 = params->colors[4];
        UnpackColorHalvesK(pool->color[3], &packed4, scale);
        packed5 = params->colors[5];
        UnpackColorHalvesK(pool->color[5], &packed5, scale);
        pool->color[3][2] = (pool->color[3][1] = (pool->color[3][0] = (pool->color[2][3] = (pool->color[2][2] = (pool->color[2][1] = (pool->color[2][0] = 0.0f))))));
        pool->color[3][3] = 0.0f;
        pool->header.vertexArray = params->vertexArray;
        pool->header.kind = RIBBON_POOL_BUILT;
        particle = pool->particles;
        for (i = 0; i < pool->header.count; i++, particle++) {
            particle->age = -1.0f;
        }
    }
}

/**
 * @note Address: 0x8003CAE0
 * @note Size: 0x1B0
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
    Actor *bounds = pool->header.bounds;
    Vec pos;
    f32 age;
    f32 t;

    p = pool->particles;
    zero = 0.0f;
    i = 0;
    live = 0;
    for (; i < pool->header.count; i++, p++) {
        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }
        p->t += p->tRate;
        if (p->t <= zero) {
            p->age = -1.0f;
            continue;
        }
        p->size += p->sizeRate;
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
 * @note Address: 0x8003C7E0
 * @note Size: 0x300
 *
 * The task callback of a TrailPool: steps the particles (StepParticlePool),
 * works out how many to start this frame from emitRate and the unspent
 * fraction in emitAccum and, unless the pool is paused (flags bit 4), starts
 * that many free slots: each takes a lifetime, a color, a size, a t and a t
 * rate drawn from the pool's ranges, the rates that carry the color and size
 * to their end values over the lifetime, an origin at the emitter and a
 * direction picked inside the spawn cone. Always returns 0.
 */
s32 UpdateTrailPoolEmitter(void *data, f32 dt) {
    TrailPool *pool = data;
    s32 spawn;
    s32 i;
    f32 owed;
    TrailParticle *p;

    pool->liveCount = StepParticlePool(pool, dt);
    owed = pool->emitRate * dt + pool->emitAccum;
    spawn = owed;
    if (pool->header.bounds != NULL && !(pool->header.flags & PARTICLE_TASK_FIXED_POS)) {
        pool->pos = pool->header.bounds->pos;
    }
    if (!(pool->header.flags & PARTICLE_TASK_PAUSED)) {
        pool->emitAccum = owed - spawn;
    } else {
        pool->emitAccum = owed;
        spawn = 0;
    }

    p = pool->particles;
    for (i = 0; spawn > 0 && i < pool->header.count; i++, p++) {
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
        p->lifetime = RandomSpreadClamped(pool->life, pool->lifeSpread, 0.01f, 30.0f);
        invLife = 1.0f / p->lifetime;
        p->color[0] = RandomSpreadClamped(pool->colorStart[0], pool->colorSpread[0], 0.0f, 1.0f);
        p->color[1] = RandomSpreadClamped(pool->colorStart[1], pool->colorSpread[1], 0.0f, 1.0f);
        p->color[2] = RandomSpreadClamped(pool->colorStart[2], pool->colorSpread[2], 0.0f, 1.0f);
        p->color[3] = RandomSpreadClamped(pool->colorStart[3], pool->colorSpread[3], 0.0f, 1.0f);
        SubScaleFloat4(p->colorStep, pool->colorEnd, p->color, invLife);
        p->size = RandomSpreadClamped(pool->size, pool->sizeSpread, 0.001f, 10.0f);
        p->sizeRate = invLife * (pool->sizeEnd - p->size);
        p->t = RandomSpreadClamped(pool->tStart, pool->tSpread, 0.0f, 100.0f);
        azimuth = 2.0f * (PI_F * MTRandomFloat());
        elevation = DEG_TO_RAD(pool->coneAngle * MTRandomFloat());
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        p->tRate = RandomSpreadClamped(pool->tRate, pool->tRateSpread, -250.0f, 250.0f);
        spawn--;
        p->origin = pool->pos;
        pool->liveCount++;
    }
    return 0;
}

/**
 * @note Address: 0x8003C4A0
 * @note Size: 0x340
 *
 * Draw callback of a TrailPool: every live particle is a quad facing the
 * camera, `size` either side of the point `origin + velocity * t`, in its
 * own color, with four of the texture-coordinate cells the pool's
 * `vertexArray` row picks. The camera matrix is moved to each particle, in
 * the node's space when `flags` has bit 0x20. Fog is put back afterwards if
 * BeginAdditiveParticleDraw had switched it off.
 */
void DrawTrailPool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    Vec in[4];
    GXColor packed;
    s32 fogWasOn;
    s32 i;
    TrailParticle *p;

    if (((TrailPool *) item)->liveCount > 0) {
        GetInverseViewRotation(item, node, cameraMtx.m);
        fogWasOn = BeginAdditiveParticleDraw(item);
        if (((TrailPool *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[((TrailPool *) item)->header.vertexArray], 4);
        p = ((TrailPool *) item)->particles;
        for (i = 0; i < ((TrailPool *) item)->header.count; i++, p++) {
            if (p->age >= 0.0f) {
                packed = QuantizedColor(p->color);
                ScaleAddVec(in, &p->velocity, p->t, &p->origin);
                if (((TrailPool *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                    TransformPoint(&cameraMtx.m[3][0], in, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = in[0].x;
                    cameraMtx.m[3][1] = in[0].y;
                    cameraMtx.m[3][2] = in[0].z;
                }
                in[0].x = -p->size;
                in[0].y = p->size;
                in[0].z = 0.0f;
                in[1].x = p->size;
                in[1].y = p->size;
                in[1].z = 0.0f;
                in[2].x = p->size;
                in[2].y = -p->size;
                in[2].z = 0.0f;
                in[3].x = -p->size;
                in[3].y = -p->size;
                in[3].z = 0.0f;
                TransformPoints(cameraMtx.m, in, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(in[0].x, in[0].y, in[0].z);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(0);
                GXPosition3f32(in[1].x, in[1].y, in[1].z);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(2);
                GXPosition3f32(in[2].x, in[2].y, in[2].z);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(3);
                GXPosition3f32(in[3].x, in[3].y, in[3].z);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(1);
                GXEnd();
            }
        }
        RestoreAfterPoolDraw(fogWasOn);
    }
}

/**
 * @note Address: 0x8003C208
 * @note Size: 0x298
 *
 * Steps a wave pool by `dt`: while it is active, advances its noise time and
 * sets each particle's height from the noise at its position on top of a
 * base that eases from `base` to `peak` over `duration` seconds, growing the
 * owner's extents to hold the particle. Then advances the spin, wrapping it
 * between two limits, and in mode 4 cycles the hue and stores the color
 * packed into the pool. Returns 0. Written like StepNoisePool.
 */
s32 StepWavePool(void *data, f32 dt) {
    WavePool *pool = data;
    NoiseParticle *particle;
    Actor *owner = pool->header.bounds;
    s32 i;
    Vec world;
    f32 ratio;
    f32 shape;
    AlignedVec4 rgba;
    GXColor packed;
    f32 spin;
    f32 *hsvV;

    if (pool->active > 0) {
        particle = pool->particles;
        i = 0;
        pool->time += dt;
        for (; i < pool->header.count; particle++, i++) {
            ratio = pool->time / pool->duration;
            if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            shape = SinPoly(PI_F * ratio / 2.0f);
            shape = shape * (pool->peak - pool->base) + pool->base;
            particle->height = pool->amplitude * noise3(particle->pos.x, pool->time, particle->pos.z) + shape;
            if (owner != NULL) {
                AddVec(&world, &owner->pos, &particle->pos);
                if (owner->extentMin.x > world.x) {
                    owner->extentMin.x = world.x;
                }
                if (owner->extentMin.y > world.y) {
                    owner->extentMin.y = world.y;
                }
                if (owner->extentMin.z > world.z) {
                    owner->extentMin.z = world.z;
                }
                if (owner->extentMax.x < world.x) {
                    owner->extentMax.x = world.x;
                }
                if (owner->extentMax.y < world.y + particle->height) {
                    owner->extentMax.y = world.y + particle->height;
                }
                if (owner->extentMax.z < world.z) {
                    owner->extentMax.z = world.z;
                }
            }
        }
    }
    pool->spin += pool->spinRate;
    spin = pool->spin;
    if (spin > 2.0f * PI_F) {
        pool->spin = spin - 2.0f * PI_F;
    } else if (spin < -2.0f * PI_F) {
        pool->spin += 2.0f * PI_F;
    }
    if ((pool->mode & 7) == POOL_MODE_CYCLE_COLOR) {
        hsvV = pool->hsv.v;
        AdvanceHue(hsvV, dt / 2.0f);
        HsvToRgb(rgba.v, hsvV);
        QuantizeColor4f(&packed, rgba.v);
        pool->color = packed;
    }
    return 0;
}

/**
 * @note Address: 0x8003BC88
 * @note Size: 0x580
 *
 * Draw callback of a WavePool: a triangle strip with a pair of vertices per
 * particle, one on the ground at its position and one `height` above it, each
 * with a texture coordinate from the pool's `vertexArray` row (the row's two
 * corners, swapped every pair). The colors are the pool's own while its mode's
 * low three bits are 4 (the hue-shifting one) and each particle's otherwise.
 * The strip is drawn in the node's space turned about the vertical by `spin`,
 * with blending on, Z not written and the culled face flipped every draw
 * (flag 0x200); the first pair is repeated at the end to close the loop.
 */
void DrawWavePool(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    NoiseParticle *p;
    s32 j;
    AlignedMtx44 spinMtx;
    s16 *row;
    s32 i;
    WavePool *pool;

    pool = item;
    if (pool->active > 0) {
        BuildNodeLocalToWorldMtx(worldMtx.m, node);
        if (fabsf(pool->spin) > kFloatEpsilon) {
            RotYToMtx44(spinMtx.m, pool->spin);
            ConcatMtx44(worldMtx.m, spinMtx.m, worldMtx.m);
        }
        SetChannelMtx(RS_MTX_MODEL, worldMtx.m);
        if (pool->header.texture == -1U) {
            ResolveParticleTaskManagerTexture(item, pool->header.textureName);
        }
        BindTexture(NO_TEXTURE);
        SetTexObjByIndex(0, pool->header.texture);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
        if (pool->header.flags & WAVE_POOL_FLAG_FLIP) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        } else {
            SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_FRONT);
        }
        pool->header.flags ^= WAVE_POOL_FLAG_FLIP;
        SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        SetTexCoordGenCount(1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        row = g_ringUvRows[pool->header.vertexArray];
        if ((pool->mode & 7) == POOL_MODE_CYCLE_COLOR) {
            s32 corner;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (pool->active + 1) * 2);
            p = pool->particles;
            for (j = 0, corner = 0; j < pool->header.count; j++, p++) {
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(p->pos.x, p->pos.y + p->height, p->pos.z);
                GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y, pool->particles[0].pos.z);
            GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y + pool->particles[0].height, pool->particles[0].pos.z);
            GXColor4u8(pool->color.r, pool->color.g, pool->color.b, pool->color.a);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
            GXEnd();
        } else {
            s32 corner;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (pool->active + 1) * 2);
            p = pool->particles;
            for (i = 0, corner = 0; i < pool->header.count; i++, p++) {
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(p->colorA.r, p->colorA.g, p->colorA.b, p->colorA.a);
                GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
                GXPosition3f32(p->pos.x, p->pos.y + p->height, p->pos.z);
                GXColor4u8(p->colorB.r, p->colorB.g, p->colorB.b, p->colorB.a);
                GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
                corner = (corner == 0) << 1;
            }
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y, pool->particles[0].pos.z);
            GXColor4u8(pool->particles[0].colorA.r, pool->particles[0].colorA.g, pool->particles[0].colorA.b, pool->particles[0].colorA.a);
            GXTexCoord2s16(row[corner * 2 + 2], row[corner * 2 + 3]);
            GXPosition3f32(pool->particles[0].pos.x, pool->particles[0].pos.y + pool->particles[0].height, pool->particles[0].pos.z);
            GXColor4u8(pool->particles[0].colorB.r, pool->particles[0].colorB.g, pool->particles[0].colorB.b, pool->particles[0].colorB.a);
            GXTexCoord2s16(row[corner * 2], row[corner * 2 + 1]);
            GXEnd();
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    }
}

/**
 * @note Address: 0x8003B7EC
 * @note Size: 0x49C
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
void BuildWavePool(Actor *owner, s32 index, WavePoolParams *params) {
    WavePool *pool;
    NoiseParticle *particle;
    AlignedVec4 rgbA;
    AlignedVec4 rgbB;
    AlignedVec4 hsvA;
    AlignedVec4 hsvB;
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 angleStep;
    f32 radius;
    f32 hueStep;
    s32 i;

    pool = AllocParticleTask(params->count, NULL, StepWavePool, NULL, 0x18);
    if (pool != NULL) {
        owner->particleTasks[index] = pool;
        pool->header.bounds = owner;
        pool->header.vertexArray = params->vertexArray;
        pool->header.flags |= WAVE_POOL_FLAG_BUILT;
        pool->active = params->count;
        pool->time = 0.0f;
        pool->spin = 0.0f;
        pool->spinRate = PI_F * params->spinSpeed / 5400.0f;
        pool->base = params->base;
        pool->peak = params->peak;
        pool->duration = params->duration;
        pool->amplitude = params->amplitude;
        pool->mode = params->mode;
        pool->color = params->colorA;
        pool->colorB = params->colorB;
        rgbA.v[0] = pool->color.r / 255.0f;
        rgbA.v[1] = pool->color.g / 255.0f;
        rgbA.v[2] = pool->color.b / 255.0f;
        rgbA.v[3] = pool->color.a / 255.0f;
        rgbB.v[0] = pool->colorB.r / 255.0f;
        rgbB.v[1] = pool->colorB.g / 255.0f;
        rgbB.v[2] = pool->colorB.b / 255.0f;
        rgbB.v[3] = pool->colorB.a / 255.0f;
        RgbToHsv(hsvA.v, rgbA.v);
        RgbToHsv(hsvB.v, rgbB.v);
        particle = pool->particles;
        angle = 0.0f;
        pool->hsv = hsvA;
        radius = params->radius;
        hueStep = 1.0f / params->count;
        angleStep = 2.0f * PI_F / params->count;
        for (i = 0; i < (s32) params->count; i++, particle++) {
            SinCosPoly(&sinA, &cosA, angle);
            particle->pos.x = radius * cosA;
            particle->pos.y = 0.0f;
            particle->pos.z = radius * sinA;
            switch (params->mode & 7) {
            case 0:
            default:
                particle->colorA = pool->color;
                particle->colorB = pool->colorB;
                break;
            case 1: {
                GXColor packed;

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(&packed, rgbA.v);
                particle->colorA = packed;
                particle->colorB = pool->colorB;
                break;
            }
            case 2: {
                GXColor packed;

                PsPair scale;

                HsvToRgb(rgbB.v, hsvB.v);
                scale = PsLoadPair(g_colorQuantizeScale255);
                particle->colorA = pool->color;
                QuantizeColor4fK(&packed, rgbB.v, scale);
                particle->colorB = packed;
                break;
            }
            case 3: {
                GXColor packedA;
                GXColor packedB;

                HsvToRgb(rgbA.v, hsvA.v);
                QuantizeColor4f(&packedA, rgbA.v);
                particle->colorA = packedA;
                HsvToRgb(rgbB.v, hsvB.v);
                QuantizeColor4f(&packedB, rgbB.v);
                particle->colorB = packedB;
                break;
            }
            }
            AdvanceHue(hsvA.v, hueStep);
            AdvanceHue(hsvB.v, hueStep);
            particle->height = pool->base;
            angle += angleStep;
        }
        pool->header.kind = WAVE_POOL_BUILT;
    }
}

/**
 * @note Address: 0x8003B620
 * @note Size: 0x1CC
 *
 * Builds the pool `owner`'s table holds at `index` (owner+0x68) as `kind`:
 * POOL_BUILD_NOISE runs BuildNoisePool, POOL_BUILD_RIBBON BuildRibbonPool and
 * POOL_BUILD_WAVE BuildWavePool on it with `params`; POOL_BUILD_TRAIL builds a
 * trail pool here. That allocates a task for the pool (UpdateTrailPoolEmitter
 * is its callback), links it to `owner`, copies `params` in (with three packed
 * colors unpacked to floats and the per-step value at +0x6C worked out from
 * +0x68/+0x70) and marks every particle unused. Any other kind builds
 * nothing.
 */
void BuildParticlePool(Actor *owner, s32 index, s32 kind, void *params) {
    TrailPoolParams *p = params;
    TrailPool *pool;
    s32 i;
    TrailParticle *particle;
    GXColor packedA;
    GXColor packedB;
    GXColor packedC;
    PsPair scale;

    switch (kind) {
    case POOL_BUILD_NOISE:
        BuildNoisePool(owner, index, params);
        break;
    case POOL_BUILD_WAVE:
        BuildWavePool(owner, index, params);
        break;
    case POOL_BUILD_RIBBON:
        BuildRibbonPool(owner, index, params);
        break;
    case POOL_BUILD_TRAIL:
        pool = AllocParticleTask(p->taskCount, NULL, UpdateTrailPoolEmitter, NULL, 0x50);
        if (pool != NULL) {
            owner->particleTasks[index] = pool;
            pool->header.bounds = owner;
            pool->header.flags = i = 0;
            pool->emitRate = p->emitRate;
            pool->life = p->life;
            pool->lifeSpread = p->lifeSpread;
            pool->tRate = p->tRate;
            pool->tRateSpread = p->tRateSpread;
            pool->coneAngle = p->coneAngle;
            pool->tStart = p->tStart;
            pool->tSpread = p->tSpread;
            pool->size = p->size;
            pool->sizeEnd = p->sizeEnd;
            pool->sizeSpread = 0.05f * (pool->sizeEnd - pool->size);
            packedA = p->colorA;
            scale = UnpackColor4f(pool->colorStart, &packedA, g_colorByteScale);
            packedB = p->colorB;
            UnpackColorHalvesK(pool->colorEnd, &packedB, scale);
            packedC = p->colorC;
            UnpackColorHalvesK(pool->colorSpread, &packedC, scale);
            pool->header.vertexArray = p->vertexArray;
            pool->header.kind = TRAIL_POOL_BUILT;
            particle = pool->particles;
            for (; i < pool->header.count; i++, particle++) {
                particle->age = -1.0f;
            }
        }
        break;
    }
}

static f32 PoolZeroFirst(void) { return 0.0f; }
