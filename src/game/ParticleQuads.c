#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/Vec3Math.h"
#include "game/RenderPipeline.h"
#include "game/ParticleQuads.h"
#include "game/Mtx44.h"
#include "game/ParticleEmitter.h"
#include "game/ParticleTasks.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/ParticleBlades.h"
#include "game/PsVec.h"
#include "game/TrigPoly.h"
#include "game/BurstPool.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ShapeRecord.h"
#include "game/CameraMatrices.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/ActorShape.h"

/* The texture cell of each flipbook frame. */
u8 g_flipbookTexCoordIndex[8] = {12, 22, 23, 23};

/* Sends corner `corner` of the quad in the particle's colour, with texture
 * corner index `uv`. */
static inline void SendParticleCorner(f32 (*quad)[3], s32 corner, u8 *color, s32 uv) {
    GXPosition3f32(quad[corner][0], quad[corner][1], quad[corner][2]);
    GXColor4u8(color[0], color[1], color[2], color[3]);
    GXTexCoord1x8(uv);
}

/* Draws the quad in the particle's colour, its texture corners turned to
 * the 0, 2, 3, 1 order the corners are listed in. */
static inline void DrawParticleQuad(f32 (*quad)[3], u8 *color) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    SendParticleCorner(quad, 0, color, 0);
    SendParticleCorner(quad, 1, color, 2);
    SendParticleCorner(quad, 2, color, 3);
    SendParticleCorner(quad, 3, color, 1);
    GXEnd();
}

/**
 * @note Address: 0x80055D38
 * @note Size: 0x478
 * @note Match: 100%
 *
 * Draw callback of a ParticleEmitter whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * turned by two times pi times (`roll` + facing). `facing` is the dot product
 * of the direction from the node's origin to the particle with the direction
 * from the particle to the camera, the camera first turned 20 degrees about the
 * vertical (both in the node's space). Color and size are scaled by facing to
 * the fourth power. A particle with no facing (0 or less) is not drawn, and
 * each one skipped moves the task's `flipbookFrame` on by one (of four), the
 * frame that picks the texture-coordinate row the next quad is drawn from. The
 * quads are laid out by the camera's own orientation (the channel 1 matrix with
 * its translation cleared), in the node's space when `flags` has bit 0x20.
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
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleEmitter *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        RotYToMtx44(worldMtx.m, 0.34906587f);
        RotatePoint(&eyeLocal, &eyeLocal, worldMtx.m);
        if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = BeginAdditiveParticleDraw(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        p = ((ParticleEmitter *) item)->particles;
        for (i = 0; i < ((ParticleEmitter *) item)->liveCount; i++, p++) {
            f32 facing;
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedDelta(&eyeDelta, &p->pos, &eyeLocal);
            NormalizeVec3Into(&toEmitter, &p->pos);
            facing = DotVec(&toEmitter, &eyeDelta);
            if (facing <= 0.0f) {
                ((ParticleEmitter *) item)->flipbookFrame = (((ParticleEmitter *) item)->flipbookFrame + 1) & 3;
                continue;
            }
            fade = facing * facing;
            fade *= fade;
            *(u32 *) color = (((u32) (255.0f * (p->color[0] * fade))) << 24) | (((u8) (u32) (255.0f * (p->color[1] * fade))) << 16)
                | (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | ((u8) (u32) (255.0f * (p->color[3] * fade)));
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->roll + facing)));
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
            if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            GXSetArray(GX_VA_TEX0, g_ringUvRows[g_flipbookTexCoordIndex[((ParticleEmitter *) item)->flipbookFrame]], 4);
            DrawParticleQuad(quad, color);
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/**
 * @note Address: 0x80055CF8
 * @note Size: 0x40
 * @note Match: 100%
 *
 * The pool's callback (FillBurstPoolFromShape installs it): gives the pool's owner
 * the bounds of the shape the pool was filled from. Always returns 0.
 */
s32 SetBurstPoolOwnerExtents(BurstPool *pool) {
    pool->owner->extentMin = pool->boundsMin;
    pool->owner->extentMax = pool->boundsMax;
    return 0;
}

/**
 * @note Address: 0x80055B60
 * @note Size: 0x198
 * @note Match: 100%
 *
 * Fills the pool `table[index]` (a BurstPool) from the shape of `actor` (its
 * shape table entry), when that shape has bit 0 of its flags set: one
 * particle per point of the shape's point list (at most the pool's slots),
 * each at its point, with a random value and four values integrated from
 * the pool's ranges. Then points the pool's callback at SetBurstPoolOwnerExtents, gives it
 * the shape's bounding box, and marks it filled (state 9, flag 0x20). The
 * points are the shape's ShapeFaceMesh vertices.
 */
void FillBurstPoolFromShape(void *table, s32 index, Actor *actor) {
    BurstPool *pool = ((BurstPool **) ((Actor *) table)->particleTasks)[index];
    ShapeRecord *shape = GetActorShape(actor);
    Vec *point;
    BurstParticle *p;
    s32 i;
    int count;
    f32 zero;

    if (pool != NULL && (shape->flags & 1)) {
        count = shape->faceMesh.vertexCount;
        point = shape->faceMesh.vertices;
        p = pool->particles;
        if (count > pool->count) {
            count = pool->count;
        }
        zero = 0.0f;
        for (i = 0; i < count; i++) {
            p->age = zero;
            p->pos = *point++;
            p->random = MTRandomFloat();
            p->size = pool->size;
            p->values[0] = RandomSpreadClamped(pool->rangeStart[0], pool->rangeEnd[0], 0.0f, 1.0f);
            p->values[1] = RandomSpreadClamped(pool->rangeStart[1], pool->rangeEnd[1], 0.0f, 1.0f);
            p->values[2] = RandomSpreadClamped(pool->rangeStart[2], pool->rangeEnd[2], 0.0f, 1.0f);
            p->values[3] = RandomSpreadClamped(pool->rangeStart[3], pool->rangeEnd[3], 0.0f, 1.0f);
            p->rollRateHi = 0;
            p++;
        }
        pool->emitRate = 0;
        pool->filled = count;
        pool->callback = SetBurstPoolOwnerExtents;
        pool->boundsMin.x = shape->min.x;
        pool->boundsMin.y = shape->min.y;
        pool->boundsMin.z = shape->min.z;
        pool->boundsMax.x = shape->max.x;
        pool->boundsMax.y = shape->max.y;
        pool->boundsMax.z = shape->max.z;
        pool->flags |= BURST_POOL_FLAG_FILLED;
        pool->state = 9;
    }
}

/**
 * @note Address: 0x800556EC
 * @note Size: 0x474
 * @note Match: 100%
 *
 * Draw callback of a ParticleEmitter whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * turned by two times pi times (`roll` + facing), where `facing` is the dot
 * product of the direction from the emitter to the particle with the direction
 * from the particle to the camera (both flattened onto the ground plane when
 * the eye offset is taken). Color and size are both scaled by facing to the
 * fourth power, so a particle fades as it leaves the line between the emitter
 * and the camera. Texture coordinates come from the table row the task's
 * `vertexArray` picks. The quads are laid out by the camera's own orientation
 * (the channel 1 matrix with its translation cleared), in the node's space
 * when `flags` has bit 0x20.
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
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleEmitter *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = BeginAdditiveParticleDraw(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[((ParticleEmitter *) item)->header.vertexArray], 4);
        p = ((ParticleEmitter *) item)->particles;
        for (i = 0; i < ((ParticleEmitter *) item)->liveCount; i++, p++) {
            f32 facing;
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedXZDelta(&eyeDelta, &p->pos, &eyeLocal);
            SubVecXZ(&toEmitter, &p->pos, &((ParticleEmitter *) item)->pos);
            NormalizeVec3(&toEmitter);
            facing = DotVec(&toEmitter, &eyeDelta);
            fade = facing * facing;
            fade *= fade;
            *(u32 *) color = (((u32) (255.0f * (p->color[0] * fade))) << 24) | (((u8) (u32) (255.0f * (p->color[1] * fade))) << 16)
                | (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | ((u8) (u32) (255.0f * (p->color[3] * fade)));
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->roll + facing)));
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
            if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            DrawParticleQuad(quad, color);
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/**
 * @note Address: 0x80055290
 * @note Size: 0x45C
 * @note Match: 100%
 *
 * Draw callback of a ParticleEmitter whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position and
 * always turned, by two times pi times (`roll` + 1). Color and size are both
 * scaled by a fade (1 * 1, a leftover of a variant that faded them), and the
 * texture coordinates come from the table row the task's `vertexArray` picks.
 * The quads are laid out by the camera's own orientation (the channel 1 matrix
 * with its translation cleared) rather than by GetInverseViewRotation, in the node's
 * space when `flags` has bit 0x20. The offsets from each particle to the
 * camera and to the emitter are normalized but never read.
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
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleEmitter *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        fogWasOn = BeginAdditiveParticleDraw(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[((ParticleEmitter *) item)->header.vertexArray], 4);
        p = ((ParticleEmitter *) item)->particles;
        for (i = 0; i < ((ParticleEmitter *) item)->liveCount; i++, p++) {
            f32 facing;
            f32 fade;
            f32 size;
            f32 b;
            f32 a;

            ComputeNormalizedXZDelta(&eyeDelta, &p->pos, &eyeLocal);
            SubVecXZ(&toEmitter, &p->pos, &((ParticleEmitter *) item)->pos);
            NormalizeVec3(&toEmitter);
            facing = 1.0f;
            fade = facing * facing;
            fade *= fade;
            *(u32 *) color = (((u32) (255.0f * (p->color[0] * fade))) << 24) | (((u8) (u32) (255.0f * (p->color[1] * fade))) << 16)
                | (((u8) (u32) (255.0f * (p->color[2] * fade))) << 8) | ((u8) (u32) (255.0f * (p->color[3] * fade)));
            SinCosPoly(&sinA, &cosA, 2.0f * (3.1415927f * (p->roll + facing)));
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
            if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
            } else {
                cameraMtx.m[3][0] = p->pos.x;
                cameraMtx.m[3][1] = p->pos.y;
                cameraMtx.m[3][2] = p->pos.z;
            }
            TransformPoints(cameraMtx.m, quad, quad, 4);
            DrawParticleQuad(quad, color);
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}
