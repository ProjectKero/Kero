#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DepthSortedDrawList.h"
#include "game/DrawBillboardNode.h"
#include "game/DrawBillboardNumber.h"
#include "game/GameState.h"
#include "game/MtxRowConcat.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/TransformPoint.h"
#include "game/fn_80140120.h"
#include "game/fn_80140244.h"
#include "game/ClassifyAabbCorners.h"

extern const f32 kExtraDataField0x2CZero; /* 0.0f */

/**
 * @note Address: 0x80062174
 * @note Size: 0x18C
 * @note Match: 100.00% (fuzzy)
 *
 * Unless level flag 0x800 is set, and only when `node`'s box is at least
 * partly in view: queues the first primitive of `node`'s shape for depth
 * sorting by the view depth of its box centre, then loads a model matrix
 * that keeps the view's rotation undone (so the node faces the camera),
 * scaled by the node's scale and placed at its position, and draws the
 * node's extra data through DrawBillboardNumber.
 */
void DrawBillboardNode(SceneView *view, CollisionNode *node, ShapeTable *table) {
    ShapePrimitive *prim = &table->entries[node->shapeIndex].shape->firstPrimitive;
    Vec center;
    AlignedMtx44 mtx;
    Vec corners[8];

    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x800) {
        return;
    }
    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 0:
    case 1:
        MidpointVec(&center, &prim->min, &prim->max);
        TransformPoint(&center, &center, view->modelViewMtx.m);
        AddDepthSortedDrawNoVertices(view->drawStream, center.z, node, prim);
        GetChannelMtx(1, mtx.m);
        mtx.m[3][0] = kExtraDataField0x2CZero;
        mtx.m[3][1] = kExtraDataField0x2CZero;
        mtx.m[3][2] = kExtraDataField0x2CZero;
        fn_80140244(mtx.m);
        if (node->flags & COLLISION_NODE_FLAG_SCALED) {
            fn_80140120(mtx.m, &node->scale);
        }
        mtx.m[3][0] = node->pos.x;
        mtx.m[3][1] = node->pos.y;
        mtx.m[3][2] = node->pos.z;
        SetChannelMtxMirrored(0, mtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
        DrawBillboardNumber(((Actor *) node)->extraData);
        SetRenderOption(RENDER_OPTION_0x8F, 0);
        break;
    }
}
