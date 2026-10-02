#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/Mtx44Identity.h"
#include "game/ParticleTexCoords.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/SetChannelMtx.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleChannelQuads.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ParticleTask.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"

/**
 * @note Address: 0x800AB738
 * @note Size: 0x4D8
 * @note Match: 99.60% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position,
 * turned by its `spare` angle when that is not 0. The quads are laid out by
 * the camera's own orientation (the channel 1 matrix with its translation
 * cleared), in the node's space when `flags` has bit 0x20; the task's texture
 * is found first if it has not been. Fog and lighting are off while it draws,
 * the blend adds to what is there, Z is written when the task's flag 0x2000 is
 * set and the alpha test keeps what is not fully clear.
 *
 * NonMatching: retail keeps the fog flag in r31 and the camera matrix pointer in
 * r30 (this swaps them), and reads the four color bytes into registers in the
 * opposite order.
 */
void DrawParticleChannelQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    f32 sinA;
    f32 cosA;
    s32 fogWasOn;
    u8 color[4];
    u8 *c;
    s32 fogRestore;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(0, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = kChannelMtxFieldZero;
        cameraMtx.m[3][1] = kChannelMtxFieldZero;
        cameraMtx.m[3][2] = kChannelMtxFieldZero;
        TransposeMtx44InPlace(cameraMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        if (((ParticleTask *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((ParticleTask *) item)->textureName);
        }
        BindTextTexture(-1);
        SetTexObjByIndex(0, ((ParticleTask *) item)->texture);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetSlotOption(0, 4, 5);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        fogRestore = fogWasOn;
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((ParticleTask *) item)->vertexArray * 8, 4);
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= kChannelMtxFieldZero) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                if (p->spare != kChannelMtxFieldZero) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = kChannelMtxFieldZero;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = kChannelMtxFieldZero;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = kChannelMtxFieldZero;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = kChannelMtxFieldZero;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = kChannelMtxFieldZero;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = kChannelMtxFieldZero;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = kChannelMtxFieldZero;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = kChannelMtxFieldZero;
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
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 0;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 2;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 3;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 1;
            }
        }
        if (fogRestore != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
