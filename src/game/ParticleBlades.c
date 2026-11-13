#include "game/ParticleBlades.h"
#include "game/Actor.h"
#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/RenderPipeline.h"
#include "game/Mtx44.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ParticleTasks.h"
#include "game/Scene.h"
#include "game/TevSlotOption.h"
#include "game/ModelNodeDraw.h"
#include "game/ParticleEmitter.h"
#include "game/TrigPoly.h"
#include "game/Cloud.h"
#include "game/BillboardNumberActor.h"
#include "game/DepthSortedDrawList.h"
#include "game/DirtClod.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawParticleLines.h"
#include "game/Snake.h"
#include "game/BubbleGhost.h"
#include "game/DrawShapePrimitiveListed.h"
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
#include "game/FrogEffects.h"
#include "game/Ufo.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>
#include "game/SpunQuadCorners.h"
#include "game/MathConstants.h"

/* One particle of a BladeTask (0x70 bytes): a flat blade standing on a ring
 * around the emitter. A negative age means the slot is free. */
typedef struct BladeParticle {
    f32 age;            /* 0x00 */
    u8 pad04[4];
    f32 width;          /* 0x08: the blade reaches half of this either side of its axis */
    u8 pad0C[4];
    f32 length;         /* 0x10: how far the blade reaches from the ring */
    u8 pad14[4];
    f32 radius;         /* 0x18: its distance from the emitter, along the ring's start direction */
    u8 pad1C[4];
    f32 roll;           /* 0x20: radians the blade is turned about its own axis */
    u8 pad24[0xC];
    f32 colorA[4];      /* 0x30: color at the ring end of the blade */
    u8 pad40[0x10];
    f32 colorB[4];      /* 0x50: color at the far end */
    u8 pad60[0x10];
} BladeParticle;

/* The task body of a particle kind drawn as blades: a 0x110-byte header,
 * then `count` particles of 0x70 bytes. Only the fields the draw reads are
 * modeled. */
typedef struct BladeTask {
    u8 pad00[4];
    u32 texture;        /* 0x04: -1 until ResolveParticleTaskManagerTexture finds it */
    u16 textureName;    /* 0x08 */
    u16 vertexArray;    /* 0x0A */
    u8 pad0C[2];
    s16 count;          /* 0x0E */
    u8 pad10[8];
    u16 flags;          /* 0x18 */
    u8 pad1A[0x38 - 0x1A];
    s32 liveCount;      /* 0x38 */
    u8 pad3C[0x110 - 0x3C];
    BladeParticle particles[1]; /* 0x110: really `count` */
} BladeTask;

s16 g_ringUvRows[38][4] = {
    {0x0000, 0x0000, 0x0000, 0x1000},
    {0x0800, 0x0000, 0x0800, 0x1000},
    {0x1000, 0x0000, 0x1000, 0x1000},
    {0x1800, 0x0000, 0x1800, 0x1000},
    {0x2000, 0x0000, 0x2000, 0x1000},
    {0x2800, 0x0000, 0x2800, 0x1000},
    {0x3000, 0x0000, 0x3000, 0x1000},
    {0x3800, 0x0000, 0x3800, 0x1000},
    {0x3A00, 0x0000, 0x3A00, 0x1000},
    {0x3C00, 0x0000, 0x3C00, 0x1000},
    {0x3E00, 0x0000, 0x3E00, 0x1000},
    {0x4000, 0x0000, 0x4000, 0x1000},
    {0x0000, 0x1000, 0x0000, 0x2000},
    {0x0800, 0x1000, 0x0800, 0x2000},
    {0x1000, 0x1000, 0x1000, 0x2000},
    {0x1800, 0x1000, 0x1800, 0x2000},
    {0x1C00, 0x1000, 0x1C00, 0x2000},
    {0x1E00, 0x1000, 0x1E00, 0x2000},
    {0x2000, 0x1000, 0x2000, 0x2000},
    {0x2800, 0x1000, 0x2800, 0x2000},
    {0x1800, 0x1000, 0x1800, 0x2000},
    {0x1A00, 0x1000, 0x1A00, 0x2000},
    {0x2800, 0x1000, 0x2800, 0x2000},
    {0x3000, 0x1000, 0x3000, 0x2000},
    {0x3800, 0x1000, 0x3800, 0x2000},
    {0x4000, 0x1000, 0x4000, 0x2000},
    {0x0000, 0x2000, 0x0000, 0x3000},
    {0x0200, 0x2000, 0x0200, 0x3000},
    {0x0400, 0x2000, 0x0400, 0x3000},
    {0x0600, 0x2000, 0x0600, 0x3000},
    {0x0800, 0x2000, 0x0800, 0x3000},
    {0x1000, 0x2000, 0x1000, 0x3000},
    {0x1800, 0x2000, 0x1800, 0x3000},
    {0x2800, 0x2000, 0x2800, 0x3000},
    {0x3800, 0x2000, 0x3800, 0x3000},
    {0x4000, 0x2000, 0x4000, 0x3000},
    {0x0000, 0x3000, 0x0000, 0x4000},
    {0x0800, 0x3000, 0x0800, 0x4000},
};

/* The Slimy pulled and dented draws return 0, unlike the void slot type,
 * hence their casts. A wasm indirect call must match the callee's type, so
 * the port reaches them through void wrappers instead. */
#ifdef KERO_PORT
#define VOID_NODE_ITEM_DRAW(Name)                                                                                     \
    static void Name##Slot(Actor *node, void *item) { Name(node, item); }
VOID_NODE_ITEM_DRAW(DrawPulledShapePrimitive)
VOID_NODE_ITEM_DRAW(DrawPulledShapePrimitiveFlagged)
VOID_NODE_ITEM_DRAW(DrawDentedShapePrimitive)
VOID_NODE_ITEM_DRAW(DrawDentedShapePrimitiveFlagged)
#define NODE_ITEM_DRAW_SLOT(Name) Name##Slot
#else
#define NODE_ITEM_DRAW_SLOT(Name) (NodeItemDrawFn) Name
#endif

NodeItemDrawFn g_nodeItemDrawFns[32] = {
    DrawShapePrimitive, DrawShapePrimitiveFlagged,
    NODE_ITEM_DRAW_SLOT(DrawPulledShapePrimitive), NODE_ITEM_DRAW_SLOT(DrawPulledShapePrimitiveFlagged),
    NODE_ITEM_DRAW_SLOT(DrawDentedShapePrimitive), NODE_ITEM_DRAW_SLOT(DrawDentedShapePrimitiveFlagged),
    DrawFlySprite, NULL,
    DrawWeightBlendedActor, NULL,
    DrawJitteredShapePrimitive, NULL,
    DrawShimmerShapePrimitive, NULL,
    DrawShapePrimitiveListed, DrawShapePrimitiveListedFlagged,
    DrawLightningBolt, DrawLightningBolt,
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
    DrawRippleQuads,
    DrawEmptyParticleItem,
    DrawParticleFlipbookQuads,
    DrawParticleFacingQuads,
    DrawGlowRings,
    DrawFadingParticleItem,
    DrawParticleColorQuads,
    DrawParticleTexturedQuads,
    DrawParticleTaskQuads,
    (ParticleItemDrawFn) DrawParticleQuads,
    DrawParticleBillboards,
    DrawWavePool,
    DrawParticleSpinQuads
};

NodeHandleDrawFn g_nodeHandleDrawFns[6] = {
    DrawShapePrimitiveWithVertices, SkipAltShapePrimitive,
    DrawBubbleGhost, NULL,
    DrawShapePrimitiveWithVerticesBlended, NULL,
};

/* The quad blend state: fog off, lighting off, the task's texture, additive
 * blending, alpha test and Z update from the task's flag 0x2000. Returns
 * whether fog was on. */
static inline s32 SetChannelQuadBlendState(ParticleEmitter *task) {
    s32 fogWasOn;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
    if (fogWasOn != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    if (task->header.texture == -1U) {
        ResolveParticleTaskManagerTexture(task, task->header.textureName);
    }
    BindTexture(NO_TEXTURE);
    SetTexObjByIndex(0, task->header.texture);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    SetSlotOption(0, 4, 5);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (task->header.flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    return fogWasOn;
}

/**
 * @note Address: 0x800ABD74
 * @note Size: 0x60
 *
 * Resets `mtx` to identity, clears channel slot 0 via SetChannelMtx, reads
 * channel 1 (the camera) into `mtx` with GetChannelMtx, clears its
 * translation (m[3][0..2]) and transposes it, leaving the inverse of the
 * view rotation. item/node are unused.
 */
void GetInverseViewRotation(void *item, void *node, Mtx44 mtx) {
    f32 val;

    Mtx44Identity(mtx);
    SetChannelMtx(RS_MTX_MODEL, mtx);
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
 *
 * A per-object "set up textured/blended drawing" helper, called from 7
 * sites - the object-rendering sibling of SetTexturedBlendState's shared
 * UI-drawing helper (same render-option/TEV-preset shape, plus a
 * per-object texture-id fixup). `ctx+4` is a texture-id-like field: if
 * it's exactly -1 (unbound), calls ResolveParticleTaskManagerTexture(ctx, ctx's
 * +8 field) first, presumably to assign a texture ID before binding.
 * Always then calls BindTexture(NO_TEXTURE) (unbinds any previously-bound
 * message texture), SetTexObjByIndex(0, ctx+4) (purpose unknown - takes
 * the same texture-id field), 2 channel-param calls, a TEV/texcoordgen
 * setup identical in shape to SetTexturedBlendState's tail, then 3
 * SetRenderOption/SetSlotOption preset installs and a run of further
 * SetRenderOption calls (codes 0x1B/0x13/0x14/0xE/0xF/0x19/0x18 - the 0xE
 * case reads a bit out of ctx's +0x18 field). `GetRenderOption(0x1C, &tmp)` at the top
 * looks like a "read the current value of RenderOptionCode 0x1C" query
 * (conditionally resets it to 0 if nonzero).
 */
s32 BeginAdditiveParticleDraw(void *ctx) {
    ParticleEmitter *emitter = ctx;
    s32 tmp;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &tmp);
    if (tmp != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);

    if ((emitter->header.texture + 0x10000) == 0xFFFF) {
        ResolveParticleTaskManagerTexture(ctx, emitter->header.textureName);
    }

    BindTexture(NO_TEXTURE);
    SetTexObjByIndex(0, emitter->header.texture);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 5);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (emitter->header.flags >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return tmp;
}

/**
 * @note Address: 0x800AB738
 * @note Size: 0x4D8
 *
 * Draw callback of a ParticleEmitter whose particles are textured camera-facing
 * quads in their own color, `size` either side of the particle's position,
 * turned by its `roll` angle when that is not 0. The quads are laid out by
 * the camera's own orientation (the channel 1 matrix with its translation
 * cleared), in the node's space when `flags` has bit 0x20; the task's texture
 * is found first if it has not been. Fog and lighting are off while it draws,
 * the blend adds to what is there, Z is written when the task is
 * PARTICLE_TASK_Z_WRITE and the alpha test keeps what is not fully clear.
 */
void DrawParticleChannelQuads(SceneView *view, Actor *node, void *item) {
    ParticleEmitter *emitter = item;
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldMtx;
    f32 in[4][3];
    f32 out[4][3];
    GXColor packed;
    f32 sinA;
    f32 cosA;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (emitter->liveCount > 0) {
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
        GetChannelMtx(1, cameraMtx.m);
        cameraMtx.m[3][0] = 0.0f;
        cameraMtx.m[3][1] = 0.0f;
        cameraMtx.m[3][2] = 0.0f;
        TransposeMtx44InPlace(cameraMtx.m);
        fogWasOn = SetChannelQuadBlendState(item);
        if (emitter->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[emitter->header.vertexArray], 4);
        p = emitter->particles;
        for (i = 0; i < emitter->header.count; i++, p++) {
            if (p->age >= 0.0f) {
                packed = QuantizedColor(p->color);
                if (p->roll) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->roll);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    SetSpunQuadCorners(in, a, b);
                } else {
                    f32 s = p->size;

                    SetSpunQuadCorners(in, s, s);
                }
                if (emitter->header.flags & PARTICLE_TASK_LOCAL_SPACE) {
                    TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(0);
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(2);
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(3);
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(packed.r, packed.g, packed.b, packed.a);
                GXTexCoord1x8(1);
                GXEnd();
            }
        }
        if (fogWasOn) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/**
 * @note Address: 0x800AB21C
 * @note Size: 0x51C
 *
 * Draw callback of a BladeTask: each live particle is a flat blade (a quad
 * `width` wide and `length` long) standing `radius` from the emitter on a ring
 * and turned by `roll` about its own axis; particle i is turned about the
 * vertical by i/count of a full turn, so the particles fan out round the
 * emitter. The blade is colored `colorA` at the ring end and `colorB` at the
 * far end, textured from the task's texture (found first if it has not been)
 * and the `vertexArray` row. Culling is off while it draws, fog and lighting
 * are off, the blend adds to what is there and Z is written when the task is
 * PARTICLE_TASK_Z_WRITE. The loop test's count is the one the next blade's
 * angle uses.
 */
void DrawParticleBlades(SceneView *view, Actor *node, void *item) {
    s32 fogWasOn;
    AlignedMtx44 cameraMtx;
    f32 in[4][3];
    f32 out[4][3];
    AlignedMtx44 rollMtx;
    AlignedMtx44 moveMtx;
    Vec offset;
    GXColor packedA;
    GXColor packedB;
    s32 i;
    s32 count;
    BladeParticle *p;

    if (((BladeTask *) item)->liveCount > 0) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_NONE);
        Mtx44Identity(cameraMtx.m);
        SetChannelMtx(RS_MTX_MODEL, cameraMtx.m);
        fogWasOn = SetChannelQuadBlendState(item);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 0xE);
        FlushChannelState();
        GXSetArray(GX_VA_TEX0, g_ringUvRows[((BladeTask *) item)->vertexArray], 4);
        p = ((BladeTask *) item)->particles;
        for (i = 0; i < (count = ((BladeTask *) item)->count); i++, p++) {
            if (p->age >= 0.0f) {
                f32 half;

                packedA = QuantizedColor(p->colorA);
                packedB = QuantizedColor(p->colorB);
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
                RotYToMtx44(cameraMtx.m, DEG_TO_RAD(360.0f / count) * i);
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
                GXColor4u8(packedA.r, packedA.g, packedA.b, packedA.a);
                GXTexCoord1x8(1);
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(packedB.r, packedB.g, packedB.b, packedB.a);
                GXTexCoord1x8(0);
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(packedB.r, packedB.g, packedB.b, packedB.a);
                GXTexCoord1x8(2);
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(packedA.r, packedA.g, packedA.b, packedA.a);
                GXTexCoord1x8(3);
                GXEnd();
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
    SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
}

/**
 * @note Address: 0x800AB218
 * @note Size: 0x4
 *
 * Draws nothing.
 */
void DrawEmptyParticleItem(struct SceneView *view, Actor *node, void *item) {
}
