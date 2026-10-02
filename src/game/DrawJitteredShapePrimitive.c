#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawJitteredShapePrimitive.h"
#include "game/JitteredWaves.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/ShapeJitterState.h"
#include "game/ShapeRecord.h"
#include "game/UvJitterScratch.h"

/* Sends the texture coordinate pair at `uvTable + index * 4`, each half moved
 * by a square wave of its own value and `time`. */
static inline void SendJitteredUv(u8 *uvTable, s32 index, f32 time) {
    s16 pair[2];

    PsStorePair(g_uvJitterScratch, PsLoadS16PairIndexedGQR6(uvTable, index * 4, 14));
    g_uvJitterScratch[0] = g_uvJitterScratch[0]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[0], lbl_8029DA38, lbl_8029DA38, lbl_8029DA3C);
    g_uvJitterScratch[1] = g_uvJitterScratch[1]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[1], lbl_8029DA38, lbl_8029DA38, lbl_8029DA3C);
    PsStoreS16PairGQR6(pair, PsLoadPair(g_uvJitterScratch), 14);
    GXWGFifo.u16 = pair[0];
    GXWGFifo.u16 = pair[1];
}

/**
 * @note Address: 0x800561B0
 * @note Size: 0x51C
 * @note Match: 63.01% (fuzzy)
 *
 * Draws a shape primitive that has no vertex colors and one set of separate
 * texture coordinates (DrawShapePrimitive's SHAPE_PRIMITIVE_SEPARATE_UVS path),
 * with every texture coordinate wobbling: each corner's pair is moved by a
 * jittered square wave of its own value and the node's wave clock, so the
 * texture shimmers.
 *
 * NonMatching: retail loads the two wave constants again at every use; as
 * `const` externs (the declaration InitActorLink needs to match) they are held
 * in float registers across the loops here, which makes this far larger.
 */
void DrawJitteredShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    f32 time;
    u8 *vertices;
    u8 *uvTable;
    u16 *stream;
    s32 triangleCount;
    s32 quadCount;
    s32 i;

    SetGQR6(PSVEC_GQR6_FIXED14);
    time = ((ShapeJitterState *) node->extraData)->time;
    BindTextTexture(prim->textureId);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    vertices = (u8 *) prim->vertices;
    uvTable = vertices + prim->vertexCount * 0x14;
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uvTable + prim->uvCount * prim->uvSetCount * 4);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
    FlushChannelState();
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            GXWGFifo.u16 = stream[0];
            GXWGFifo.u16 = stream[0];
            SendJitteredUv(uvTable, stream[1], time);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time);
            stream += 6;
        }
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            GXWGFifo.u16 = stream[0];
            GXWGFifo.u16 = stream[0];
            SendJitteredUv(uvTable, stream[1], time);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time);
            GXWGFifo.u16 = stream[6];
            GXWGFifo.u16 = stream[6];
            SendJitteredUv(uvTable, stream[7], time);
            stream += 8;
        }
    }
}
