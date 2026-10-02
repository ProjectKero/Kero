#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleGlintQuads.h"
#include "game/GlintTask.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/Mtx44Identity.h"
#include "game/ParticleTexCoords.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TevStageSetters.h"

/**
 * @note Address: 0x8004FEB8
 * @note Size: 0x5B8
 * @note Match: 99.73% (fuzzy)
 *
 * Draw callback of a GlintTask: each live particle is a quad in its own color,
 * `size` either side of its position, lying flat in the world (turned by
 * `angle` about the vertical), drawn with two textures at once (rows `rowA` and
 * `rowB` of the texture-coordinate table) and the task's texture, found first
 * if it has not been. Fog and lighting are off, Z is not written and the blend
 * adds to what is there while it draws. The four color bytes are read into
 * registers in the opposite order to retail.
 */
void DrawParticleGlintQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 channelMtx;
    s32 fogWasOn;
    u32 packed;
    f32 sinA;
    f32 cosA;
    u8 color[4];
    u8 *c;
    s32 i;
    GlintParticle *p;

    if (((GlintTask *) item)->liveCount > 0) {
        Mtx44Identity(channelMtx.m);
        SetChannelMtx(0, channelMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(-1);
        if (((GlintTask *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((GlintTask *) item)->textureName);
        }
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 2);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 2);
        SetSlotOption(1, 1, 4);
        SetSlotOption(1, 2, 2);
        SetSlotOption(1, 3, 1);
        SetSlotOption(1, 4, 4);
        SetSlotOption(1, 5, 2);
        SetSlotOption(1, 6, 1);
        SetSlotOption(2, 1, 4);
        SetSlotOption(2, 2, 1);
        SetSlotOption(2, 3, 0);
        SetSlotOption(2, 4, 4);
        SetSlotOption(2, 5, 1);
        SetSlotOption(2, 6, 0);
        SetSlotOption(3, 1, 1);
        SetSlotOption(3, 4, 1);
        SetTexObjByIndex(0, ((GlintTask *) item)->texture);
        SetTexObjByIndex(1, ((GlintTask *) item)->texture);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        DisableTexCoordGen(1, 0, 5, 0x3C);
        SetTevOrder(0, 0, 0, 0xFF);
        SetTevOrder(1, 1, 1, 0xFF);
        SetTevOrder(2, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(2);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX1, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        p = ((GlintTask *) item)->particles;
        for (i = 0; i < ((GlintTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029D858) {
                f32 b;
                f32 a;

                SinCosPoly(&sinA, &cosA, p->angle);
                b = p->size * (sinA - cosA);
                a = p->size * (sinA + cosA);
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + p->rowA * 8, 4);
                GXSetArray(GX_VA_TEX1, lbl_8024FAA0 + p->rowB * 8, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(p->pos.x + b, p->pos.y, p->pos.z + a);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 0;
                GXWGFifo.u8 = 0;
                GXPosition3f32(p->pos.x + a, p->pos.y, p->pos.z - b);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 2;
                GXWGFifo.u8 = 2;
                GXPosition3f32(p->pos.x - b, p->pos.y, p->pos.z - a);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 3;
                GXWGFifo.u8 = 3;
                GXPosition3f32(p->pos.x - a, p->pos.y, p->pos.z + b);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 1;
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
