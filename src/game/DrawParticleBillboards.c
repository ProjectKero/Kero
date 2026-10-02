#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleBillboards.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_800ABD74.h"

/**
 * @note Address: 0x8008F4C8
 * @note Size: 0x460
 *
 * Draw callback of a ParticleTask whose particles are drawn as plain white
 * quads that face the camera: `size` either side of the particle's position,
 * turned by its `spare` angle when that is not 0, with the whole texture on
 * each. The texture is the one in the extra data of the node's owner (two
 * pointers up). Fog and lighting are off and the blend is the usual source
 * alpha one while it draws; Z is written when the task's flag 0x2000 is set.
 *
 * NonMatching: retail reloads the texture coordinate constants at every vertex and saves five registers with stmw.
 */
void DrawParticleBillboards(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 cameraMtx;
    f32 in[4][3];
    f32 out[4][3];
    Actor *owner = **(Actor ***) node;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        RenderSlotExtraData *ownerExtra;

        fn_800ABD74(item, node, cameraMtx.m);
        ownerExtra = owner->extraData;
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(*(s16 *) ((u8 *) ownerExtra + 0x1C));
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029E878) {
                u32 packed = 0xFFFFFFFF;
                u8 *color = (u8 *) &packed;

                if (p->spare != lbl_8029E878) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = lbl_8029E878;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = lbl_8029E878;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = lbl_8029E878;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = lbl_8029E878;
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
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E878, lbl_8029E878);
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E87C, lbl_8029E878);
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E87C, lbl_8029E87C);
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E878, lbl_8029E87C);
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
