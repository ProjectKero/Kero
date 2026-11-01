#include <dolphin/types.h>
#include <dolphin/mtx.h>

#include "game/ClassifyAabbCorners.h"
#include "game/RenderPipeline.h"
#include "game/Mtx44.h"
#include "game/ActorAlloc.h"
#include "game/DrawShapePrimitive.h"
#include "game/DepthSortedDrawList.h"
#include "game/ActorItems.h"
#include "game/GrowBounds.h"
#include "game/PsVec.h"
#include "game/Actor.h"
#include "game/AnimBlendState.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x80058118
 * @note Size: 0x1E8
 * @note Match: 100%
 *
 * FlushActorItems for a child whose box is wholly inside the view:
 * the same blended draw of every primitive, without per-primitive culling.
 */
void FlushActorItemsStatic(SceneView *view, Actor *node, Actor *child, ShapeRecord *from,
                                ShapeRecord *to, AnimBlendState *anim, f32 depth) {
    f32 weight;
    ShapePrimitive *prim;
    ShapePrimitive *target;
    s32 i;
    u8 *vertexBuffer;
    s32 vertexStride;

    SetGQR6(PSVEC_GQR6_FIXED14);
    SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, child->flags & ACTOR_FLAG_SCALED);

    weight = anim->weight;
    prim = &from->firstPrimitive;
    vertexBuffer = anim->vertexBuffer;
    target = &to->firstPrimitive;
    vertexStride = anim->vertexStride;

    for (i = 0; i < from->primitiveCount; i++) {
        void *vertices = BlendShapePrimitiveVertices(vertexBuffer, prim, target, weight);

        if (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) {
            Vec centre;

            MidpointVec(&centre, &prim->min, &prim->max);
            TransformPoint(&centre, &centre, view->modelViewMtx.m);
            AddDepthSortedDraw(view->drawStream, child, prim, vertices, depth);
        } else if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
            SkipAltShapePrimitive(child, prim, vertices);
        } else {
            DrawShapePrimitiveWithVertices(child, prim, vertices);
        }

        GrowBounds(&node->extentMin, &node->extentMax, &prim->min, &prim->max);

        vertexBuffer += vertexStride * prim->vertexCount;
        prim = NextShapePrimitive(prim);
        target = NextShapePrimitive(target);
    }
}

/**
 * @note Address: 0x80057EF0
 * @note Size: 0x228
 * @note Match: 100%
 *
 * Draws one child of a blended render-slot node (BuildAndFlushActorChildren)
 * whose box crosses a clip plane: each primitive of `from`, blended toward
 * the matching primitive of `to` by `anim->weight` into
 * `anim->vertexBuffer`, unless its own box is culled (`corners` is
 * scratch; a single-primitive shape is never culled). A translucent
 * primitive is queued depth-sorted at `depth`, any other drawn straight
 * away. Every drawn primitive's box widens `node`'s bounds.
 */
void FlushActorItems(SceneView *view, Actor *node, Actor *child, ShapeRecord *from,
                          ShapeRecord *to, AnimBlendState *anim, Vec *corners, f32 depth) {
    f32 weight;
    ShapePrimitive *prim;
    ShapePrimitive *target;
    s32 i;
    u8 *vertexBuffer;
    s32 vertexStride;

    SetGQR6(PSVEC_GQR6_FIXED14);
    SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, child->flags & ACTOR_FLAG_SCALED);

    weight = anim->weight;
    prim = &from->firstPrimitive;
    vertexBuffer = anim->vertexBuffer;
    target = &to->firstPrimitive;
    vertexStride = anim->vertexStride;

    for (i = 0; i < from->primitiveCount; i++) {
        s32 handle;

        if (from->primitiveCount == 1) {
            handle = 0;
        } else {
            BuildAabbCorners(corners, &prim->min, &prim->max, view->modelMtx.m);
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
                SkipAltShapePrimitive(child, prim, vertices);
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
