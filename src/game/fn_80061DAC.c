#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/RotatingTexMtx.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/ShapeStreamFns.h"
#include "game/TevStageSetters.h"
#include "game/fn_80061DAC.h"

extern const f32 lbl_8029DC48; /* the squared distance inside which the back faces are drawn too */

/* Retail recomputes the stream-table index at each use: this code was built
 * without CSE (as in DrawShapePrimitive). */
#pragma opt_common_subs off

/**
 * @note Address: 0x80061DAC
 * @note Size: 0x25C
 * @note Match: 99.04% (fuzzy)
 *
 * Draws the shape primitive `item` of `node` with separate texture
 * coordinate arrays and no vertex colors (the layout of DrawShapePrimitive's
 * SHAPE_PRIMITIVE_SEPARATE_UVS branch), textured through the rotating
 * texture matrix (channel 6). When the camera is within lbl_8029DC48 of the
 * node, first draws the back faces (front-face culling), then draws the
 * front faces.
 *
 * NonMatching: register numbering only.
 */
void fn_80061DAC(CollisionNode *node, void *item) {
    ShapePrimitive *prim = item;
    u8 *vertices;
    u8 *uv;
    u16 *stream;
    s32 uvSetCount;
    s32 i;
    s32 triangleCount;
    s32 quadCount;
    void *next;

    BindTextTexture(prim->textureId);
    SetChannelMtx(6, lbl_80263D50);
    g_renderState.unk6EB |= 1;
    SetTexCoordGenValue(0, 0x1E);
    vertices = (u8 *) prim->vertices;
    uvSetCount = prim->uvSetCount;
    uv = vertices + prim->vertexCount * 0x14;
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uv + prim->uvCount * uvSetCount * 4);
    for (i = 0; i < uvSetCount; i++) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + GX_VA_TEX0, uv, uvSetCount * 4);
        uv += 4;
    }
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (lbl_8029DC48 > SquareDistVec(&g_scene->activeView->camera.eye, &((Actor *) node)->pos)) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
        FlushChannelState();
        next = stream;
        if (triangleCount > 0) {
            next = g_shapeTriangleStreamFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
        }
        if (quadCount > 0) {
            g_shapeQuadStreamFns[18 + uvSetCount](GX_VTXFMT0, quadCount, next);
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    }
    FlushChannelState();
    if (triangleCount > 0) {
        stream = g_shapeTriangleStreamFns[18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_shapeQuadStreamFns[18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
    }
}
