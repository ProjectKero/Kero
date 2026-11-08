#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include <string.h>

#include "game/ParticleEmitter.h"
#include "game/ModelNodeDraw.h"
#include "game/Vec3Math.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/PsVec.h"
#include "game/ActorPool.h"
#include "game/ActorAlloc.h"
#include "game/Actor.h"
#include "game/DepthSortedDrawList.h"
#include "game/AnimBlendState.h"
#include "game/ShapeTable.h"
#include "game/GrowBounds.h"
#include "game/Mtx44.h"
#include "game/DrawShapePrimitive.h"
#include "game/ModelKeyLookup.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/ModelExtraData.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/ShapeSkinning.h"
#include "doom/z_zone.h"
#include <dolphin/gx/GXEnum.h>

/* The bodies of the two builders above, which the model draw functions
 * (DrawShapeNode) have inlined. */
static inline void NodeLocalToWorldMtx(Mtx44 m, Actor *node) {
    m[0][0] = node->rot[0].x;
    m[0][1] = node->rot[0].y;
    m[0][2] = node->rot[0].z;
    m[0][3] = 0.0f;
    m[1][0] = node->rot[1].x;
    m[1][1] = node->rot[1].y;
    m[1][2] = node->rot[1].z;
    m[1][3] = 0.0f;
    m[2][0] = node->rot[2].x;
    m[2][1] = node->rot[2].y;
    m[2][2] = node->rot[2].z;
    m[2][3] = 0.0f;
    m[3][0] = node->pos.x;
    m[3][1] = node->pos.y;
    m[3][2] = node->pos.z;
    m[3][3] = 1.0f;

    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(m, &node->scale);
    }
}

static inline void NodeMirroredLocalToWorldMtx(Mtx44 m, Actor *node) {
    m[0][0] = -node->rot[0].x;
    m[0][1] = -node->rot[0].y;
    m[0][2] = -node->rot[0].z;
    m[0][3] = 0.0f;
    m[1][0] = node->rot[1].x;
    m[1][1] = node->rot[1].y;
    m[1][2] = node->rot[1].z;
    m[1][3] = 0.0f;
    m[2][0] = node->rot[2].x;
    m[2][1] = node->rot[2].y;
    m[2][2] = node->rot[2].z;
    m[2][3] = 0.0f;
    m[3][0] = node->pos.x;
    m[3][1] = node->pos.y;
    m[3][2] = node->pos.z;
    m[3][3] = 1.0f;

    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(m, &node->scale);
    }
}

Actor **g_actorPool;

/**
 * @note Address: 0x8012A4B4
 * @note Size: 0x44
 *
 * `base` is a ShapeTable: appends shape `idx2` (entries[idx2].shape) to
 * the end of shape `idx1`'s face mesh chain (entries[idx1].faceMeshes,
 * linked through faceMesh.next), or makes it the chain if that is empty.
 * Returns the appended shape either way. The sole caller, OpLinkChildShapesToChain,
 * reads the returned shape's +0xC byte.
 */
ShapeRecord *LinkPoolNodeToChain(ShapeTable *base, s32 idx1, s32 idx2) {
    ShapeRecord *node = base->entries[idx2].shape;
    ShapeRecord *cur = base->entries[idx1].faceMeshes;

    if (cur == NULL) {
        base->entries[idx1].faceMeshes = node;
        return node;
    }

    while (cur->faceMesh.next != NULL) {
        cur = cur->faceMesh.next;
    }
    cur->faceMesh.next = node;
    return node;
}

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 *
 * Sets the global g_actorPool (the root actor list head, see
 * game/ModelNodeDraw.h) to `pool`. Sole caller is InitScene, passing
 * `g_scene+0x10`.
 */
void SetActorPool(Actor **pool) {
    g_actorPool = pool;
}

/**
 * @note Address: 0x8012A418
 * @note Size: 0x94
 *
 * Intrusive-linked-list link: the append counterpart to
 * UnpoolActor below. If `owner` is non-NULL: sets `node`'s own
 * owner field (+0) to `owner` (leaving +4 untouched) and appends
 * `node` to the end of `owner`'s child list (walking +8 as the head,
 * +4 as the "next" link), or claims it as the sole child if the list
 * was empty. If `owner` is NULL: clears both of `node`'s own +0/+4
 * fields first, then either claims the empty global
 * g_actorPool slot, or - if the list already has a head - sets
 * `node`'s +0 to the OLD head pointer and appends `node` to the end
 * of the current head's own +8 child chain (new parentless nodes
 * become children of the very first parentless node, not siblings in
 * a flat list).
 */
void PoolActor(Actor *owner, Actor *node) {
    Actor *cur;

    if (owner == NULL) {
        node->next = NULL;
        node->parent = NULL;
        if (g_actorPool != NULL) {
            cur = *g_actorPool;
            if (cur == NULL) {
                *g_actorPool = node;
                return;
            }
            node->parent = cur;
            cur = g_actorPool[0]->child;
            while (cur->next != NULL) {
                cur = cur->next;
            }
            cur->next = node;
        }
        return;
    }

    node->parent = owner;
    cur = owner->child;
    if (cur != NULL) {
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
    } else {
        owner->child = node;
    }
}

/**
 * @note Address: 0x8012A378
 * @note Size: 0xA0
 *
 * Intrusive-linked-list unlink: `node`'s own fields are +0
 * (owner/parent, NULL for a root node), +4 (next sibling). If `node`
 * has an owner, walks the owner's child list (starting at owner+8) to
 * find `node`'s predecessor and splices it out; if `node` is a root
 * (owner==NULL), walks the global g_actorPool list instead.
 * Always clears both of `node`'s own +0/+4 fields at the end.
 */
void UnpoolActor(Actor *node) {
    Actor *cur;
    Actor *owner = node->parent;

    if (owner != NULL) {
        cur = owner->child;
        if (cur == node) {
            owner->child = node->next;
        } else {
            while (cur != NULL && cur->next != node) {
                cur = cur->next;
            }
            if (cur != NULL) {
                cur->next = node->next;
            }
        }
    } else if (g_actorPool != NULL) {
        cur = *g_actorPool;
        while (cur != NULL && cur->next != node) {
            cur = cur->next;
        }
        if (cur != NULL) {
            cur->next = node->next;
        }
    }
    node->next = NULL;
    node->parent = NULL;
}

/**
 * @note Address: 0x8012A2EC
 * @note Size: 0x8C
 *
 * (Re)allocates the actor's extra data: frees the old buffer unless it is
 * borrowed (ACTOR_FLAG_EXTRA_BORROWED), allocates and zeroes `size`
 * bytes, and ORs `flags` into the actor's flags with the borrowed flag
 * cleared. Returns the new buffer.
 */
void *AllocExtraBuffer(void *ctx, s32 size, s32 flags) {
    void *old = ((Actor *) ctx)->extraData;

    if (old != NULL && (((Actor *) ctx)->flags & ACTOR_FLAG_EXTRA_BORROWED) == 0) {
        Z_Free(old);
    }

    ((Actor *) ctx)->extraData = Z_Malloc(size);
    memset(((Actor *) ctx)->extraData, 0, size);

    ((Actor *) ctx)->flags = (((Actor *) ctx)->flags & ~ACTOR_FLAG_EXTRA_BORROWED) | flags;

    return ((Actor *) ctx)->extraData;
}

/* The corners of each face of a box as BuildAabbCorners orders them. */
u8 g_boxFaceCorners[6][4] = {
    { 0, 1, 2, 3 }, { 7, 6, 5, 4 }, { 0, 4, 5, 1 }, { 1, 5, 6, 2 }, { 2, 6, 7, 3 }, { 3, 7, 4, 0 },
};

/* The 8 world-space corners of `node`'s box: a particle node's extents are
 * already in world space; any other node's go through its matrix, which is
 * left in the view's modelMtx. */
static inline void BuildNodeViewCorners(SceneView *view, Actor *node, Vec *corners) {
    if (node->type == ACTOR_TYPE_PARTICLE) {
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
        BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
    }
}

/* Queues `item` on the view's depth-sorted draws: at the depth its flags
 * pick from the node's world bounds (computed once, on first use), or at
 * the node's centre. */
static inline void QueueParticleItem(SceneView *view, Actor *node, ParticleEmitter *item, Vec *boundsMin,
                                     Vec *boundsMax, Vec *centre) {
    if (item != NULL && (item->header.kind != 0 || item->liveCount > 0)) {
        if (item->header.flags & (PARTICLE_TASK_AT_MIN_Z | PARTICLE_TASK_AT_MAX_Z)) {
            if (item->header.flags & PARTICLE_TASK_AT_MIN_Z) {
                if (FLT_MAX == boundsMin->z) {
                    ResolveNodeAabb(node, boundsMin, boundsMax);
                }
                AddDepthSortedDrawNoVertices(view->drawStream, boundsMin->z, node, item);
            }
            if (item->header.flags & PARTICLE_TASK_AT_MAX_Z) {
                if (-FLT_MAX == boundsMax->z) {
                    ResolveNodeAabb(node, boundsMin, boundsMax);
                }
                AddDepthSortedDrawNoVertices(view->drawStream, boundsMax->z, node, item);
            }
        } else {
            AddDepthSortedDrawNoVertices(view->drawStream, centre->z, node, item);
        }
    }
}

/* Whether the box `min`/`max`, through the view's modelMtx, is not wholly
 * outside the view; `corners` is scratch. */
static inline BOOL BoxInView(SceneView *view, Vec *min, Vec *max, Vec *corners) {
    BuildAabbCorners(corners, min, max, view->modelMtx.m);
    return ClassifyAabbCorners(corners, 6, view->planes) != -1;
}

/* Draws one primitive of a blended shape node, blended into `vertexBuffer`:
 * a translucent or faded one is queued depth-sorted at its centre, any
 * other drawn straight away (loading the node's matrix first if
 * `*mtxLoaded` is not yet set). */
static inline void DrawAnimBlendPrimitive(SceneView *view, Actor *node, ShapePrimitive *prim,
                                      ShapePrimitive *target, void *vertexBuffer, f32 weight, BOOL *mtxLoaded,
                                      Vec *centre) {
    void *vertices = BlendShapePrimitiveVertices(vertexBuffer, prim, target, weight);

    if (prim->flags & (SHAPE_PRIMITIVE_TRANSLUCENT | SHAPE_PRIMITIVE_FADED)) {
        MidpointVec(centre, &prim->min, &prim->max);
        TransformPoint(centre, centre, view->modelViewMtx.m);
        AddDepthSortedDraw(view->drawStream, node, prim, vertices, centre->z);
    } else {
        if (!*mtxLoaded) {
            SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
            *mtxLoaded = TRUE;
        }
        if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
            SkipAltShapePrimitive(node, prim, vertices);
        } else {
            DrawShapePrimitiveWithVertices(node, prim, vertices);
        }
    }
}

/* Whether the face mesh `mesh` of `node` hides the view's focus node. */
static inline BOOL FaceMeshHidesFocus(Actor *node, ShapeRecord *mesh, s32 focusActive,
                                      SceneViewFocus *focus) {
    Mtx44 mtx;
    Vec corners[8];

    NodeLocalToWorldMtx(mtx, node);
    BuildAabbCorners(corners, &mesh->min, &mesh->max, mtx);
    return ClipFocusSegmentToBox(corners, focusActive, focus) != -1 ? TRUE : FALSE;
}

/* Draws one primitive of a shape node: a translucent or faded one is
 * queued depth-sorted at its centre, any other drawn straight away through
 * the node's g_nodeItemDrawFns handler (loading the node's matrix first if
 * `*mtxLoaded` is not yet set). */
static inline void SubmitShapePrimitive(SceneView *view, Actor *node, ShapePrimitive *prim,
                                        BOOL *mtxLoaded, Vec *centre) {
    if (prim->flags & (SHAPE_PRIMITIVE_TRANSLUCENT | SHAPE_PRIMITIVE_FADED)) {
        MidpointVec(centre, &prim->min, &prim->max);
        TransformPoint(centre, centre, view->modelViewMtx.m);
        AddDepthSortedDrawNoVertices(view->drawStream, centre->z, node, prim);
    } else {
        if (!*mtxLoaded) {
            SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
            *mtxLoaded = TRUE;
        }
        g_nodeItemDrawFns[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](node, prim);
    }
}

/**
 * @note Address: 0x8012A244
 * @note Size: 0xA8
 *
 * Builds the forward (local-to-world) Mtx44 of a Actor: the
 * orientation basis rows copied straight across, the translation row the
 * node's `pos`, then scaled by ScaleMtx44Rows3 when ACTOR_FLAG_SCALED
 * is set (the inverse direction divides by it instead - see
 * BuildNodeWorldToLocalMtx).
 */
void BuildNodeLocalToWorldMtx(void *outMtx, void *node) {
    NodeLocalToWorldMtx(outMtx, node);
}

/**
 * @note Address: 0x8012A190
 * @note Size: 0xB4
 *
 * BuildNodeLocalToWorldMtx with the node's first basis row negated: the
 * node drawn mirrored (DrawDepthSortedDraws uses it for render slots
 * flagged mirrored, with the cull mode flipped).
 */
void BuildNodeMirroredLocalToWorldMtx(Mtx44 outMtx, Actor *node) {
    NodeMirroredLocalToWorldMtx(outMtx, node);
}

/**
 * @note Address: 0x8012A03C
 * @note Size: 0x154
 *
 * Builds a `Actor`'s own world-to-local INVERSE-transform Mtx44:
 * the upper-left 3x3 is the TRANSPOSE of the node's own orientation basis
 * (`rot[0]`/`rot[1]`/`rot[2]` become columns instead of rows -
 * the inverse of an orthonormal rotation matrix is its transpose), with
 * the 4th column zeroed.
 *
 * The translation row (row 3) is built two different ways depending on
 * `ACTOR_FLAG_ROTATED`:
 *   - if clear (identity orientation): row 3 = -pos directly (the trivial
 *     case - a plain axis-aligned node's own inverse translation is just
 *     its negated position).
 *   - if set: row 3[i] = -(pos . rot[i]), the real "rotate pos into
 *     the node's own local frame first" translation term (DotVec).
 *
 * When `ACTOR_FLAG_SCALED` is also set, tail-calls
 * ScaleMtx44ByAxisVec(out, invScale) with a 3-float per-axis
 * RECIPROCAL scale vector (1/scale.x, 1/scale.y, 1/scale.z) - consistent
 * with this being the INVERSE-transform direction (the forward transform,
 * BuildNodeLocalToWorldMtx, applies `scale` directly instead).
 *
 * Callers include ResolveActorSweepCollision, TestPointVsActor,
 * TestCapsuleNodeVsCorners, TestPointInsideConvexFaceRegion,
 * TestSegmentVsCapsuleNode and TestSegmentVsFaceNode.
 */
void BuildNodeWorldToLocalMtx(Mtx44 out, Actor *node) {

    out[0][0] = node->rot[0].x;
    out[0][1] = node->rot[1].x;
    out[0][2] = node->rot[2].x;
    out[0][3] = 0.0f;
    out[1][0] = node->rot[0].y;
    out[1][1] = node->rot[1].y;
    out[1][2] = node->rot[2].y;
    out[1][3] = 0.0f;
    out[2][0] = node->rot[0].z;
    out[2][1] = node->rot[1].z;
    out[2][2] = node->rot[2].z;
    out[2][3] = 0.0f;

    if (node->flags & ACTOR_FLAG_ROTATED) {
        out[3][0] = -DotVec(&node->pos, &node->rot[0]);
        out[3][1] = -DotVec(&node->pos, &node->rot[1]);
        out[3][2] = -DotVec(&node->pos, &node->rot[2]);
    } else {
        out[3][0] = -node->pos.x;
        out[3][1] = -node->pos.y;
        out[3][2] = -node->pos.z;
    }
    out[3][3] = 1.0f;

    if (node->flags & ACTOR_FLAG_SCALED) {
        Vec invScale;

        invScale.x = 1.0f / node->scale.x;
        invScale.y = 1.0f / node->scale.y;
        invScale.z = 1.0f / node->scale.z;
        ScaleMtx44ByAxisVec(out, &invScale);
    }
}

/**
 * @note Address: 0x80129A10
 * @note Size: 0x62C
 *
 * Draws a shape node with `parentMtx` (NULL at the top level) applied
 * after its own matrix: every primitive not hidden, culled one by one when
 * the node's box straddles the view. While the view has a focus node, an
 * opaque primitive of a node without flag 0x20 that stands in front of it
 * (by the node's collision face mesh, or failing that its box) is flagged
 * SHAPE_PRIMITIVE_FADED, and so drawn see-through. Returns the number of
 * primitives drawn.
 */
s32 DrawShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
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
    BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        if (!(node->flags & ACTOR_FLAG_NO_FADE) && view->focusActive > 0) {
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
                if (!(prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) && !(node->flags & ACTOR_FLAG_NO_FADE)) {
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
        if (!(node->flags & ACTOR_FLAG_NO_FADE) && view->focusActive > 0 &&
            (mesh = GetShapeTableFaceMeshes(shapeTable, node->shapeIndex)) != NULL) {
            if (FaceMeshHidesFocus(node, mesh, view->focusActive, &view->focus)) {
                hidesFocus = TRUE;
            }
        }
        for (i = 0; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN) &&
                (shape->primitiveCount == 1 || BoxInView(view, &prim->min, &prim->max, corners))) {
                if (!(prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT) && !(node->flags & ACTOR_FLAG_NO_FADE)) {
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

/**
 * @note Address: 0x80129364
 * @note Size: 0x6AC
 *
 * Draws a render slot node (ACTOR_TYPE_MODEL): every primitive of every shape
 * of its model not hidden, a skinned one after skinning it into the slot's
 * vertex buffer. Unless `skipNodeCull` or the slot's MODEL_SKIP_CULL
 * (cleared here) is set, a node wholly outside the view is skipped and one
 * wholly inside is not culled primitive by primitive. Recomputes the
 * bounds of the node and of its shapes from their primitives as it goes.
 * Returns the number of primitives drawn.
 */
s32 DrawActorModel(SceneView *view, Actor *node, BOOL skipNodeCull) {
    ModelExtraData *slot;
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

    if (slot->flags & MODEL_MIRRORED) {
        NodeMirroredLocalToWorldMtx(view->modelMtx.m, node);
        SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_FRONT);
    } else {
        NodeLocalToWorldMtx(view->modelMtx.m, node);
    }
    if (skipNodeCull || (slot->flags & MODEL_SKIP_CULL)) {
        slot->flags &= ~MODEL_SKIP_CULL;
        visibility = 0;
    } else {
        BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
        visibility = ClassifyAabbCorners(corners, 6, view->planes);
    }
    drawn = 0;
    if (visibility >= 0) {
        node->extentMin.z = node->extentMin.y = node->extentMin.x = FLT_MAX;
        node->extentMax.z = node->extentMax.y = node->extentMax.x = -FLT_MAX;
        PoseActorSkeleton(node, skipNodeCull);
        for (i = 0; i < model->recordCount; i++) {
            shape = model->recordTable[i];
            if (shape->flags & SHAPE_RECORD_HIDDEN) {
                continue;
            }
            shape->min.z = shape->min.y = shape->min.x = FLT_MAX;
            shape->max.z = shape->max.y = shape->max.x = -FLT_MAX;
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
                        if ((!(view->drawFlags & 1) && (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT)) ||
                            slot->forceDepthSort > 0.0f) {
                            MidpointVec(&centre, &bounds[0], &bounds[1]);
                            if (!mvLoaded) {
                                ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
                                mvLoaded = TRUE;
                            }
                            TransformPoint(&centre, &centre, view->modelViewMtx.m);
                            AddDepthSortedDrawDepthFirst(view->drawStream, centre.z, node, prim, vertices);
                        } else {
                            if (!mtxLoaded) {
                                SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
                                mtxLoaded = TRUE;
                            }
                            g_extraDrawFns[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](model, prim, vertices);
                        }
                        drawn++;
                    }
                    GrowBounds(&node->extentMin, &node->extentMax, &bounds[0], &bounds[1]);
                } else if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                    if (BoxInView(view, &prim->min, &prim->max, corners)) {
                        if ((!(view->drawFlags & 1) && (prim->flags & SHAPE_PRIMITIVE_TRANSLUCENT)) ||
                            slot->forceDepthSort > 0.0f) {
                            MidpointVec(&plainCentre, &prim->min, &prim->max);
                            if (!mvLoaded) {
                                ConcatMtx44(view->modelViewMtx.m, view->modelMtx.m, view->viewMtx);
                                mvLoaded = TRUE;
                            }
                            TransformPoint(&plainCentre, &plainCentre, view->modelViewMtx.m);
                            AddDepthSortedDrawNoVertices(view->drawStream, plainCentre.z, node, prim);
                        } else {
                            if (!mtxLoaded) {
                                SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
                                mtxLoaded = TRUE;
                            }
                            if (prim->flags & SHAPE_PRIMITIVE_ALT_HANDLER) {
                                DrawShapePrimitiveFlagged(node, prim);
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
    SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
    return drawn;
}

/**
 * @note Address: 0x80128E40
 * @note Size: 0x524
 *
 * Draws a blended shape node (see AnimBlendState) with `parentMtx`
 * (NULL at the top level) applied after its own matrix: every primitive
 * not hidden, culled one by one when the node's box straddles the view,
 * then shrinks the node's extents to the drawn primitives' bounds.
 * Returns the number drawn.
 */
s32 DrawAnimBlendShapeNode(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
    AnimBlendState *anim = node->extraData;
    f32 weight = anim->weight;
    ShapeRecord *shape = shapeTable->entries[anim->fromShape].shape;
    ShapePrimitive *prim = &shape->firstPrimitive;
    ShapePrimitive *target = &shapeTable->entries[anim->toShape].shape->firstPrimitive;
    s32 drawn;
    u8 *vertexBuffer = anim->vertexBuffer;
    s32 vertexStride = anim->vertexStride;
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
    BuildAabbCorners(corners, &node->extentMin, &node->extentMax, view->modelMtx.m);
    SetShapeNormalGQR();
    drawn = 0;
    boundsMin.z = boundsMin.y = boundsMin.x = FLT_MAX;
    boundsMax.z = boundsMax.y = boundsMax.x = -FLT_MAX;
    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        for (i = 0; i < shape->primitiveCount; i++, vertexBuffer += vertexStride * prim->vertexCount,
            prim = NextShapePrimitive(prim), target = NextShapePrimitive(target)) {
            if (!(prim->flags & SHAPE_PRIMITIVE_HIDDEN)) {
                DrawAnimBlendPrimitive(view, node, prim, target, vertexBuffer, weight, &mtxLoaded, &centre);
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
                DrawAnimBlendPrimitive(view, node, prim, target, vertexBuffer, weight, &mtxLoaded, &centre);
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
 * @note Address: 0x80128990
 * @note Size: 0x4B0
 *
 * DrawParticleNode's deferred form: queues the node's items on the view's
 * depth-sorted draws instead of drawing them.
 */
void QueueParticleNodeDraws(SceneView *view, Actor *node, s32 unused) {
    Vec centre;
    Vec boundsMin;
    Vec boundsMax;
    Vec corners[8];

    BuildNodeViewCorners(view, node, corners);
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        boundsMin.z = FLT_MAX;
        boundsMax.z = -FLT_MAX;
        TransformPoint(&centre, &node->pos, view->viewMtx);
        QueueParticleItem(view, node, node->particleTasks[0], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleTasks[1], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleTasks[2], &boundsMin, &boundsMax, &centre);
        QueueParticleItem(view, node, node->particleTasks[3], &boundsMin, &boundsMax, &centre);
    }
}

/**
 * @note Address: 0x80128750
 * @note Size: 0x240
 *
 * Draws the items of the particle node `node` straight away, when its box
 * is not wholly outside the view: each live item through its kind's
 * g_particleItemDrawFns handler, twice when it is flagged for both depths.
 */
void DrawParticleNode(SceneView *view, Actor *node, s32 unused) {
    Vec corners[8];
    ParticleEmitter *item;
    s32 i;

    BuildNodeViewCorners(view, node, corners);
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        for (i = 0; i < 4; i++) {
            item = node->particleTasks[i];

            if (item != NULL && (item->header.kind != 0 || item->liveCount != 0)) {
                if (item->header.flags & (PARTICLE_TASK_AT_MIN_Z | PARTICLE_TASK_AT_MAX_Z)) {
                    if (item->header.flags & PARTICLE_TASK_AT_MIN_Z) {
                        g_particleItemDrawFns[item->header.kind](view, node, item);
                    }
                    if (item->header.flags & PARTICLE_TASK_AT_MAX_Z) {
                        g_particleItemDrawFns[item->header.kind](view, node, item);
                    }
                } else {
                    g_particleItemDrawFns[item->header.kind](view, node, item);
                }
            }
        }
    }
}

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
s32 DrawShapeNodeUnculled(SceneView *view, Actor *node, ShapeTable *shapeTable, Mtx44 parentMtx) {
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
                    SetChannelMtxMirrored(RS_MTX_MODEL, view->modelMtx.m, node->flags & ACTOR_FLAG_SCALED);
                    mtxLoaded = TRUE;
                }
                g_nodeItemDrawFns[(node->drawKind << 1) + ((prim->flags >> 3) & 1)](node, prim);
            }
            drawn++;
        }
    }
    return drawn;
}

#pragma inline_max_size(1000)
/**
 * @note Address: 0x801282E4
 * @note Size: 0x284
 *
 * Tests whether the box with the 8 corners `corners` hides the view's
 * focus node: returns 0 when part of the eye-to-focus segment lies inside
 * the box, -1 otherwise. The box is out when none of its first 6 corners
 * is on the eye side of the focus plane; otherwise the segment is clipped
 * against each face's plane in turn and the box is out as soon as the
 * segment lies wholly outside one. `focusActive` is not read.
 *
 * The second clip, meant to move the segment's start, tests the start's
 * side twice and never runs.
 */
s32 ClipFocusSegmentToBox(Vec *corners, s32 focusActive, SceneViewFocus *focus) {
    Vec start;
    Vec end;
    Vec normal;
    s32 i;

    AddVec(&end, &focus->dir, &focus->eye);
    start.x = focus->eye.x;
    start.y = focus->eye.y;
    start.z = focus->eye.z;
    for (i = 0; i < 6; i++) {
        if (focus->plane.d + DotVec(&corners[i], &focus->plane.normal) >= 0.0f) {
            break;
        }
    }
    if (i >= 6) {
        return -1;
    }

    for (i = 0; i < 6; i++) {
        Vec *p0 = &corners[g_boxFaceCorners[i][0]];
        f32 d;
        f32 startDot;
        f32 endDot;
        BOOL startIn;
        BOOL endIn;
        f32 t;

        ComputeTriangleNormal(&normal, &corners[g_boxFaceCorners[i][2]], &corners[g_boxFaceCorners[i][1]], p0);
        d = -DotVec(&normal, p0);
        startDot = DotVec(&start, &normal);
        startIn = d + startDot >= 0.0f;
        endDot = DotVec(&end, &normal);
        endIn = d + endDot >= 0.0f;
        if (!startIn && !endIn) {
            break;
        }
        t = (d + startDot) / (startDot - endDot);
        if (startIn && !endIn) {
            LerpVec3(&end, &start, &end, t);
        }
        if (!startIn && startIn) {
            LerpVec3(&start, &start, &end, 1.0f - t);
        }
    }
    if (i >= 6) {
        return 0;
    }
    return -1;
}
#pragma inline_max_size reset
