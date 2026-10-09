#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/DepthSortedDrawList.h"
#include "game/RenderSlotExtraData.h"
#include "game/DrawDepthSortedDraws.h"
#include "game/DrawShapePrimitiveFlagged.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVertices.h"

typedef void (*CallbackDrawFn)(SceneView *view, Actor *node);

/**
 * @note Address: 0x8012DD44
 * @note Size: 0x264
 *
 * Draws a depth-sorted draw tree back to front (farther subtree, this
 * draw, nearer subtree), loading each node's matrix only when it changes.
 *
 * Each handler table is indexed by the owner's draw kind and bit 3 of the
 * item kind's low byte.
 *
 * NonMatching: register numbering only.
 */
void DrawDepthSortedDraws(SceneView *view, DepthSortedDraw *draw) {
    Actor *node;

    if (draw->farther != NULL) {
        DrawDepthSortedDraws(view, draw->farther);
    }
    node = draw->owner;
    switch (node->treeState) {
    case 5:
        view->lastDrawnNode = node;
        g_particleItemDrawFns[((DrawItemHeader *) draw->item)->kind](view, draw->owner, draw->item);
        break;
    case 10:
        if (draw->item != NULL) {
            view->lastDrawnNode = node;
            ((CallbackDrawFn) draw->item)(view, draw->owner);
        }
        break;
    case 4: {
        RenderSlotExtraData *extra = ((Actor *) node)->extraData;

        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            if (extra->flags & 0x01000000) {
                BuildNodeMirroredLocalToWorldMtx(view->modelMtx.m, draw->owner);
                SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
            } else {
                BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            }
            SetChannelMtx(0, view->modelMtx.m);
        }
        if (draw->vertices != NULL) {
            g_extraDrawFns[draw->owner->drawKind * 2 + ((((u8) ((DrawItemHeader *) draw->item)->kind) >> 3) & 1)](
                extra->link, draw->item, draw->vertices);
        } else if (!(((DrawItemHeader *) draw->item)->kind & 8)) {
            DrawShapePrimitive(draw->owner, draw->item);
        } else {
            DrawShapePrimitiveFlagged(draw->owner, draw->item);
        }
        if (*(u32 *) extra & 0x01000000) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        }
        break;
    }
    case 3:
    default:
        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            SetChannelMtx(0, view->modelMtx.m);
        }
        node = draw->owner;
        if (node->flags & ACTOR_FLAG_MORPH) {
            g_nodeHandleDrawFns[node->drawKind * 2 + ((((u8) ((DrawItemHeader *) draw->item)->kind) >> 3) & 1)](
                node, draw->item, draw->vertices);
        } else {
            g_nodeItemDrawFns[node->drawKind * 2 + ((((u8) ((DrawItemHeader *) draw->item)->kind) >> 3) & 1)](node,
                                                                                                       draw->item);
        }
        break;
    }
    if (draw->nearer != NULL) {
        DrawDepthSortedDraws(view, draw->nearer);
    }
}
