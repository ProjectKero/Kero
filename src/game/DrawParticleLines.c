#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/RenderPipeline.h"
#include "game/Message.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/Scene.h"
#include "game/TevSlotOption.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/Mtx44Identity.h"
#include "game/DrawParticleLines.h"


/**
 * @note Address: 0x80037D54
 * @note Size: 0x2F0
 *
 * Draw callback of a particle task (ParticleTask, 0x70-byte particles) that
 * shows each live particle as a vertical line: from its position down by its
 * size, in its colour. Fog and lighting are switched off and additive-style
 * blending on while it draws.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void DrawParticleLines(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 channelMtx;
    AlignedMtx44 worldMtx;
    s32 fogOn;
    u8 color[4];
    u8 packed[4];
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        Mtx44Identity(channelMtx.m);
        SetChannelMtx(0, channelMtx.m);
        GetChannelMtx(1, channelMtx.m);
        TransposeMtx44InPlace(channelMtx.m);
        if (((ParticleTask *) item)->flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogOn);
        if (fogOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(-1);
        SetTexObjByIndex(0, -1);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 0);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 0);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        SetTevOrder(0, 0xFF, 0xFF, 4);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(packed, p->color);
                *(u32 *) color = *(u32 *) packed;
                GXBegin(GX_LINES, GX_VTXFMT0, 2);
                GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXPosition3f32(p->pos.x, p->pos.y - p->size, p->pos.z);
                GXColor4u8(color[0], color[1], color[2], color[3]);
            }
        }
        if (fogOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
