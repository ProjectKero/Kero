#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleColorQuads.h"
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
#include "game/fn_800ABD74.h"

/**
 * @note Address: 0x80050B00
 * @note Size: 0x45C
 * @note Match: 98.34% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are plain camera-facing quads
 * in their own color and no texture: `size` either side of the particle's
 * position, turned by its `spare` angle when that is not 0. Fog and lighting
 * are off and the blend is the usual source alpha one while it draws; Z is
 * written when the task's flag 0x2000 is set; the alpha test keeps what is not
 * fully clear. The camera matrix is moved to each particle, in the node's
 * space when `flags` has bit 0x20.
 */
void DrawParticleColorQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    u32 packed;
    f32 sinA;
    f32 cosA;
    u8 color[4];
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        fn_800ABD74(item, node, cameraMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(-1);
        SetTexObjByIndex(0, -1);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(0);
        SetSlotOption(0, 1, 3);
        SetSlotOption(0, 4, 3);
        SetSlotOption(1, 1, 1);
        SetSlotOption(1, 4, 1);
        SetSlotOption(0, 3, 0);
        SetSlotOption(0, 6, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029E878) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                if (p->spare != lbl_8029E878) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = kFadeZero;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = kFadeZero;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = kFadeZero;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = kFadeZero;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = lbl_8029E878;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = lbl_8029E878;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = lbl_8029E878;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = lbl_8029E878;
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
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXWGFifo.u32 = packed;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXWGFifo.u32 = packed;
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
