#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DepthSortedDrawList.h"
#include "game/DrawDepthSortedDraws.h"
#include "game/Nop_800AAB18.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/sweep_data/fn_800AAB1C.h"

typedef void (*TypedDrawFn)(SceneView *view, CollisionNode *node, void *item);
typedef void (*CallbackDrawFn)(SceneView *view, CollisionNode *node);
typedef void (*ExtraDrawFn)(void *extra, void *item, u32 drawHandle);
typedef void (*HandleDrawFn)(CollisionNode *node, void *item, u32 drawHandle);
typedef void (*ItemDrawFn)(CollisionNode *node, void *item);

/* Per-kind draw handlers; the last three are indexed by
 * (render kind * 2 + item flag bit 3). */
extern TypedDrawFn lbl_8024FC50[];
extern ExtraDrawFn lbl_8029BDB0[];
extern HandleDrawFn lbl_8024FCA0[];
extern ItemDrawFn lbl_8024FBD0[];

void fn_8012A190(void *outMtx, CollisionNode *node);

/**
 * @note Address: 0x8012DD44
 * @note Size: 0x264
 *
 * Draws a depth-sorted draw tree back to front (farther subtree, this
 * draw, nearer subtree), loading each node's matrix only when it changes.
 *
 * NonMatching: retail adds the two halves of each handler-table index in
 * the opposite operand order (5 instructions).
 */
void DrawDepthSortedDraws(SceneView *view, DepthSortedDraw *draw) {
    CollisionNode *node;

    if (draw->farther != NULL) {
        DrawDepthSortedDraws(view, draw->farther);
    }
    node = draw->owner;
    switch (node->treeState) {
    case 5:
        view->lastDrawnNode = node;
        lbl_8024FC50[((DrawItemHeader *) draw->item)->kind](view, draw->owner, draw->item);
        break;
    case 10:
        if (draw->item != NULL) {
            view->lastDrawnNode = node;
            ((CallbackDrawFn) draw->item)(view, draw->owner);
        }
        break;
    case 4: {
        u8 *extra = ((Actor *) node)->extraData;

        if (view->lastDrawnNode != node) {
            view->lastDrawnNode = node;
            if (*(u32 *) extra & 0x01000000) {
                fn_8012A190(view->modelMtx.m, draw->owner);
                SetRenderOption(RENDER_OPTION_CULL_MODE, 1);
            } else {
                BuildNodeLocalToWorldMtx(view->modelMtx.m, draw->owner);
            }
            SetChannelMtx(0, view->modelMtx.m);
        }
        if (draw->drawHandle != 0) {
            lbl_8029BDB0[(draw->owner->unk18[3] & 0x3F) * 2 + ((((DrawItemHeader *) draw->item)->kind >> 3) & 1)](
                *(void **) (extra + 0xD0), draw->item, draw->drawHandle);
        } else if (!(((DrawItemHeader *) draw->item)->kind & 8)) {
            fn_800AAB1C(draw->owner, draw->item);
        } else {
            Nop_800AAB18(draw->owner, draw->item);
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
        if (node->flags & 0x04000000) {
            lbl_8024FCA0[(node->unk18[3] & 0x3F) * 2 + ((((DrawItemHeader *) draw->item)->kind >> 3) & 1)](
                node, draw->item, draw->drawHandle);
        } else {
            lbl_8024FBD0[(node->unk18[3] & 0x3F) * 2 + ((((DrawItemHeader *) draw->item)->kind >> 3) & 1)](node,
                                                                                                       draw->item);
        }
        break;
    }
    if (draw->nearer != NULL) {
        DrawDepthSortedDraws(view, draw->nearer);
    }
}
