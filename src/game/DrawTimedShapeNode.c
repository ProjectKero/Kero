#include <dolphin/types.h>
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawTimedShapeNode.h"
#include "game/MtxRowConcat.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/ClassifyAabbCorners.h"

/**
 * @note Address: 0x80063760
 * @note Size: 0x174
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the primitives of `node`'s shape through fn_80063330, skipping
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
                fn_80063330(node, prim, time);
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
                fn_80063330(node, prim, time);
                drawn++;
            }
            prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
        }
        break;
    }
    return drawn;
}
