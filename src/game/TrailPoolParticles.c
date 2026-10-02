#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawTrailPool.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TrailPool.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/UpdateTrailPoolEmitter.h"
#include "game/fn_800ABD74.h"

extern u8 lbl_8024FAA0[]; /* the texture-coordinate tables, 8 bytes a row */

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
        fn_800ABD74(item, node, cameraMtx.m);
        fogWasOn = SetActorTexturedBlendState(item);
        if (((TrailPool *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((TrailPool *) item)->vertexArray * 8, 4);
        p = ((TrailPool *) item)->particles;
        for (i = 0; i < ((TrailPool *) item)->count; i++, p++) {
            if (p->age >= lbl_8029D210) {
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
                in[0][2] = lbl_8029D210;
                in[1][0] = p->size;
                in[1][1] = p->size;
                in[1][2] = lbl_8029D210;
                in[2][0] = p->size;
                in[2][1] = -p->size;
                in[2][2] = lbl_8029D210;
                in[3][0] = -p->size;
                in[3][1] = -p->size;
                in[3][2] = lbl_8029D210;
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

        if (p->age >= lbl_8029D210) {
            continue;
        }
        p->age = lbl_8029D210;
        p->lifetime = IntegrateClampedValue(pool->life, pool->lifeSpread, lbl_8029D240, lbl_8029D244);
        invLife = lbl_8029D228 / p->lifetime;
        p->color[0] = IntegrateClampedValue(pool->colorStart[0], pool->colorSpread[0], lbl_8029D210, lbl_8029D228);
        p->color[1] = IntegrateClampedValue(pool->colorStart[1], pool->colorSpread[1], lbl_8029D210, lbl_8029D228);
        p->color[2] = IntegrateClampedValue(pool->colorStart[2], pool->colorSpread[2], lbl_8029D210, lbl_8029D228);
        p->color[3] = IntegrateClampedValue(pool->colorStart[3], pool->colorSpread[3], lbl_8029D210, lbl_8029D228);
        SubScaleFloat4(p->colorStep, pool->colorEnd, p->color, invLife);
        p->size = IntegrateClampedValue(pool->size, pool->sizeSpread, lbl_8029D248, lbl_8029D24C);
        p->sizeRate = invLife * (pool->sizeEnd - p->size);
        p->t = IntegrateClampedValue(pool->tStart, pool->tSpread, lbl_8029D210, lbl_8029D250);
        azimuth = lbl_8029D254 * (lbl_8029D21C * MTRandomFloat());
        elevation = (lbl_8029D21C * (pool->coneAngle * MTRandomFloat())) / lbl_8029D258;
        SinCosPoly(&elevationSin, &elevationCos, elevation);
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = elevationSin * azimuthCos;
        p->tRate = IntegrateClampedValue(pool->tRate, pool->tRateSpread, lbl_8029D25C, lbl_8029D260);
        spawn--;
        p->origin = pool->pos;
        pool->liveCount++;
    }
    return 0;
}
