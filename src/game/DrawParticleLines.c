#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/RenderPipeline.h"
#include "game/ParticleEmitter.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/Mtx44.h"
#include "game/DrawParticleLines.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"


/**
 * @note Address: 0x80037D54
 * @note Size: 0x2F0
 * @note Match: 100%
 *
 * Draw callback of a particle task (ParticleEmitter, 0x70-byte particles) that
 * shows each live particle as a vertical line: from its position down by its
 * size, in its colour. Fog and lighting are switched off and additive-style
 * blending on while it draws.
 */
void DrawParticleLines(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 channelMtx;
    AlignedMtx44 worldMtx;
    s32 fogOn;
    u8 color[4];
    u8 packed[4];
    s32 i;
    TaskParticle *p;

    if (((ParticleEmitter *) item)->liveCount > 0) {
        Mtx44Identity(channelMtx.m);
        SetChannelMtx(RS_MTX_MODEL, channelMtx.m);
        GetChannelMtx(1, channelMtx.m);
        TransposeMtx44InPlace(channelMtx.m);
        if (((ParticleEmitter *) item)->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogOn);
        if (fogOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
        BindTexture(NO_TEXTURE);
        SetTexObjByIndex(0, -1);
        SetChannelParams(0, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
        SetChannelParams(2, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 0);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
        SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        p = ((ParticleEmitter *) item)->particles;
        for (i = 0; i < ((ParticleEmitter *) item)->header.count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(packed, p->color);
                *(u32 *) color = *(u32 *) packed;
                GXBegin(GX_LINES, GX_VTXFMT0, 2);
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXPosition3f32(p->pos.x, p->pos.y - p->size, p->pos.z);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXEnd();
            }
        }
        if (fogOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}
