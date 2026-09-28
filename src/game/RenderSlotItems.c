#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildAabbCorners.h"
#include "game/SetChannelMtx.h"
#include "game/TransformPoint.h"
#include "game/BlendShapePrimitiveVertices.h"
#include "game/DrawShapePrimitive.h"
#include "game/ClassifyAabbCorners.h"
#include "game/DepthSortedDrawList.h"
#include "game/Nop_800AA830.h"
#include "game/FlushRenderSlotItems.h"
#include "game/FlushRenderSlotItemsStatic.h"
#include "game/GrowBounds.h"
#include "game/PsVec.h"

/**
 * @note Address: 0x80057EF0
 * @note Size: 0x228
 *
 * Draws one child of a morphing render-slot node (BuildAndFlushRenderSlotChildren)
 * whose box crosses a clip plane: each primitive of `from`, blended toward
 * the matching primitive of `to` by `morph->weight` into
 * `morph->vertexBuffer`, unless its own box is culled (`corners` is
 * scratch; a single-primitive shape is never culled). A translucent
 * primitive is queued depth-sorted at `depth`, any other drawn straight
 * away. Every drawn primitive's box widens `node`'s bounds.
 */
void FlushRenderSlotItems(SceneView *view, CollisionNode *node, CollisionNode *child, ShapeRecord *from,
                          ShapeRecord *to, MorphShapeData *morph, Vec *corners, f32 depth) {
    f32 weight;
    ShapePrimitive *prim;
    ShapePrimitive *target;
    s32 i;
    u8 *vertexBuffer;
    s32 vertexStride;

    SetGQR6(PSVEC_GQR6_FIXED14);
    SetChannelMtxMirrored(0, view->modelMtx.m, child->flags & COLLISION_NODE_FLAG_SCALED);

    weight = morph->weight;
    prim = &from->firstPrimitive;
    vertexBuffer = morph->vertexBuffer;
    target = &to->firstPrimitive;
    vertexStride = morph->vertexStride;

    for (i = 0; i < from->primitiveCount; i++) {
        s32 handle;

        if (from->primitiveCount == 1) {
            handle = 0;
        } else {
            BuildAabbCorners(corners, &prim->min.x, &prim->max.x, view->modelMtx.m);
            handle = ClassifyAabbCorners(corners, 6, view->planes);
        }

        if (handle != -1) {
            void *vertices = BlendShapePrimitiveVertices(vertexBuffer, prim, target, weight);

            if (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) {
                Vec centre;

                MidpointVec(&centre, &prim->min, &prim->max);
                TransformPoint(&centre, &centre, view->modelViewMtx.m);
                AddDepthSortedDraw(view->drawStream, child, prim, vertices, depth);
            } else if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
                Nop_800AA830(child, prim, vertices);
            } else {
                DrawShapePrimitiveWithVertices(child, prim, vertices);
            }

            GrowBounds(&node->extentMin, &node->extentMax, &prim->min, &prim->max);
        }

        vertexBuffer += vertexStride * prim->vertexCount;
        prim = NextShapePrimitive(prim);
        target = NextShapePrimitive(target);
    }
}

/**
 * @note Address: 0x80058118
 * @note Size: 0x1E8
 *
 * FlushRenderSlotItems for a child whose box is wholly inside the view:
 * the same blended draw of every primitive, without per-primitive culling.
 */
void FlushRenderSlotItemsStatic(SceneView *view, CollisionNode *node, CollisionNode *child, ShapeRecord *from,
                                ShapeRecord *to, MorphShapeData *morph, f32 depth) {
    f32 weight;
    ShapePrimitive *prim;
    ShapePrimitive *target;
    s32 i;
    u8 *vertexBuffer;
    s32 vertexStride;

    SetGQR6(PSVEC_GQR6_FIXED14);
    SetChannelMtxMirrored(0, view->modelMtx.m, child->flags & COLLISION_NODE_FLAG_SCALED);

    weight = morph->weight;
    prim = &from->firstPrimitive;
    vertexBuffer = morph->vertexBuffer;
    target = &to->firstPrimitive;
    vertexStride = morph->vertexStride;

    for (i = 0; i < from->primitiveCount; i++) {
        void *vertices = BlendShapePrimitiveVertices(vertexBuffer, prim, target, weight);

        if (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) {
            Vec centre;

            MidpointVec(&centre, &prim->min, &prim->max);
            TransformPoint(&centre, &centre, view->modelViewMtx.m);
            AddDepthSortedDraw(view->drawStream, child, prim, vertices, depth);
        } else if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
            Nop_800AA830(child, prim, vertices);
        } else {
            DrawShapePrimitiveWithVertices(child, prim, vertices);
        }

        GrowBounds(&node->extentMin, &node->extentMax, &prim->min, &prim->max);

        vertexBuffer += vertexStride * prim->vertexCount;
        prim = NextShapePrimitive(prim);
        target = NextShapePrimitive(target);
    }
}
