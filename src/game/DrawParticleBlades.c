#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BladeTask.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleBlades.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/ParticleTexCoords.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoints.h"

extern const f32 lbl_8029ECC4;
extern const f32 lbl_8029ECC8;
extern const f32 lbl_8029ECCC;
extern const f32 lbl_8029ECD0;

/**
 * @note Address: 0x800AB21C
 * @note Size: 0x51C
 * @note Match: 96.69% (fuzzy)
 *
 * Draw callback of a BladeTask: each live particle is a flat blade (a quad
 * `width` wide and `length` long) standing `radius` from the emitter on a ring
 * and turned by `roll` about its own axis; particle i is turned about the
 * vertical by i/count of a full turn, so the particles fan out round the
 * emitter. The blade is colored `colorA` at the ring end and `colorB` at the
 * far end, textured from the task's texture (found first if it has not been)
 * and the `vertexArray` row. Culling is off while it draws, fog and lighting
 * are off, the blend adds to what is there and Z is written when the task's
 * flag 0x2000 is set.
 */
void DrawParticleBlades(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 cameraMtx;
    f32 in[4][3];
    f32 out[4][3];
    AlignedMtx44 rollMtx;
    AlignedMtx44 moveMtx;
    Vec offset;
    u32 packedA;
    u32 packedB;
    s32 fogWasOn;
    u8 colorA[4];
    u8 colorB[4];
    s32 i;
    BladeParticle *p;

    if (((BladeTask *) item)->liveCount > 0) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, 0);
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(0, cameraMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        if (((BladeTask *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((BladeTask *) item)->textureName);
        }
        BindTextTexture(-1);
        SetTexObjByIndex(0, ((BladeTask *) item)->texture);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetSlotOption(0, 4, 5);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((BladeTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + ((BladeTask *) item)->vertexArray * 8, 4);
        p = ((BladeTask *) item)->particles;
        for (i = 0; i < ((BladeTask *) item)->count; i++, p++) {
            if (p->age >= kChannelMtxFieldZero) {
                f32 half;

                QuantizeColor4f(colorA, p->colorA);
                packedA = *(u32 *) colorA;
                QuantizeColor4f(colorB, p->colorB);
                packedB = *(u32 *) colorB;
                half = lbl_8029ECC4 * p->width;
                in[0][0] = kChannelMtxFieldZero;
                in[0][1] = kChannelMtxFieldZero;
                in[0][2] = half;
                in[1][0] = p->length;
                in[1][1] = kChannelMtxFieldZero;
                in[1][2] = half;
                in[2][0] = p->length;
                in[2][1] = kChannelMtxFieldZero;
                in[2][2] = -half;
                in[3][0] = kChannelMtxFieldZero;
                in[3][1] = kChannelMtxFieldZero;
                in[3][2] = -half;
                RotZToMtx44(rollMtx.m, p->roll);
                RotYToMtx44(cameraMtx.m, lbl_8029ECC8 * (lbl_8029ECCC / (f32) ((BladeTask *) item)->count) / lbl_8029ECD0 * (f32) i);
                offset.x = p->radius;
                offset.y = kChannelMtxFieldZero;
                offset.z = kChannelMtxFieldZero;
                RotatePoint(&offset, &offset, cameraMtx.m);
                ConcatMtx44(cameraMtx.m, rollMtx.m, cameraMtx.m);
                Mtx44Identity(moveMtx.m);
                moveMtx.m[3][0] = node->pos.x + offset.x;
                moveMtx.m[3][1] = node->pos.y + offset.y;
                moveMtx.m[3][2] = node->pos.z + offset.z;
                ConcatMtx44(cameraMtx.m, cameraMtx.m, moveMtx.m);
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(((u8 *) &packedA)[0], ((u8 *) &packedA)[1], ((u8 *) &packedA)[2], ((u8 *) &packedA)[3]);
                GXWGFifo.u8 = 1;
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(((u8 *) &packedB)[0], ((u8 *) &packedB)[1], ((u8 *) &packedB)[2], ((u8 *) &packedB)[3]);
                GXWGFifo.u8 = 0;
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(((u8 *) &packedB)[0], ((u8 *) &packedB)[1], ((u8 *) &packedB)[2], ((u8 *) &packedB)[3]);
                GXWGFifo.u8 = 2;
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(((u8 *) &packedA)[0], ((u8 *) &packedA)[1], ((u8 *) &packedA)[2], ((u8 *) &packedA)[3]);
                GXWGFifo.u8 = 3;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
    SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
}
