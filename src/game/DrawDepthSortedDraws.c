#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/DepthSortedDrawList.h"
#include "game/RenderSlotExtraData.h"
#include "game/DrawDepthSortedDraws.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"

typedef void (*CallbackDrawFn)(SceneView *view, Actor *node);

/* Bit 3 of a draw item's kind picks the second function of each pair in the draw tables. */
static inline s32 DrawItemKindBit3(u8 kind) {
    return (kind >> 3) & 1;
}

/**
 * @note Address: 0x8012DD44
 * @note Size: 0x264
 * @note Match: 100.00% (fuzzy)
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
        g_particleItemDrawFns[((DrawItemHeader *) draw->item)->kind](view, draw->owner, draw->item);
        break;
    case ACTOR_TYPE_CALLBACK_DRAW:
        if (draw->item != NULL) {
            view->lastDrawnNode = node;
            ((CallbackDrawFn) draw->item)(view, draw->owner);
        }
        break;
    case ACTOR_TYPE_RENDER_SLOT: {
        RenderSlotExtraData *extra = ((Actor *) node)->extraData;

        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            if (extra->flags & RENDER_SLOT_MIRRORED) {
                BuildNodeMirroredLocalToWorldMtx(view->modelMtx.m, draw->owner);
                SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
            } else {
                BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            }
            SetChannelMtx(0, view->modelMtx.m);
        }
        if (draw->vertices != NULL) {
            g_extraDrawFns[draw->owner->drawKind * 2 + DrawItemKindBit3(((DrawItemHeader *) draw->item)->kind)](
                extra->link, draw->item, draw->vertices);
        } else if (!(((DrawItemHeader *) draw->item)->kind & 8)) {
            DrawShapePrimitive(draw->owner, draw->item);
        } else {
            DrawShapePrimitiveFlagged(draw->owner, draw->item);
        }
        if (extra->flags & RENDER_SLOT_MIRRORED) {
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
        }
        break;
    }
    case ACTOR_TYPE_CODED:
    default:
        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            SetChannelMtx(0, view->modelMtx.m);
        }
        node = draw->owner;
        if (node->flags & ACTOR_FLAG_ANIM_BLEND) {
            g_nodeHandleDrawFns[node->drawKind * 2 + DrawItemKindBit3(((DrawItemHeader *) draw->item)->kind)](
                node, draw->item, draw->vertices);
        } else {
            g_nodeItemDrawFns[node->drawKind * 2 + DrawItemKindBit3(((DrawItemHeader *) draw->item)->kind)](node,
                                                                                                       draw->item);
        }
        break;
    }
    if (draw->nearer != NULL) {
        DrawDepthSortedDraws(view, draw->nearer);
    }
}
