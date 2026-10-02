#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/DrawShimmerShapePrimitive.h"
#include "game/JitteredWaves.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/ShapeShimmerState.h"
#include "game/SharedConstants.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/AlignedMtx44.h"

extern const f32 lbl_8029DA40;
extern const f32 lbl_8029DA44;
extern const f32 lbl_8029DA48;
extern const f32 lbl_8029DA4C;
extern const f32 lbl_8029DA50;
extern const f32 lbl_8029DA54;

/* Sends the corner whose vertex index is `*entry`: its position and normal indices, then
 * its color, the tint of the draw list with an alpha that shimmers. The alpha
 * is how squarely the corner faces `eye`, times a jittered wave of the corner's
 * x + y and the node's clock. */
static inline void SendShimmerCorner(ShapeSkinVertex *vertices, u16 *entry, ShapeShimmerState *state, Vec *eye,
                                     u8 *tint) {
    ShapeSkinVertex *vertex;
    f32 clock;
    f32 phase;
    Vec toward;
    Vec normal;
    f32 alpha;

    GXWGFifo.u16 = *entry;
    GXWGFifo.u16 = *entry;
    clock = state->clock;
    vertex = &vertices[*entry];
    phase = vertex->pos.x + vertex->pos.y;
    S16VecToVecGQR6(&normal, &vertex->normal);
    ComputeNormalizedDelta(&toward, &vertex->pos, eye);
    alpha = lbl_8029DA40
        * (lbl_8029DA44
           * (DotVec(&toward, &normal)
              * (lbl_8029DA48
                 * (lbl_8029DA3C
                    + SampleJitteredSmoothWave(lbl_8029DA4C * clock + lbl_8029DA50 * phase, lbl_8029DA38, lbl_8029DA38,
                                               lbl_8029DA3C)))));
    if (alpha < lbl_8029DA38) {
        alpha = lbl_8029DA38;
    }
    if (alpha > lbl_8029DA3C) {
        alpha = lbl_8029DA3C;
    }
    GXWGFifo.u8 = tint[0];
    GXWGFifo.u8 = tint[1];
    GXWGFifo.u8 = tint[2];
    GXWGFifo.u8 = (u8) (u32) (lbl_8029DA54 * alpha);
}

/**
 * @note Address: 0x800566CC
 * @note Size: 0x8F8
 * @note Match: 85.78% (fuzzy)
 *
 * Draws a shape primitive that has no vertex colors (kind 6 of the node-item
 * draw table), its triangles and then its quads, with a shimmering alpha: each
 * corner is sent as its position and normal indices and the draw list's tint
 * colour with an alpha made from how squarely it faces the camera and a
 * jittered wave over time (SendShimmerCorner). The camera is found as the
 * channel 1 matrix's translation taken into the node's space.
 *
 * NonMatching: retail keeps three copies of the 0 and 1 constants in float
 * registers for the clamps and reloads them for the wave's arguments, and
 * converts the alpha byte through a different path (about 28 instructions
 * more).
 */
void DrawShimmerShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ShapeShimmerState *state = node->extraData;
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldToLocal;
    Vec eye;
    u32 tint;
    u8 *vertices;
    u16 *stream;
    s32 triangleCount;
    s32 quadCount;
    s32 stride;
    s32 i;

    SetGQR6(PSVEC_GQR6_FIXED14);
    GetChannelMtx(1, cameraMtx.m);
    InverseAffineMtx44(worldToLocal.m, cameraMtx.m);
    eye.x = worldToLocal.m[3][0];
    eye.y = worldToLocal.m[3][1];
    eye.z = worldToLocal.m[3][2];
    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoint(&eye, &eye, worldToLocal.m);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTextTexture(prim->textureId);
    tint = g_renderState.drawItemList->unk18;
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    vertices = (u8 *) prim->vertices;
    stride = prim->uvSetCount * 4 + 0x14;
    GXSetArray(GX_VA_POS, vertices, (u8) stride);
    GXSetArray(GX_VA_NRM, vertices + 0xC, (u8) stride);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    FlushChannelState();
    stream = (u16 *) (vertices + stride * prim->vertexCount);
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[0], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[1], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[2], state, &eye, (u8 *) &tint);
            stream += 3;
        }
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[0], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[1], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[2], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[3], state, &eye, (u8 *) &tint);
            stream += 4;
        }
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}
