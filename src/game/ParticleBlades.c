#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BladeTask.h"
#include "game/CameraMatrices.h"
#include "game/RenderPipeline.h"
#include "game/ParticleBlades.h"
#include "game/Message.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/ParticleTexCoords.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/ParticleTasks.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/TevSlotOption.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/TransformPoints.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/ParticleTask.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/game.h"
#include "game/main.h"
#include "game/ActorCode09.h"
#include "game/BillboardNumberActor.h"
#include "game/DepthSortedDrawList.h"
#include "game/DirtClod.h"
#include "game/DrawAltShapePrimitive.h"
#include "game/DrawEmptyParticleItem.h"
#include "game/DrawParticleLines.h"
#include "game/DrawQuadBatchNode.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawShapePrimitiveFlagged.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/DrawShapePrimitiveListedFlagged.h"
#include "game/DrawShapePrimitiveWithVertices.h"
#include "game/DrawShapePrimitiveWithVerticesBlended.h"
#include "game/DrawWeightBlendedActor.h"
#include "game/ElectricBall.h"
#include "game/Fly.h"
#include "game/FrogTeleporter.h"
#include "game/GlowRings.h"
#include "game/MeteorCrater.h"
#include "game/MysterySpace.h"
#include "game/ParticlePools.h"
#include "game/ParticleQuads.h"
#include "game/QuadParticleEmitters.h"
#include "game/Slimy.h"
#include "game/SparkParticles.h"
#include "game/Ufo.h"












/**
 * @note Address: 0x800ABD74
 * @note Size: 0x60
 * @note Match: 97.05% (fuzzy)
 *
 * Resets a channel matrix (arg2) to identity, clears channel slot 0 via
 * SetChannelMtx, calls GetChannelMtx(1, arg2), then sets 3 consecutive f32
 * fields (+0x30/+0x34/+0x38) to the same constant (0.0f, real
 * value 0.0f) before calling TransposeMtx44InPlace(arg2). A single local `val`,
 * assigned once right after the 3 calls and reused for all 3 stores, matches
 * retail's real codegen - 3 separate per-field reloads would not. Real
 * struct/field names and arg0/arg1 (both unused - only arg2 is ever
 * physically read, in r5) unconfirmed.
 */









u8 g_ringUvRows[304] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x08, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x18, 0x00, 0x10, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x20, 0x00, 0x10, 0x00,
    0x28, 0x00, 0x00, 0x00, 0x28, 0x00, 0x10, 0x00,
    0x30, 0x00, 0x00, 0x00, 0x30, 0x00, 0x10, 0x00,
    0x38, 0x00, 0x00, 0x00, 0x38, 0x00, 0x10, 0x00,
    0x3A, 0x00, 0x00, 0x00, 0x3A, 0x00, 0x10, 0x00,
    0x3C, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x10, 0x00,
    0x3E, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x10, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x10, 0x00,
    0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00,
    0x08, 0x00, 0x10, 0x00, 0x08, 0x00, 0x20, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x20, 0x00,
    0x18, 0x00, 0x10, 0x00, 0x18, 0x00, 0x20, 0x00,
    0x1C, 0x00, 0x10, 0x00, 0x1C, 0x00, 0x20, 0x00,
    0x1E, 0x00, 0x10, 0x00, 0x1E, 0x00, 0x20, 0x00,
    0x20, 0x00, 0x10, 0x00, 0x20, 0x00, 0x20, 0x00,
    0x28, 0x00, 0x10, 0x00, 0x28, 0x00, 0x20, 0x00,
    0x18, 0x00, 0x10, 0x00, 0x18, 0x00, 0x20, 0x00,
    0x1A, 0x00, 0x10, 0x00, 0x1A, 0x00, 0x20, 0x00,
    0x28, 0x00, 0x10, 0x00, 0x28, 0x00, 0x20, 0x00,
    0x30, 0x00, 0x10, 0x00, 0x30, 0x00, 0x20, 0x00,
    0x38, 0x00, 0x10, 0x00, 0x38, 0x00, 0x20, 0x00,
    0x40, 0x00, 0x10, 0x00, 0x40, 0x00, 0x20, 0x00,
    0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x30, 0x00,
    0x02, 0x00, 0x20, 0x00, 0x02, 0x00, 0x30, 0x00,
    0x04, 0x00, 0x20, 0x00, 0x04, 0x00, 0x30, 0x00,
    0x06, 0x00, 0x20, 0x00, 0x06, 0x00, 0x30, 0x00,
    0x08, 0x00, 0x20, 0x00, 0x08, 0x00, 0x30, 0x00,
    0x10, 0x00, 0x20, 0x00, 0x10, 0x00, 0x30, 0x00,
    0x18, 0x00, 0x20, 0x00, 0x18, 0x00, 0x30, 0x00,
    0x28, 0x00, 0x20, 0x00, 0x28, 0x00, 0x30, 0x00,
    0x38, 0x00, 0x20, 0x00, 0x38, 0x00, 0x30, 0x00,
    0x40, 0x00, 0x20, 0x00, 0x40, 0x00, 0x30, 0x00,
    0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x40, 0x00,
    0x08, 0x00, 0x30, 0x00, 0x08, 0x00, 0x40, 0x00,
};

NodeItemDrawFn g_nodeItemDrawFns[32] = {
    DrawShapePrimitive, DrawShapePrimitiveFlagged,
    DrawPulledShapePrimitive, (NodeItemDrawFn) DrawPulledShapePrimitiveFlagged,
    DrawDentedShapePrimitive, (NodeItemDrawFn) DrawDentedShapePrimitiveFlagged,
    DrawFlySprite, NULL,
    DrawWeightBlendedActor, NULL,
    DrawJitteredShapePrimitive, NULL,
    DrawShimmerShapePrimitive, NULL,
    DrawShapePrimitiveListed, DrawShapePrimitiveListedFlagged,
    DrawActorCode0FCurveStrip, DrawActorCode0FCurveStrip,
    DrawBonusBubble, NULL,
    DrawBillboardNodePrimitive, NULL,
    NULL, NULL,
    DrawQuadBatchNode, NULL,
    DrawBalloonString, NULL,
    DrawDoubleSpinShape, NULL,
    DrawExplosion, NULL,
};

ParticleItemDrawFn g_particleItemDrawFns[20] = {
    DrawParticleChannelQuads,
    DrawParticleLines,
    DrawParticleBlades,
    NULL,
    DrawNoisePool,
    DrawRibbonPool,
    DrawTrailPool,
    DrawParticleGlintQuads,
    DrawEmptyParticleItem,
    DrawParticleFlipbookQuads,
    DrawParticleFacingQuads,
    DrawGlowRings,
    DrawFadingParticleItem,
    DrawParticleColorQuads,
    DrawParticleTexturedQuads,
    DrawParticleTaskQuads,
    DrawParticleQuads,
    DrawParticleBillboards,
    DrawWavePool,
    DrawParticleSpinQuads
};

NodeHandleDrawFn g_nodeHandleDrawFns[6] = {
    DrawShapePrimitiveWithVertices, DrawAltShapePrimitive,
    DrawShapeAfterLinkedBillboard, NULL,
    DrawShapePrimitiveWithVerticesBlended, NULL,
};

void GetInverseViewRotation(void *arg0, void *arg1, Mtx44 mtx) {
    f32 val;

    Mtx44Identity(mtx);
    SetChannelMtx(0, mtx);
    GetChannelMtx(1, mtx);
    val = 0.0f;
    mtx[3][0] = val;
    mtx[3][1] = val;
    mtx[3][2] = val;
    TransposeMtx44InPlace(mtx);
}

/**
 * @note Address: 0x800ABC10
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * A per-object "set up textured/blended drawing" helper, called from 7
 * real, still-unclaimed sites project-wide - the object-rendering sibling
 * of game/SetTexturedBlendState.c's own shared UI-drawing helper (same
 * render-option/TEV-preset shape, different call sites and an extra
 * per-object texture-id fixup this one doesn't have). `ctx+4` is a
 * texture-id-like field: if it's exactly -1 (unbound), calls
 * ResolveTaskManagerTexture(ctx, ctx's own +8 field) first, presumably to resolve/assign
 * a real texture ID before binding. Always then calls BindTextTexture(-1)
 * (unbinds any previously-bound message texture), SetTexObjByIndex(0, ctx+4)
 * (purpose not confirmed - takes the same texture-id field), 2
 * channel-param calls, a TEV/texcoordgen setup identical in shape to
 * SetTexturedBlendState's own tail, then 3 SetRenderOption/
 * SetSlotOption preset installs and a run of further SetRenderOption
 * calls (codes 0x1B/0x13/0x14/0xE/0xF/0x19/0x18 - the 0xE case reads a bit
 * out of ctx's own +0x18 field). `GetRenderOption(0x1C, &tmp)` at the top
 * looks like a "read the current value of RenderOptionCode 0x1C" query
 * (conditionally resets it to 0 if nonzero) - not independently confirmed.
 */
s32 SetActorTexturedBlendState(void *ctx) {
    s32 tmp;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &tmp);
    if (tmp != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);

    if ((u32) (((ParticleTask *) ctx)->texture + 0x10000) == 0xFFFF) {
        ResolveTaskManagerTexture(ctx, ((ParticleTask *) ctx)->textureName);
    }

    BindTextTexture(-1);
    SetTexObjByIndex(0, ((ParticleTask *) ctx)->texture);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 5);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) ctx)->flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return tmp;
}

/**
 * @note Address: 0x800AB738
 * @note Size: 0x4D8
 * @note Match: 99.56% (fuzzy)
 *
 * Draw callback of a ParticleTask whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position,
 * turned by its `roll` angle when that is not 0. The quads are laid out by
 * the camera's own orientation (the channel 1 matrix with its translation
 * cleared), in the node's space when `flags` has bit 0x20; the task's texture
 * is found first if it has not been. Fog and lighting are off while it draws,
 * the blend adds to what is there, Z is written when the task is
 * PARTICLE_TASK_Z_WRITE and the alpha test keeps what is not fully clear.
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
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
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
        if (((ParticleTask *) item)->flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows + ((ParticleTask *) item)->vertexArray * 8, 4);
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                if (p->roll != 0.0f) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->roll);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = 0.0f;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = 0.0f;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = 0.0f;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = 0.0f;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = 0.0f;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = 0.0f;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = 0.0f;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = 0.0f;
                }
                if (((ParticleTask *) item)->flags & PARTICLE_TASK_LOCAL_SPACE) {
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

/**
 * @note Address: 0x800AB21C
 * @note Size: 0x51C
 * @note Match: 97.05% (fuzzy)
 *
 * Draw callback of a BladeTask: each live particle is a flat blade (a quad
 * `width` wide and `length` long) standing `radius` from the emitter on a ring
 * and turned by `roll` about its own axis; particle i is turned about the
 * vertical by i/count of a full turn, so the particles fan out round the
 * emitter. The blade is colored `colorA` at the ring end and `colorB` at the
 * far end, textured from the task's texture (found first if it has not been)
 * and the `vertexArray` row. Culling is off while it draws, fog and lighting
 * are off, the blend adds to what is there and Z is written when the task is
 * PARTICLE_TASK_Z_WRITE.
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
    BladeParticle *p;
    s32 i;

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
        GXSetArray(GX_VA_TEX0, g_ringUvRows + ((BladeTask *) item)->vertexArray * 8, 4);
        p = ((BladeTask *) item)->particles;
        for (i = 0; i < ((BladeTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                f32 half;

                QuantizeColor4f(colorA, p->colorA);
                packedA = *(u32 *) colorA;
                QuantizeColor4f(colorB, p->colorB);
                packedB = *(u32 *) colorB;
                half = 0.5f * p->width;
                in[0][0] = 0.0f;
                in[0][1] = 0.0f;
                in[0][2] = half;
                in[1][0] = p->length;
                in[1][1] = 0.0f;
                in[1][2] = half;
                in[2][0] = p->length;
                in[2][1] = 0.0f;
                in[2][2] = -half;
                in[3][0] = 0.0f;
                in[3][1] = 0.0f;
                in[3][2] = -half;
                RotZToMtx44(rollMtx.m, p->roll);
                RotYToMtx44(cameraMtx.m, 3.1415927f * (360.0f / (f32) ((BladeTask *) item)->count) / 180.0f * (f32) i);
                offset.x = p->radius;
                offset.y = 0.0f;
                offset.z = 0.0f;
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
