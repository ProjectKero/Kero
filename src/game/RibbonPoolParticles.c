#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/AddScaledVec4.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawRibbonPool.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"
#include "game/UpdateRibbonPool.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/RibbonPool.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SharedConstants.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_800ABD74.h"

extern const f32 lbl_8029D270;
extern u8 lbl_8024FAA0[]; /* the texture-coordinate tables, 8 bytes a row */

/**
 * @note Address: 0x8003CEA4
 * @note Size: 0x45C
 * @note Match: 96.20% (fuzzy)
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
        fn_800ABD74(item, node, cameraMtx.m);
        cameraMtx.m[3][0] = lbl_8029D210;
        cameraMtx.m[3][1] = lbl_8029D210;
        cameraMtx.m[3][2] = lbl_8029D210;
        fogWasOn = SetActorTexturedBlendState(item);
        if (((RibbonPool *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((RibbonPool *) item)->vertexArray * 8, 4);
        p = ((RibbonPool *) item)->particles;
        for (i = 0; i < ((RibbonPool *) item)->count; i++, p++) {
            if (p->age >= lbl_8029D210) {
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
                perp.z = lbl_8029D210;
                half = lbl_8029D270 * p->width;
                wholeNeg = lbl_8029D270 * -p->width;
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
        if (p->age < lbl_8029D210) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = lbl_8029D218;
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

        if (p->age >= lbl_8029D210) {
            continue;
        }
        p->age = lbl_8029D210;
        p->lifetime = IntegrateClampedValue(pool->life, pool->lifeSpread, lbl_8029D240, lbl_8029D244);
        invLife = lbl_8029D228 / p->lifetime;
        p->tailColor[0] = IntegrateClampedValue(pool->color[0][0], pool->color[2][0], lbl_8029D210, lbl_8029D228);
        p->tailColor[1] = IntegrateClampedValue(pool->color[0][1], pool->color[2][1], lbl_8029D210, lbl_8029D228);
        p->tailColor[2] = IntegrateClampedValue(pool->color[0][2], pool->color[2][2], lbl_8029D210, lbl_8029D228);
        p->tailColor[3] = IntegrateClampedValue(pool->color[0][3], pool->color[2][3], lbl_8029D210, lbl_8029D228);
        SubScaleFloat4(p->tailColorStep, pool->color[4], p->tailColor, invLife);
        p->headColor[0] = IntegrateClampedValue(pool->color[1][0], pool->color[3][0], lbl_8029D210, lbl_8029D228);
        p->headColor[1] = IntegrateClampedValue(pool->color[1][1], pool->color[3][1], lbl_8029D210, lbl_8029D228);
        p->headColor[2] = IntegrateClampedValue(pool->color[1][2], pool->color[3][2], lbl_8029D210, lbl_8029D228);
        p->headColor[3] = IntegrateClampedValue(pool->color[1][3], pool->color[3][3], lbl_8029D210, lbl_8029D228);
        SubScaleFloat4(p->headColorStep, pool->color[5], p->headColor, invLife);
        p->width = IntegrateClampedValue(pool->width, pool->widthSpread, lbl_8029D248, lbl_8029D24C);
        p->widthRate = invLife * (pool->widthEnd - p->width);
        p->length = IntegrateClampedValue(pool->length, pool->lengthSpread, lbl_8029D210, lbl_8029D250);
        p->lengthRate = invLife * (pool->lengthEnd - p->length);
        azimuth = lbl_8029D254 * (lbl_8029D21C * MTRandomFloat());
        SinCosPoly(&elevationSin, &elevationCos, lbl_8029D21C * MTRandomFloat());
        SinCosPoly(&azimuthSin, &azimuthCos, azimuth);
        p->velocity.x = elevationSin * azimuthSin;
        p->velocity.y = elevationCos;
        p->velocity.z = lbl_8029D210;
        p->origin = pool->pos;
        p->t = IntegrateClampedValue(pool->t, pool->tSpread, lbl_8029D210, lbl_8029D250);
        spawn--;
        pool->liveCount++;
    }
    return 0;
}
