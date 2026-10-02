#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleFlipbookQuads.h"
#include "game/Message.h"
#include "game/BuildRotationMatrices.h"
#include "game/Mtx44Identity.h"
#include "game/ParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/NormalizeVec3Into.h"
#include "game/Vec3NormalizeH.h"
#include "game/ParticleTexCoords.h"


/**
 * @note Address: 0x80055D38
 * @note Size: 0x478
 * @note Match: 97.00% (fuzzy)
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
        cameraMtx.m[3][0] = lbl_8029DA20;
        cameraMtx.m[3][1] = lbl_8029DA20;
        cameraMtx.m[3][2] = lbl_8029DA20;
        TransposeMtx44InPlace(cameraMtx.m);
        BuildNodeWorldToLocalMtx(worldMtx.m, node);
        TransformPoint(&eyeLocal, &view->camera.eye, worldMtx.m);
        RotYToMtx44(worldMtx.m, lbl_8029DA34);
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
            if (facing <= lbl_8029DA20) {
                ((ParticleTask *) item)->flipbookFrame = (((ParticleTask *) item)->flipbookFrame + 1) & 3;
                continue;
            }
            fade = facing * facing;
            fade *= fade;
            packed = ((u8) (u32) (lbl_8029DA28 * (p->color[1] * fade))) << 16;
            packed = (((u8) (u32) (lbl_8029DA28 * (p->color[0] * fade))) << 24) | packed;
            packed = (((u8) (u32) (lbl_8029DA28 * (p->color[2] * fade))) << 8) | packed;
            *(u32 *) color = ((u8) (u32) (lbl_8029DA28 * (p->color[3] * fade))) | packed;
            SinCosPoly(&sinA, &cosA, lbl_8029DA2C * (lbl_8029DA30 * (p->spare + facing)));
            size = p->size * fade;
            a = size * (cosA + sinA);
            b = size * (cosA - sinA);
            quad[0][0] = -a;
            quad[0][1] = b;
            quad[0][2] = lbl_8029DA20;
            quad[1][0] = b;
            quad[1][1] = a;
            quad[1][2] = lbl_8029DA20;
            quad[2][0] = a;
            quad[2][1] = -b;
            quad[2][2] = lbl_8029DA20;
            quad[3][0] = -b;
            quad[3][1] = -a;
            quad[3][2] = lbl_8029DA20;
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
