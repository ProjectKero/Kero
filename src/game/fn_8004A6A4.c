#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/QuadBatchExtraData.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/sweep_data/fn_8004A6A4.h"

/**
 * @note Address: 0x8004A6A4
 * @note Size: 0x1CC
 * @note Match: 100% (fuzzy)
 *
 * Draw callback of a node whose extra data holds 64 quads (see
 * QuadBatchExtraData): binds the texture of `item`, sets up position and
 * normal vertices, sets the color from the extra data's tint and emits the
 * 64 quads as 6 vertices each: three corners with the front normal, then the
 * same corners in the other winding with the back normal.
 */
void fn_8004A6A4(CollisionNode *node, void *item) {
    QuadBatchExtraData *extra = (QuadBatchExtraData *) ((Actor *) node)->extraData;
    QuadBatch *batch = &extra->batch;
    QuadBatchBlock *quad;
    s32 i;

    BindTextTexture(((ShapePrimitive *) item)->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xA, 1, 0, 4, 0);
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, batch->tint);
    FlushChannelState();
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 0x180);
    quad = batch->quads;
    for (i = 0; i < 64; i++, quad++) {
        GXPosition3f32(quad->corner[0].x, quad->corner[0].y, quad->corner[0].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[1].x, quad->corner[1].y, quad->corner[1].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[2].x, quad->corner[2].y, quad->corner[2].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[0].x, quad->corner[0].y, quad->corner[0].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
        GXPosition3f32(quad->corner[2].x, quad->corner[2].y, quad->corner[2].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
        GXPosition3f32(quad->corner[1].x, quad->corner[1].y, quad->corner[1].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
    }
    GXEnd();
}
