#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleSpinQuads.h"
#include "game/Message.h"
#include "game/Mtx44Identity.h"
#include "game/ParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/Vec3NormalizeH.h"
#include "game/ParticleTexCoords.h"
#include "game/DrawParticleFacingQuads.h"
#include "game/BurstPool.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/ShapeRecord.h"
#include "game/fn_80055B60.h"
#include "game/fn_80055CF8.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawParticleFlipbookQuads.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/NormalizeVec3Into.h"






/**
 * @note Address: 0x80055290
 * @note Size: 0x45C
 * @note Match: 99.86% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * always turned, by two times pi times (`spare` + 1). Color and size are both
 * scaled by a fade (1 * 1, a leftover of a variant that faded them), and the
 * texture coordinates come from the table row the task's `vertexArray` picks.
 * The quads are laid out by the camera's own orientation (the channel 1 matrix
 * with its translation cleared) rather than by fn_800ABD74, in the node's
 * space when `flags` has bit 0x20. The offsets from each particle to the
 * camera and to the emitter are normalized but never read. Three `or`s that
 * pack the color have their operands the other way round than retail.
 */
void DrawParticleSpinQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 quad[4][3];
    Vec eyeLocal;
    Vec eyeDelta;
    Vec toEmitter;
    u8 color[4];
    f32 sinA;
    f32 cosA;
    u32 packed;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(0, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = SetActorTexturedBlendState(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((ParticleTask *) item)->vertexArray * 8, 4);
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->liveCount; i++, p++) {
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedXZDelta(&eyeDelta, &p->pos, &eyeLocal);
            SubVecXZ(&toEmitter, &p->pos, &((ParticleTask *) item)->pos);
            NormalizeVec3(&toEmitter);
            fade = 1.0f;
            fade *= fade;
            packed = ((u8) (u32) (255.0f * (p->color[1] * fade))) << 16;
            packed = (((u8) (u32) (255.0f * (p->color[0] * fade))) << 24) | packed;
            packed = (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | packed;
            *(u32 *) color = ((u8) (u32) (255.0f * (p->color[3] * fade))) | packed;
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->spare + 1.0f)));
            size = p->size * fade;
            a = size * (cosA + sinA);
            b = size * (cosA - sinA);
            quad[0][0] = -a;
            quad[0][1] = b;
            quad[0][2] = 0.0f;
            quad[1][0] = b;
            quad[1][1] = a;
            quad[1][2] = 0.0f;
            quad[2][0] = a;
            quad[2][1] = -b;
            quad[2][2] = 0.0f;
            quad[3][0] = -b;
            quad[3][1] = -a;
            quad[3][2] = 0.0f;
            if (((ParticleTask *) item)->flags & 0x20) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(quad[0][0], quad[0][1], quad[0][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 0;
            GXPosition3f32(quad[1][0], quad[1][1], quad[1][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 2;
            GXPosition3f32(quad[2][0], quad[2][1], quad[2][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 3;
            GXPosition3f32(quad[3][0], quad[3][1], quad[3][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 1;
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
 * @note Address: 0x800556EC
 * @note Size: 0x474
 * @note Match: 99.89% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * turned by two times pi times (`spare` + facing), where `facing` is the dot
 * product of the direction from the emitter to the particle with the direction
 * from the particle to the camera (both flattened onto the ground plane when
 * the eye offset is taken). Color and size are both scaled by facing to the
 * fourth power, so a particle fades as it leaves the line between the emitter
 * and the camera. Texture coordinates come from the table row the task's
 * `vertexArray` picks. The quads are laid out by the camera's own orientation
 * (the channel 1 matrix with its translation cleared), in the node's space
 * when `flags` has bit 0x20. Three `or`s that pack the color have their
 * operands the other way round than retail.
 */
void DrawParticleFacingQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 quad[4][3];
    Vec eyeLocal;
    Vec eyeDelta;
    Vec toEmitter;
    u8 color[4];
    f32 sinA;
    f32 cosA;
    u32 packed;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(0, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = SetActorTexturedBlendState(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((ParticleTask *) item)->vertexArray * 8, 4);
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->liveCount; i++, p++) {
            f32 facing;
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedXZDelta(&eyeDelta, &p->pos, &eyeLocal);
            SubVecXZ(&toEmitter, &p->pos, &((ParticleTask *) item)->pos);
            NormalizeVec3(&toEmitter);
            facing = DotVec(&toEmitter, &eyeDelta);
            fade = facing * facing;
            fade *= fade;
            packed = ((u8) (u32) (255.0f * (p->color[1] * fade))) << 16;
            packed = (((u8) (u32) (255.0f * (p->color[0] * fade))) << 24) | packed;
            packed = (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | packed;
            *(u32 *) color = ((u8) (u32) (255.0f * (p->color[3] * fade))) | packed;
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->spare + facing)));
            size = p->size * fade;
            a = size * (cosA + sinA);
            b = size * (cosA - sinA);
            quad[0][0] = -a;
            quad[0][1] = b;
            quad[0][2] = 0.0f;
            quad[1][0] = b;
            quad[1][1] = a;
            quad[1][2] = 0.0f;
            quad[2][0] = a;
            quad[2][1] = -b;
            quad[2][2] = 0.0f;
            quad[3][0] = -b;
            quad[3][1] = -a;
            quad[3][2] = 0.0f;
            if (((ParticleTask *) item)->flags & 0x20) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(quad[0][0], quad[0][1], quad[0][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 0;
            GXPosition3f32(quad[1][0], quad[1][1], quad[1][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 2;
            GXPosition3f32(quad[2][0], quad[2][1], quad[2][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 3;
            GXPosition3f32(quad[3][0], quad[3][1], quad[3][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 1;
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
 * @note Address: 0x80055B60
 * @note Size: 0x198
 * @note Match: 96.08% (fuzzy)
 *
 * Fills the pool `table[index]` (a BurstPool) from the shape of `actor` (its
 * shape table entry), when that shape has bit 0 of its flags set: one
 * particle per point of the shape's point list (at most the pool's slots),
 * each at its point, with a random value and four values integrated from
 * the pool's ranges. Then points the pool's callback at fn_80055CF8, gives it
 * the shape's bounding box, and marks it filled (state 9, flag 0x20). The
 * shape's point count (+0x20) and list (+0x30) are read as raw offsets: a
 * ShapeRecord's union has no such view.
 *
 * NonMatching: scheduling only - retail interleaves the setup of the point
 * and particle cursors with the count load.
 */
void fn_80055B60(void *table, s32 index, Actor *actor) {
    BurstPool *pool = ((BurstPool **) ((u8 *) table + 0x68))[index];
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;
    Vec *point;
    BurstParticle *p;
    s32 i;
    s32 count;
    f32 zero;

    if (pool != NULL && (shape->flags & 1)) {
        count = *(u16 *) ((u8 *) shape + 0x20);
        p = pool->particles;
        point = (Vec *) ((u8 *) shape + 0x30);
        if (count > pool->count) {
            count = pool->count;
        }
        zero = 0.0f;
        for (i = 0; i < count; i++) {
            p->age = zero;
            p->pos = *point++;
            p->random = MTRandomFloat();
            p->unk8 = pool->unk68;
            p->values[0] = IntegrateClampedValue(pool->rangeStart[0], pool->rangeEnd[0], 0.0f, 1.0f);
            p->values[1] = IntegrateClampedValue(pool->rangeStart[1], pool->rangeEnd[1], 0.0f, 1.0f);
            p->values[2] = IntegrateClampedValue(pool->rangeStart[2], pool->rangeEnd[2], 0.0f, 1.0f);
            p->values[3] = IntegrateClampedValue(pool->rangeStart[3], pool->rangeEnd[3], 0.0f, 1.0f);
            p->unk6C = 0;
            p++;
        }
        pool->unk34 = 0;
        pool->filled = count;
        pool->callback = (void (*)(void)) fn_80055CF8;
        pool->boundsMin.x = shape->min.x;
        pool->boundsMin.y = shape->min.y;
        pool->boundsMin.z = shape->min.z;
        pool->boundsMax.x = shape->max.x;
        pool->boundsMax.y = shape->max.y;
        pool->boundsMax.z = shape->max.z;
        pool->flags |= 0x20;
        pool->state = 9;
    }
}

/**
 * @note Address: 0x80055CF8
 * @note Size: 0x40
 * @note Match: 95.38% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail's own r4/r5
 * role assignment swapped vs this) after matching retail's exact
 * 2-ahead load/store scheduling shape (instruction COUNT now matches
 * exactly, 16/16) - accepted as an honest tiebreak.
 *
 * Copies `a`'s own +0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30 fields (6 words)
 * into `a`'s own +0 pointer's own +0x20/+0x24/+0x28/+0x2c/+0x30/+0x34
 * fields (a fixed +0x4 shift). Always returns 0. Was previously
 * unclaimed; no real caller (direct `bl` or function-pointer table)
 * found via static analysis - may be reached via a still-unidentified
 * indirect call. Real struct/field names unconfirmed - kept as raw
 * offsets.
 */
s32 fn_80055CF8(void *a) {
    u8 *aB = (u8 *) a;
    u8 *dest = *(void **) aB;
    s32 v1 = *(s32 *) (aB + 0x1c);
    s32 v2 = *(s32 *) (aB + 0x20);

    *(s32 *) (dest + 0x20) = v1;
    *(s32 *) (dest + 0x24) = v2;
    *(s32 *) (dest + 0x28) = *(s32 *) (aB + 0x24);

    dest = *(void **) aB;
    v1 = *(s32 *) (aB + 0x28);
    v2 = *(s32 *) (aB + 0x2c);

    *(s32 *) (dest + 0x2c) = v1;
    *(s32 *) (dest + 0x30) = v2;
    *(s32 *) (dest + 0x34) = *(s32 *) (aB + 0x30);

    return 0;
}

/**
 * @note Address: 0x80055D38
 * @note Size: 0x478
 * @note Match: 99.90% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * turned by two times pi times (`spare` + facing). `facing` is the dot product
 * of the direction from the node's origin to the particle with the direction
 * from the particle to the camera, the camera first turned 20 degrees about the
 * vertical (both in the node's space). Color and size are scaled by facing to
 * the fourth power. A particle with no facing (0 or less) is not drawn, and
 * each one skipped moves the task's `flipbookFrame` on by one (of four), the
 * frame that picks the texture-coordinate row the next quad is drawn from. The
 * quads are laid out by the camera's own orientation (the channel 1 matrix with
 * its translation cleared), in the node's space when `flags` has bit 0x20. The 255 of the color packing is held in a register
 * here where retail loads it at each use, which shifts the float registers.
 */
void DrawParticleFlipbookQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 quad[4][3];
    Vec eyeLocal;
    Vec eyeDelta;
    Vec toEmitter;
    u8 color[4];
    f32 sinA;
    f32 cosA;
    u32 packed;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(0, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        RotYToMtx44(worldMtx.m, 0.34906587f);
        RotatePoint(&eyeLocal, &eyeLocal, worldMtx.m);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = SetActorTexturedBlendState(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->liveCount; i++, p++) {
            f32 facing;
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedDelta(&eyeDelta, &p->pos, &eyeLocal);
            NormalizeVec3Into(&toEmitter, &p->pos);
            facing = DotVec(&toEmitter, &eyeDelta);
            if (facing <= 0.0f) {
                ((ParticleTask *) item)->flipbookFrame = (((ParticleTask *) item)->flipbookFrame + 1) & 3;
                continue;
            }
            fade = facing * facing;
            fade *= fade;
            packed = ((u8) (u32) (255.0f * (p->color[1] * fade))) << 16;
            packed = (((u8) (u32) (255.0f * (p->color[0] * fade))) << 24) | packed;
            packed = (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | packed;
            *(u32 *) color = ((u8) (u32) (255.0f * (p->color[3] * fade))) | packed;
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->spare + facing)));
            size = p->size * fade;
            a = size * (cosA + sinA);
            b = size * (cosA - sinA);
            quad[0][0] = -a;
            quad[0][1] = b;
            quad[0][2] = 0.0f;
            quad[1][0] = b;
            quad[1][1] = a;
            quad[1][2] = 0.0f;
            quad[2][0] = a;
            quad[2][1] = -b;
            quad[2][2] = 0.0f;
            quad[3][0] = -b;
            quad[3][1] = -a;
            quad[3][2] = 0.0f;
            if (((ParticleTask *) item)->flags & 0x20) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + lbl_8029BD10[((ParticleTask *) item)->flipbookFrame] * 8, 4);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(quad[0][0], quad[0][1], quad[0][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 0;
            GXPosition3f32(quad[1][0], quad[1][1], quad[1][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 2;
            GXPosition3f32(quad[2][0], quad[2][1], quad[2][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 3;
            GXPosition3f32(quad[3][0], quad[3][1], quad[3][2]);
            GXColor4u8(color[0], color[1], color[2], color[3]);
            GXWGFifo.u8 = 1;
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
