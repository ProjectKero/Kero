#include <string.h>
#include "doom/z_zone.h"
#include "game/DepthSortedDrawList.h"
#include <dolphin/types.h>
#include <stddef.h>
#include "game/Actor.h"
#include "game/ModelNodeDraw.h"
#include "game/ModelExtraData.h"
#include "game/DrawShapePrimitive.h"
#include "game/ParticleHeader.h"
#include "game/ShapeRecord.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include <dolphin/gx/GXEnum.h>

/**
 * @note Address: 0x8012E504
 * @note Size: 0x44
 *
 * Allocates an empty list, or returns NULL when out of memory.
 */
DepthSortedDrawList *AllocDepthSortedDrawList(void) {
    DepthSortedDrawList *list;

    list = Z_Malloc(sizeof(DepthSortedDrawList));
    if (list != NULL) {
        memset(list, 0, sizeof(DepthSortedDrawList));
    }
    return list;
}

/**
 * @note Address: 0x8012E4DC
 * @note Size: 0x28
 *
 * Empties the list.
 */
void ClearDepthSortedDrawList(DepthSortedDrawList *list) {
    memset(list, 0, sizeof(DepthSortedDrawList));
}

/**
 * @note Address: 0x8012E0F8
 * @note Size: 0x3E4
 *
 * Inserts `draw` into the binary tree under `root`: at or below a node's
 * depth it goes on the nearer side, otherwise on the farther side.
 */
void InsertDepthSortedDraw(DepthSortedDraw *root, DepthSortedDraw *draw) {
    if (draw->depth <= root->depth) {
        if (root->nearer == NULL) {
            root->nearer = draw;
        } else {
            InsertDepthSortedDraw(root->nearer, draw);
        }
    } else {
        if (root->farther == NULL) {
            root->farther = draw;
        } else {
            InsertDepthSortedDraw(root->farther, draw);
        }
    }
}

/**
 * @note Address: 0x8012E088
 * @note Size: 0x70
 *
 * AddDepthSortedDrawDepthFirst with no vertex buffer.
 */
void AddDepthSortedDrawNoVertices(DepthSortedDrawList *list, f32 depth, Actor *owner, void *item) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = NULL;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012E018
 * @note Size: 0x70
 *
 * Appends a draw to `list`'s entry array and links it into the depth tree.
 *
 * Identical to AddDepthSortedDrawDepthFirst; the game keeps the copies as separate functions.
 */
void AddDepthSortedDraw(DepthSortedDrawList *list, Actor *owner, void *item, void *vertices, f32 depth) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = vertices;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012DFA8
 * @note Size: 0x70
 *
 * AddDepthSortedDraw with the depth passed first.
 */
void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, Actor *owner, void *item, void *vertices) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = vertices;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

typedef void (*CallbackDrawFn)(SceneView *view, Actor *node);

/* The item of a particle node's draw: one of its tasks. */
static inline ParticleHeader *DrawTask(DepthSortedDraw *draw) {
    return draw->item;
}

/* The item of a model or shape node's draw: one of its primitives. */
static inline ShapePrimitive *DrawPrimitive(DepthSortedDraw *draw) {
    return draw->item;
}

/* SHAPE_PRIMITIVE_ALT_HANDLER picks the second function of each pair in the draw tables. */
static inline s32 AltHandlerBit(u8 flags) {
    return (flags >> 3) & 1;
}

/**
 * @note Address: 0x8012DD44
 * @note Size: 0x264
 *
 * Draws a depth-sorted draw tree back to front (farther subtree, this
 * draw, nearer subtree), loading each node's matrix only when it changes.
 *
 * Each handler table is indexed by the owner's draw kind and bit 3 of the
 * item kind's low byte.
 */
void DrawDepthSortedDraws(SceneView *view, DepthSortedDraw *draw) {
    Actor *node;

    if (draw->farther != NULL) {
        DrawDepthSortedDraws(view, draw->farther);
    }
    node = draw->owner;
    switch (node->type) {
    case ACTOR_TYPE_PARTICLE:
        view->lastDrawnNode = node;
        g_particleItemDrawFns[DrawTask(draw)->kind](view, draw->owner, draw->item);
        break;
    case ACTOR_TYPE_CALLBACK_DRAW:
        if (draw->item != NULL) {
            view->lastDrawnNode = node;
            ((CallbackDrawFn) draw->item)(view, draw->owner);
        }
        break;
    case ACTOR_TYPE_MODEL: {
        ModelExtraData *extra = node->extraData;

        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            if (extra->flags & MODEL_MIRRORED) {
                BuildNodeMirroredLocalToWorldMtx(view->modelMtx.m, draw->owner);
                SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_FRONT);
            } else {
                BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            }
            SetChannelMtx(RS_MTX_MODEL, view->modelMtx.m);
        }
        if (draw->vertices != NULL) {
            g_extraDrawFns[draw->owner->drawKind * 2 + AltHandlerBit(DrawPrimitive(draw)->flags)](
                extra->link, draw->item, draw->vertices);
        } else if (!(DrawPrimitive(draw)->flags & SHAPE_PRIMITIVE_ALT_HANDLER)) {
            DrawShapePrimitive(draw->owner, draw->item);
        } else {
            DrawShapePrimitiveFlagged(draw->owner, draw->item);
        }
        if (extra->flags & MODEL_MIRRORED) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_BACK);
        }
        break;
    }
    case ACTOR_TYPE_SHAPE:
    default:
        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            SetChannelMtx(RS_MTX_MODEL, view->modelMtx.m);
        }
        node = draw->owner;
        if (node->flags & ACTOR_FLAG_ANIM_BLEND) {
            g_nodeHandleDrawFns[node->drawKind * 2 + AltHandlerBit(DrawPrimitive(draw)->flags)](node, draw->item, draw->vertices);
        } else {
            g_nodeItemDrawFns[node->drawKind * 2 + AltHandlerBit(DrawPrimitive(draw)->flags)](node, draw->item);
        }
        break;
    }
    if (draw->nearer != NULL) {
        DrawDepthSortedDraws(view, draw->nearer);
    }
}

/**
 * @note Address: 0x8012DD0C
 * @note Size: 0x38
 *
 * Draws `list` into `view` unless it is empty, starting with no model
 * matrix loaded.
 */
void DrawDepthSortedDrawList(SceneView *view, DepthSortedDrawList *list) {
    if (list->root != NULL) {
        view->lastDrawnNode = NULL;
        DrawDepthSortedDraws(view, list->root);
    }
}
