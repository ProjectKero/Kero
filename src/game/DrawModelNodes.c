#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildAabbCorners.h"
#include "game/BlendShapePrimitiveVertices.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ClipFocusSegmentToBox.h"
#include "game/CollisionNode.h"
#include "game/DepthSortedDrawList.h"
#include "game/DrawModelNodes.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/MtxRowConcat.h"
#include "game/Nop_800AA830.h"
#include "game/Nop_800AAB18.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/SkinShapePrimitive.h"
#include "game/TransformPoint.h"
#include "game/RenderSlotAnim.h"
#include "game/fn_8012C5C4.h"
#include "game/ClassifyAabbCorners.h"
#include "game/DrawShapePrimitive.h"

/* Retail inlines BuildNodeViewCorners into both particle draws, past the
 * default inline size limit. */
#pragma inline_max_size(1000)

extern const f32 kNodeBoundsEmptyMin; /* FLT_MAX: seeds a running minimum */
extern const f32 kNodeBoundsEmptyMax; /* -FLT_MAX: seeds a running maximum */

/**
 * @note Address: 0x80128568
 * @note Size: 0x1E8
 *
 * DrawShapeNode without the view culling or the focus-node fading: draws
 * every primitive of the shape node `node` not hidden, with `parentMtx`
 * (NULL at the top level) applied after the node's own matrix, a
 * translucent one queued depth-sorted at its centre. Returns the number of
 * primitives drawn.
 */
s32 DrawShapeNodeUnculled(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
    ShapeRecord *shape = shapeTable->entries[node->shapeIndex].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    s32 i;
    s32 drawn = 0;
    BOOL mtxLoaded = FALSE;
    Vec centre;

    NodeLocalToWorldMtx(view->modelMtx.m, node);
    if (parentMtx != NULL) {
        ConcatMtx44(view->modelMtx.m, view->modelMtx.m, parentMtx);
    }
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    for (i = 0; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
        if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
            if (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) {
                MidpointVec(&centre, &prim->min, &prim->max);
                TransformPoint(&centre, &centre, view->modelViewMtx.m);
                AddDepthSortedDrawNoVertices(view->drawStream, centre.z, node, prim);
            } else {
                if (!mtxLoaded) {
                    SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
                    mtxLoaded = TRUE;
                }
                lbl_8024FBD0[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](node, prim);
            }
            drawn++;
        }
    }
    return drawn;
}

/* The 8 world-space corners of `node`'s box: a particle node's extents are
 * already in world space; any other node's go through its matrix, which is
 * left in the view's modelMtx. */
static inline void BuildNodeViewCorners(SceneView *view, CollisionNode *node, Vec *corners) {
    if (node->treeState == 5) {
        corners[0].x = node->extentMin.x;
        corners[0].y = node->extentMax.y;
        corners[0].z = node->extentMax.z;
        corners[1].x = node->extentMax.x;
        corners[1].y = node->extentMax.y;
        corners[1].z = node->extentMax.z;
        corners[2].x = node->extentMax.x;
        corners[2].y = node->extentMax.y;
        corners[2].z = node->extentMin.z;
        corners[3].x = node->extentMin.x;
        corners[3].y = node->extentMax.y;
        corners[3].z = node->extentMin.z;
        corners[4].x = node->extentMin.x;
        corners[4].y = node->extentMin.y;
        corners[4].z = node->extentMax.z;
        corners[5].x = node->extentMax.x;
        corners[5].y = node->extentMin.y;
        corners[5].z = node->extentMax.z;
        corners[6].x = node->extentMax.x;
        corners[6].y = node->extentMin.y;
        corners[6].z = node->extentMin.z;
        corners[7].x = node->extentMin.x;
        corners[7].y = node->extentMin.y;
        corners[7].z = node->extentMin.z;
    } else {
        NodeLocalToWorldMtx(view->modelMtx.m, node);
        BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    }
}

/**
 * @note Address: 0x80128750
 * @note Size: 0x240
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the items of the particle node `node` straight away, when its box
 * is not wholly outside the view: each live item through its kind's
 * lbl_8024FC50 handler, twice when it is flagged for both depths.
 */
void DrawParticleNode(SceneView *view, CollisionNode *node, s32 unused) {
    Vec corners[8];
    ParticleItem *item;
    s32 i;

    BuildNodeViewCorners(view, node, corners);
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        for (i = 0; i < 4; i++) {
            item = node->particleItems[i];

            if (item != NULL && (item->kind != 0 || item->unk38 != 0)) {
                if (item->drawFlags & (PARTICLE_ITEM_AT_MIN_Z | PARTICLE_ITEM_AT_MAX_Z)) {
                    if (item->drawFlags & PARTICLE_ITEM_AT_MIN_Z) {
                        lbl_8024FC50[item->kind](view, node, item);
                    }
                    if (item->drawFlags & PARTICLE_ITEM_AT_MAX_Z) {
                        lbl_8024FC50[item->kind](view, node, item);
                    }
                } else {
                    lbl_8024FC50[item->kind](view, node, item);
                }
            }
        }
    }
}

/* Queues `item` on the view's depth-sorted draws: at the depth its flags
 * pick from the node's world bounds (computed once, on first use), or at
 * the node's centre. */
static inline void QueueParticleItem(SceneView *view, CollisionNode *node, ParticleItem *item, Vec *boundsMin,
                                     Vec *boundsMax, Vec *centre) {
    if (item != NULL && (item->kind != 0 || item->unk38 > 0)) {
        if (item->drawFlags & (PARTICLE_ITEM_AT_MIN_Z | PARTICLE_ITEM_AT_MAX_Z)) {
            if (item->drawFlags & PARTICLE_ITEM_AT_MIN_Z) {
                if (kNodeBoundsEmptyMin == boundsMin->z) {
                    fn_8012C5C4(node, boundsMin, boundsMax);
                }
                AddDepthSortedDrawNoVertices(view->drawStream, boundsMin->z, node, item);
            }
            if (item->drawFlags & PARTICLE_ITEM_AT_MAX_Z) {
                if (kNodeBoundsEmptyMax == boundsMax->z) {
                    fn_8012C5C4(node, boundsMin, boundsMax);
                }
                AddDepthSortedDrawNoVertices(view->drawStream, boundsMax->z, node, item);
            }
        } else {
            AddDepthSortedDrawNoVertices(view->drawStream, centre->z, node, item);
        }
    }
}

/**
 * @note Address: 0x80128990
 * @note Size: 0x4B0
 * @note Match: 100.00% (fuzzy)
 *
 * DrawParticleNode's deferred form: queues the node's items on the view's
 * depth-sorted draws instead of drawing them.
 */
void QueueParticleNodeDraws(SceneView *view, CollisionNode *node, s32 unused) {
    Vec centre;
    Vec boundsMin;
    Vec boundsMax;
    Vec corners[8];

    BuildNodeViewCorners(view, node, corners);
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        boundsMin.z = kNodeBoundsEmptyMin;
        boundsMax.z = kNodeBoundsEmptyMax;
        TransformPoint(&centre, &node->pos, view->viewMtx);
        QueueParticleItem(view, node, node->particleItems[0], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleItems[1], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleItems[2], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleItems[3], &boundsMin, &boundsMax, &centre);
    }
}

/* Widens the running bounds `boundsMin`/`boundsMax` over the box `min`/`max`. */
static inline void GrowBounds(Vec *boundsMin, Vec *boundsMax, Vec *min, Vec *max) {
    if (boundsMin->x > min->x) {
        boundsMin->x = min->x;
    }
    if (boundsMin->y > min->y) {
        boundsMin->y = min->y;
    }
    if (boundsMin->z > min->z) {
        boundsMin->z = min->z;
    }
    if (boundsMax->x < max->x) {
        boundsMax->x = max->x;
    }
    if (boundsMax->y < max->y) {
        boundsMax->y = max->y;
    }
    if (boundsMax->z < max->z) {
        boundsMax->z = max->z;
    }
}

/* Whether the box `min`/`max`, through the view's modelMtx, is not wholly
 * outside the view; `corners` is scratch. */
static inline BOOL BoxInView(SceneView *view, Vec *min, Vec *max, Vec *corners) {
    BuildAabbCorners(corners, &min->x, &max->x, view->modelMtx.m);
    return ClassifyAabbCorners(corners, 6, view->planes) != -1;
}

/* Draws one primitive of a morphing shape node, blended into `vertexBuffer`:
 * a translucent or faded one is queued depth-sorted at its centre, any
 * other drawn straight away (loading the node's matrix first if
 * `*mtxLoaded` is not yet set). */
static inline void DrawMorphPrimitive(SceneView *view, CollisionNode *node, ShapePrimitive *prim,
                                      ShapePrimitive *target, void *vertexBuffer, f32 weight, BOOL *mtxLoaded,
                                      Vec *centre) {
    void *vertices = BlendShapePrimitiveVertices(vertexBuffer, prim, target, weight);

    if (prim->flags & (SHAPE_PRIMITIVE_TRANSLUCENT | SHAPE_PRIMITIVE_FADED)) {
        MidpointVec(centre, &prim->min, &prim->max);
        TransformPoint(centre, centre, view->modelViewMtx.m);
        AddDepthSortedDraw(view->drawStream, node, prim, vertices, centre->z);
    } else {
        if (!*mtxLoaded) {
            SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
            *mtxLoaded = TRUE;
        }
        if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
            Nop_800AA830(node, prim, vertices);
        } else {
            DrawShapePrimitiveWithVertices(node, prim, vertices);
        }
    }
}

/**
 * @note Address: 0x80128E40
 * @note Size: 0x524
 * @note Match: 100.00% (fuzzy)
 *
 * Draws a morphing shape node (see MorphShapeData) with `parentMtx`
 * (NULL at the top level) applied after its own matrix: every primitive
 * not hidden, culled one by one when the node's box straddles the view,
 * then shrinks the node's extents to the drawn primitives' bounds.
 * Returns the number drawn.
 */
s32 DrawMorphShapeNode(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
    MorphShapeData *morph = node->extraData;
    f32 weight = morph->weight;
    ShapeRecord *shape = shapeTable->entries[morph->fromShape].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    ShapePrimitive *target = &shapeTable->entries[morph->toShape].shape->firstPrimitive;
    s32 drawn;
    u8 *vertexBuffer = morph->vertexBuffer;
    s32 vertexStride = morph->vertexStride;
    BOOL mtxLoaded = FALSE;
    Vec centre;
    Vec boundsMin;
    Vec boundsMax;
    Vec corners[8];
    s32 i;

    NodeLocalToWorldMtx(view->modelMtx.m, node);
    if (parentMtx != NULL) {
        ConcatMtx44(view->modelMtx.m, view->modelMtx.m, parentMtx);
    }
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    SetShapeNormalGQR();
    drawn = 0;
    boundsMin.z = boundsMin.y = boundsMin.x = kNodeBoundsEmptyMin;
    boundsMax.z = boundsMax.y = boundsMax.x = kNodeBoundsEmptyMax;
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        for (i = 0; i < shape->primitiveCount; i++, vertexBuffer += vertexStride * prim->vertexCount,
            prim = NextShapePrimitive(prim), target = NextShapePrimitive(target)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                DrawMorphPrimitive(view, node, prim, target, vertexBuffer, weight, &mtxLoaded, &centre);
                GrowBounds(&boundsMin, &boundsMax, &prim->min, &prim->max);
                drawn++;
            }
        }
        break;
    case 0:
        for (i = 0; i < shape->primitiveCount; i++, vertexBuffer += vertexStride * prim->vertexCount,
            prim = NextShapePrimitive(prim), target = NextShapePrimitive(target)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN) &&
                (shape->primitiveCount == 1 || BoxInView(view, &prim->min, &prim->max, corners))) {
                DrawMorphPrimitive(view, node, prim, target, vertexBuffer, weight, &mtxLoaded, &centre);
                GrowBounds(&boundsMin, &boundsMax, &prim->min, &prim->max);
                drawn++;
            }
        }
        break;
    }
    if (drawn > 0) {
        node->extentMin = boundsMin;
        node->extentMax = boundsMax;
    }
    return drawn;
}

/**
 * @note Address: 0x80129364
 * @note Size: 0x6AC
 * @note Match: 100.00% (fuzzy)
 *
 * Draws a render slot node (tree state 4): every primitive of every shape
 * of its model not hidden, a skinned one after skinning it into the slot's
 * vertex buffer. Unless `skipNodeCull` or the slot's RENDER_SLOT_SKIP_CULL
 * (cleared here) is set, a node wholly outside the view is skipped and one
 * wholly inside is not culled primitive by primitive. Recomputes the
 * bounds of the node and of its shapes from their primitives as it goes.
 * Returns the number of primitives drawn.
 */
s32 DrawRenderSlotNode(SceneView *view, CollisionNode *node, BOOL skipNodeCull) {
    RenderSlotExtraData *slot;
    ParsedBlobHeader *model;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    s32 i;
    s32 j;
    s32 drawn;
    s32 visibility;
    BOOL mvLoaded;
    BOOL mtxLoaded;
    void *vertices;
    Vec centre;
    Vec plainCentre;
    Vec bounds[2];
    Vec corners[8];

    mvLoaded = FALSE;
    mtxLoaded = FALSE;
    slot = node->extraData;
    model = slot->link;

    if (slot->flags & RENDER_SLOT_MIRRORED) {
        NodeMirroredLocalToWorldMtx(view->modelMtx.m, node);
        SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
    } else {
        NodeLocalToWorldMtx(view->modelMtx.m, node);
    }
    if (skipNodeCull || (slot->flags & RENDER_SLOT_SKIP_CULL)) {
        slot->flags &= ~RENDER_SLOT_SKIP_CULL;
        visibility = 0;
    } else {
        BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
        visibility = ClassifyAabbCorners(corners, 6, view->planes);
    }
    drawn = 0;
    if (visibility >= 0) {
        node->extentMin.z = node->extentMin.y = node->extentMin.x = kNodeBoundsEmptyMin;
        node->extentMax.z = node->extentMax.y = node->extentMax.x = kNodeBoundsEmptyMax;
        PoseRenderSlotSkeleton(node, skipNodeCull);
        for (i = 0; i < model->recordCount; i++) {
            shape = model->recordTable[i];
            if (shape->flags & SHAPE_RECORD_HIDDEN) {
                continue;
            }
            shape->min.z = shape->min.y = shape->min.x = kNodeBoundsEmptyMin;
            shape->max.z = shape->max.y = shape->max.x = kNodeBoundsEmptyMax;
            for (j = 0, prim = &shape->firstPrimitive; j < shape->primitiveCount; j++, prim = NextShapePrimitive(prim)) {
                if (prim->flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
                    vertices = SkinShapePrimitive(model, slot, prim, bounds);
                    prim->min.x = bounds[0].x;
                    prim->min.y = bounds[0].y;
                    prim->min.z = bounds[0].z;
                    prim->max.x = bounds[1].x;
                    prim->max.y = bounds[1].y;
                    prim->max.z = bounds[1].z;
                    GrowBounds(&shape->min, &shape->max, &bounds[0], &bounds[1]);
                    if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN) &&
                        (visibility == 1 || BoxInView(view, &bounds[0], &bounds[1], corners))) {
                        if ((!(view->unk1E4 & 1) && (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT)) ||
                            slot->unkE8 > kMtxColumnZero) {
                            MidpointVec(&centre, &bounds[0], &bounds[1]);
                            if (!mvLoaded) {
                                ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
                                mvLoaded = TRUE;
                            }
                            TransformPoint(&centre, &centre, view->modelViewMtx.m);
                            AddDepthSortedDrawDepthFirst(view->drawStream, centre.z, node, prim, vertices);
                        } else {
                            if (!mtxLoaded) {
                                SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
                                mtxLoaded = TRUE;
                            }
                            lbl_8029BDB0[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](model, prim, vertices);
                        }
                        drawn++;
                    }
                    GrowBounds(&node->extentMin, &node->extentMax, &bounds[0], &bounds[1]);
                } else if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                    if (BoxInView(view, &prim->min, &prim->max, corners)) {
                        if ((!(view->unk1E4 & 1) && (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT)) ||
                            slot->unkE8 > kMtxColumnZero) {
                            MidpointVec(&plainCentre, &prim->min, &prim->max);
                            if (!mvLoaded) {
                                ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
                                mvLoaded = TRUE;
                            }
                            TransformPoint(&plainCentre, &plainCentre, view->modelViewMtx.m);
                            AddDepthSortedDrawNoVertices(view->drawStream, plainCentre.z, node, prim);
                        } else {
                            if (!mtxLoaded) {
                                SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
                                mtxLoaded = TRUE;
                            }
                            if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
                                Nop_800AAB18(node, prim);
                            } else {
                                DrawShapePrimitive(node, prim);
                            }
                        }
                        drawn++;
                    }
                    GrowBounds(&node->extentMin, &node->extentMax, &prim->min, &prim->max);
                }
            }
        }
    }
    SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    return drawn;
}

/* Whether the face mesh `mesh` of `node` hides the view's focus node. */
static inline BOOL FaceMeshHidesFocus(CollisionNode *node, ShapeRecord *mesh, s32 focusActive,
                                      SceneViewFocus *focus) {
    Mtx44 mtx;
    Vec corners[8];

    NodeLocalToWorldMtx(mtx, node);
    BuildAabbCorners(corners, &mesh->min.x, &mesh->max.x, mtx);
    return ClipFocusSegmentToBox(corners, focusActive, focus) != -1 ? TRUE : FALSE;
}

/* Draws one primitive of a shape node: a translucent or faded one is
 * queued depth-sorted at its centre, any other drawn straight away through
 * the node's lbl_8024FBD0 handler (loading the node's matrix first if
 * `*mtxLoaded` is not yet set). */
static inline void SubmitShapePrimitive(SceneView *view, CollisionNode *node, ShapePrimitive *prim,
                                        BOOL *mtxLoaded, Vec *centre) {
    if (prim->flags & (SHAPE_PRIMITIVE_TRANSLUCENT | SHAPE_PRIMITIVE_FADED)) {
        MidpointVec(centre, &prim->min, &prim->max);
        TransformPoint(centre, centre, view->modelViewMtx.m);
        AddDepthSortedDrawNoVertices(view->drawStream, centre->z, node, prim);
    } else {
        if (!*mtxLoaded) {
            SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & COLLISION_NODE_FLAG_SCALED);
            *mtxLoaded = TRUE;
        }
        lbl_8024FBD0[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](node, prim);
    }
}

/**
 * @note Address: 0x80129A10
 * @note Size: 0x62C
 * @note Match: 100.00% (fuzzy)
 *
 * Draws a shape node with `parentMtx` (NULL at the top level) applied
 * after its own matrix: every primitive not hidden, culled one by one when
 * the node's box straddles the view. While the view has a focus node, an
 * opaque primitive of a node without flag 0x20 that stands in front of it
 * (by the node's collision face mesh, or failing that its box) is flagged
 * SHAPE_PRIMITIVE_FADED, and so drawn see-through. Returns the number of
 * primitives drawn.
 */
s32 DrawShapeNode(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
    ShapeRecord *mesh;
    ShapeRecord *shape = shapeTable->entries[node->shapeIndex].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    s32 drawn = 0;
    BOOL mtxLoaded = FALSE;
    BOOL hidesFocus = FALSE;
    s32 i;
    Vec centre;
    Vec corners[8];

    mesh = NULL;
    NodeLocalToWorldMtx(view->modelMtx.m, node);
    if (parentMtx != NULL) {
        ConcatMtx44(view->modelMtx.m, view->modelMtx.m, parentMtx);
    }
    ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, view->modelMtx.m);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        if (!(node->flags & 0x20) && view->focusActive > 0) {
            ShapeRecord *faceMesh = GetShapeTableFaceMeshes(shapeTable, node->shapeIndex);

            if (faceMesh != NULL) {
                do {
                    if (FaceMeshHidesFocus(node, faceMesh, view->focusActive, &view->focus)) {
                        hidesFocus = TRUE;
                        break;
                    }
                    faceMesh = faceMesh->faceMesh.next;
                } while (faceMesh != NULL);
            }
        }
        for (i = 0; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                if (!(prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) && !(node->flags & 0x20)) {
                    if (hidesFocus) {
                        prim->flags |= SHAPE_PRIMITIVE_FADED;
                    } else if (view->focusActive > 0 &&
                               ClipFocusSegmentToBox(corners, view->focusActive, &view->focus) != -1) {
                        prim->flags |= SHAPE_PRIMITIVE_FADED;
                    }
                }
                SubmitShapePrimitive(view, node, prim, &mtxLoaded, &centre);
                drawn++;
            }
        }
        break;
    case 0:
        if (!(node->flags & 0x20) && view->focusActive > 0 &&
            (mesh = GetShapeTableFaceMeshes(shapeTable, node->shapeIndex)) != NULL) {
            if (FaceMeshHidesFocus(node, mesh, view->focusActive, &view->focus)) {
                hidesFocus = TRUE;
            }
        }
        for (i = 0; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN) &&
                (shape->primitiveCount == 1 || BoxInView(view, &prim->min, &prim->max, corners))) {
                if (!(prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) && !(node->flags & 0x20)) {
                    if (hidesFocus) {
                        prim->flags |= SHAPE_PRIMITIVE_FADED;
                    } else if (view->focusActive > 0 && mesh == NULL &&
                               ClipFocusSegmentToBox(corners, view->focusActive, &view->focus) != -1) {
                        prim->flags |= SHAPE_PRIMITIVE_FADED;
                    }
                }
                SubmitShapePrimitive(view, node, prim, &mtxLoaded, &centre);
                drawn++;
            }
        }
        break;
    }
    return drawn;
}