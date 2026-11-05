#include <dolphin/types.h>
#include <stddef.h>

#include "game/AlignedMtx44.h"
#include "game/ClassifyAabbCorners.h"
#include "game/ModelNodeDraw.h"
#include "game/RenderPipeline.h"
#include "game/DrawTimedShapeNode.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "doom/z_zone.h"
#include "game/Mtx44.h"
#include "perlin/noise.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/DrawPrimitiveStreams.h"
#include "game/TrigPoly.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/mtx.h"
#include "dolphin/os/OSCache.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/VertexFormats.h"

/**
 * @note Address: 0x80063760
 * @note Size: 0x174
 * @note Match: 100%
 *
 * Draws the primitives of `node`'s shape through DrawTimedShapePrimitive, skipping
 * SHAPE_PRIMITIVE_HIDDEN ones. A node box wholly inside the view draws
 * every primitive; one straddling it culls each primitive by its own box
 * (unless it is the only one); one outside draws nothing. Returns the
 * number of primitives drawn.
 */
s32 DrawTimedShapeNode(SceneView *view, Actor *node, ShapeTable *table, f32 time) {
    Vec corners[8];
    ShapeRecord *shape = table->entries[node->shapeIndex].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    s32 i;
    s32 drawn = 0;

    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
    SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        for (i = 0; i < shape->primitiveCount; i++) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                DrawTimedShapePrimitive(node, prim, time);
                drawn++;
            }
            prim = NextShapePrimitive(prim);
        }
        break;
    case 0:
        for (i = 0; i < shape->primitiveCount; i++) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)
                && (shape->primitiveCount == 1
                    || (BuildAabbCorners(corners, &prim->min, &prim->max, view->modelMtx.m),
                        ClassifyAabbCorners(corners, 6, view->planes) != -1))) {
                DrawTimedShapePrimitive(node, prim, time);
                drawn++;
            }
            prim = NextShapePrimitive(prim);
        }
        break;
    }
    return drawn;
}

/* Sets the s16 quantization with 10 fraction bits for the texture coordinates and loads the noise
 * frequency. */
static inline void LoadNoiseFrequency(PsPair *freq, ShapeTexAnim *anim) {
    SetGQR6(PSVEC_GQR_S16(10));
    *freq = PsLoadPair(anim->noiseFreq);
}

/* The noise's frequency and amplitude pairs, with GQR6 set up for the s16 texture coordinates. */
static inline void LoadNoiseParams(PsPair *freq, PsPair *amp, ShapeTexAnim *anim) {
    LoadNoiseFrequency(freq, anim);
    *amp = PsLoadPair(anim->noiseAmp);
}

/* dst = uv + amp * {noise3(p, q), noise3(q, p)} for p = uv * freq and q = p swapped,
 * uv read from src; both pairs through GQR6. noise receives the two noise values. */
static inline void PerturbUV(register s16 *dst, register s16 *src, register PsPair freq, register PsPair amp,
                             register f32 *noise, f32 time) {
#ifdef __MWERKS__ // clang-format off
    register PsPair p;
    register PsPair q;
    register PsPair uv;

    asm {
        psq_l      uv, 0(src), 0, 6
        ps_mul     p, uv, freq
        ps_merge10 q, p, p
    }
    noise[0] = noise3(p, q, time);
    noise[1] = noise3(q, p, time);
    asm {
        psq_l      p, 0(noise), 0, 0
        ps_madd    p, p, amp, uv
        psq_st     p, 0(dst), 0, 6
    }
#else // clang-format on
    PsPair uv = PsLoadS16PairGQR6(src, 10);
    PsPair p = PsMul(uv, freq);
    PsPair q = PsSwap(p);

    noise[0] = noise3(PS_PAIR_FIRST(p), PS_PAIR_FIRST(q), time);
    noise[1] = noise3(PS_PAIR_FIRST(q), PS_PAIR_FIRST(p), time);
    PsStoreS16PairGQR6(dst, PsMadd(PsLoadPair(noise), amp, uv), 10);
#endif
}

/**
 * @note Address: 0x80063330
 * @note Size: 0x430
 * @note Match: 99.96% (fuzzy) 2 (objcmp) 2 (rawdiff) equivalent
 *
 * Draws `prim` with `node`'s texture animation at `time`: the texgens in
 * the animation's texGenMask get a texture matrix whose u and v scales
 * follow a sine wave and whose offsets scroll, and when the animation has
 * noise the primitive's texture coordinates are replaced by a copy jittered
 * by 2D noise of the coordinates over time. The primitive is then drawn
 * like one with separate texture coordinates.
 */
void DrawTimedShapePrimitive(Actor *node, ShapePrimitive *prim, f32 time) {
    s16 *uvs;
    s32 triangleCount;
    AlignedMtx44 texMtx;
    s32 i;
    s32 hasColor;
    u16 *stream;
    s32 uvSetCount;
    s32 uvCount;
    ShapeTexAnim *anim = node->extraData;
    u8 *vertices;
    u8 *uncoloredVertices;
    f32 value;
    f32 noise[2];
    s16 *dst;
    u16 *uvData;
    s32 set;
    s32 k;
    s32 quadCount;
    u32 size;

    BindTexture(prim->textureId);
    Mtx44Identity(texMtx.m);
    value = anim->waveAmp[0];
    if (value) {
        texMtx.m[0][0] = value * SinPoly(time * anim->waveFreq[0] + anim->wavePhase[0]) + (1.0f - value);
    }
    value = anim->scrollRate[0];
    if (value) {
        texMtx.m[2][0] = SplitFloatToInt(&i, time * value);
    }
    value = anim->waveAmp[1];
    if (value) {
        texMtx.m[1][1] = value * SinPoly(time * anim->waveFreq[1] + anim->wavePhase[1]) + (1.0f - value);
    }
    value = anim->scrollRate[1];
    if (value) {
        texMtx.m[2][1] = SplitFloatToInt(&i, time * value);
    }
    for (i = 0, k = anim->texGenMask; k != 0; k >>= 1, i++) {
        SetChannelMtx(i + RS_MTX_TEX_FIRST, texMtx.m);
        SetTexCoordGenMtx(i, i + 0x1E);
    }
    g_renderState.texMtxSlotMask |= anim->texGenMask;

    hasColor = (prim->flags >> 1) & 1;
    uvSetCount = prim->uvSetCount;
    SetIndexedPosNrmVtxFormat();
    if (hasColor) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX16, GX_CLR_RGBA, GX_RGBA8, 0);
        vertices = (u8 *) prim->vertices;
        uvData = (u16 *) (vertices + prim->vertexCount * 0x18);
        GXSetArray(GX_VA_POS, vertices, 0x18);
        GXSetArray(GX_VA_NRM, vertices + 0xC, 0x18);
        GXSetArray(GX_VA_CLR0, vertices + 0x14, 0x18);
    } else {
        uncoloredVertices = (u8 *) prim->vertices;
        uvData = (u16 *) (uncoloredVertices + prim->vertexCount * 0x14);
        GXSetArray(GX_VA_POS, uncoloredVertices, 0x14);
        GXSetArray(GX_VA_NRM, uncoloredVertices + 0xC, 0x14);
    }
    uvs = (s16 *) uvData;
    uvCount = prim->uvCount * uvSetCount;
    stream = uvData + uvCount * 2;
    if (anim->noiseAmp[0] || anim->noiseAmp[1]) {
        PsPair freq;
        PsPair amp;

        size = uvCount << 2;
        if (anim->noisyUVs == NULL) {
            anim->noisyUVs = Z_Malloc(size);
        }
        dst = anim->noisyUVs;
        if (dst == NULL) {
            return;
        }
        LoadNoiseParams(&freq, &amp, anim);
        for (k = 0; k < uvCount; uvs += 2, dst += 2, k++) {
            PerturbUV(dst, uvs, freq, amp, noise, time);
        }
        DCFlushRange(anim->noisyUVs, size);
        uvs = anim->noisyUVs;
    }
    for (set = 0; set < uvSetCount; set++) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + set, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(GX_VA_TEX0 + set, uvs, uvSetCount * 4);
        uvs += 2;
    }
    FlushChannelState();
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        stream = g_triangleDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_quadDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
    }
}
