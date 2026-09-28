#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawTimedShapeNode.h"
#include "game/FloatSplitUtil.h"
#include "game/GameHeap.h"
#include "game/Message.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/Noise2D.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/ShapeStreamFns.h"
#include "game/SinPoly.h"
#include "game/TevStageSetters.h"
#include "game/ClassifyAabbCorners.h"

extern const f32 lbl_8029DC90; /* 1.0f */
extern const f32 lbl_8029DC94; /* 0.0f */

/* Built without CSE, like DrawShapePrimitive: retail recomputes each
 * repeated subexpression. */
#pragma opt_common_subs off

/**
 * @note Address: 0x80063330
 * @note Size: 0x430
 * @note Match: 98.81% (fuzzy)
 *
 * Draws `prim` with `node`'s texture animation at `time`: the texgens in
 * the animation's texGenMask get a texture matrix whose u and v scales
 * follow a sine wave and whose offsets scroll, and when the animation has
 * noise the primitive's texture coordinates are replaced by a copy jittered
 * by 2D noise of the coordinates over time. The primitive is then drawn
 * like one with separate texture coordinates.
 *
 * NonMatching: register numbering only.
 */
void DrawTimedShapePrimitive(CollisionNode *node, ShapePrimitive *prim, f32 time) {
    s16 *uvs;
    s32 triangleCount;
    AlignedMtx44 texMtx;
    s32 i;
    s32 hasColor;
    u16 *stream;
    s32 quadCount;
    s32 texGenMask;
    s32 uvSetCount;
    s32 uvCount;
    s32 set;
    ShapeTexAnim *anim = node->extraData;
    f32 value;
    f32 noise[2];

    BindTextTexture(prim->textureId);
    Mtx44Identity(texMtx.m);
    value = anim->waveAmp[0];
    if (value != lbl_8029DC94) {
        texMtx.m[0][0] = value * SinPoly(time * anim->waveFreq[0] + anim->wavePhase[0]) + (lbl_8029DC90 - value);
    }
    value = anim->scrollRate[0];
    if (value != lbl_8029DC94) {
        texMtx.m[2][0] = SplitFloatToInt(&i, time * value);
    }
    value = anim->waveAmp[1];
    if (value != lbl_8029DC94) {
        texMtx.m[1][1] = value * SinPoly(time * anim->waveFreq[1] + anim->wavePhase[1]) + (lbl_8029DC90 - value);
    }
    value = anim->scrollRate[1];
    if (value != lbl_8029DC94) {
        texMtx.m[2][1] = SplitFloatToInt(&i, time * value);
    }
    for (i = 0, texGenMask = anim->texGenMask; texGenMask != 0; texGenMask >>= 1, i++) {
        SetChannelMtx(i + 6, texMtx.m);
        SetTexCoordGenValue(i, i + 0x1E);
    }
    g_renderState.unk6EB |= anim->texGenMask;

    hasColor = (prim->flags >> 1) & 1;
    uvSetCount = prim->uvSetCount;
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    if (hasColor) {
        u8 *vertices;

        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX16, GX_CLR_RGBA, GX_RGBA8, 0);
        vertices = (u8 *) prim->vertices;
        stream = (u16 *) (vertices + prim->vertexCount * 0x18);
        GXSetArray(GX_VA_POS, vertices, 0x18);
        GXSetArray(GX_VA_NRM, vertices + 0xC, 0x18);
        GXSetArray(GX_VA_CLR0, vertices + 0x14, 0x18);
    } else {
        u8 *vertices;

        vertices = (u8 *) prim->vertices;
        stream = (u16 *) (vertices + prim->vertexCount * 0x14);
        GXSetArray(GX_VA_POS, vertices, 0x14);
        GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    }
    uvs = (s16 *) stream;
    uvCount = prim->uvCount * uvSetCount;
    stream += uvCount * 2;
    if (anim->noiseAmp[0] != lbl_8029DC94 || anim->noiseAmp[1] != lbl_8029DC94) {
        u32 size = uvCount * 4;
        s16 *dst;
        PsPair freq;
        PsPair amp;
        s32 k;

        if (anim->noisyUVs == NULL) {
            anim->noisyUVs = GameHeapAlloc(size);
        }
        dst = anim->noisyUVs;
        if (dst == NULL) {
            return;
        }
        SetGQR6(PSVEC_GQR_S16(10));
        freq = PsLoadPair(anim->noiseFreq);
        amp = PsLoadPair(anim->noiseAmp);
        for (k = 0; k < uvCount; uvs += 2, dst += 2, k++) {
            PsPair uv = PsLoadS16PairGQR6(uvs, 10);
            PsPair p = PsMul(uv, freq);
            PsPair q = PsSwap(p);

            noise[0] = Noise3D(PS_PAIR_FIRST(p), PS_PAIR_FIRST(q), time);
            noise[1] = Noise3D(PS_PAIR_FIRST(q), PS_PAIR_FIRST(p), time);
            PsStoreS16PairGQR6(dst, PsMadd(PsLoadPair(noise), amp, uv), 10);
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
        stream = g_shapeTriangleStreamFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_shapeQuadStreamFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
    }
}

#pragma opt_common_subs reset

/**
 * @note Address: 0x80063760
 * @note Size: 0x174
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the primitives of `node`'s shape through DrawTimedShapePrimitive, skipping
 * SHAPE_PRIMITIVE_HIDDEN ones. A node box wholly inside the view draws
 * every primitive; one straddling it culls each primitive by its own box
 * (unless it is the only one); one outside draws nothing. Returns the
 * number of primitives drawn.
 */
s32 DrawTimedShapeNode(SceneView *view, CollisionNode *node, ShapeTable *table, f32 time) {
    Vec corners[8];
    ShapeRecord *shape = table->entries[node->shapeIndex].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    s32 i;
    s32 drawn = 0;

    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
    ConcatMtx44(view->modelViewMtx, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        for (i = 0; i < shape->primitiveCount; i++) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                DrawTimedShapePrimitive(node, prim, time);
                drawn++;
            }
            prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
        }
        break;
    case 0:
        for (i = 0; i < shape->primitiveCount; i++) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)
                && (shape->primitiveCount == 1
                    || (BuildAabbCorners(corners, &prim->min.x, &prim->max.x, view->modelMtx.m),
                        ClassifyAabbCorners(corners, 6, view->planes) != -1))) {
                DrawTimedShapePrimitive(node, prim, time);
                drawn++;
            }
            prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
        }
        break;
    }
    return drawn;
}
