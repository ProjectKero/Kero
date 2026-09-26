#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorManager.h"
#include "game/BuildAndFlushRenderSlotChildren.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ClassifyNodeWorldAabbCorners.h"
#include "game/DrawRenderTree.h"
#include "game/MtxRowConcat.h"
#include "game/QueueActorMarkerNode.h"
#include "game/SetChannelMtx.h"
#include "game/fn_80051F3C.h"
#include "game/fn_80062174.h"
#include "game/fn_80128750.h"
#include "game/fn_800A7970.h"
#include "game/fn_80128990.h"
#include "game/fn_80128E40.h"
#include "game/fn_80129364.h"
#include "game/fn_80129A10.h"

/**
 * @note Address: 0x800AC024
 * @note Size: 0x184
 *
 * Draws the nodes DrawRenderTree deferred (the list starting at `node`,
 * linked through resultNext).
 */
void DrawDeferredNodes(ActorManager *mgr, CollisionNode *node) {
    s32 state;

    do {
        u32 flags = node->flags;

        if (!(flags & 0x40000000)) {
            switch (state = node->treeState) {
            case 3:
            case 12:
                if (state == 12) {
                    u8 kind = node->unk17;

                    if (kind == 0x1C) {
                        BuildAndFlushRenderSlotChildren(mgr->primaryWidget, node, mgr->shapeTable, 0);
                        break;
                    }
                    if (kind == 0x1F && (node->unk18[3] & 0x3F) == 9U) {
                        fn_80062174(mgr->primaryWidget, node, mgr->shapeTable);
                        break;
                    }
                }
                {
                    s32 drawn;

                    if (flags & 0x04000000) {
                        drawn = fn_80128E40(mgr->primaryWidget, node, mgr->shapeTable, NULL);
                    } else {
                        drawn = fn_80129A10(mgr->primaryWidget, node, mgr->shapeTable, NULL);
                    }
                    if (drawn > 0 && (node->flags & 0x20000)) {
                        QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                    }
                }
                break;
            case 4:
                if (fn_80129364(mgr->primaryWidget, node, node->unk17 == 6) > 0 && (node->flags & 0x20000)) {
                    QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                }
                break;
            case 5:
                fn_80128750(mgr->primaryWidget, node, 0);
                break;
            case 10:
                fn_80051F3C(mgr->primaryWidget, node);
                break;
            }
        }
        node = node->resultNext;
    } while (node != NULL);
}

/**
 * @note Address: 0x800AC1A8
 * @note Size: 0x598
 *
 * Draws `parent`'s child chain with `parentMtx`, descending into visible
 * branch nodes with their matrices concatenated onto it. MWCC inlines the
 * recursion three levels deep.
 */
void DrawTransformedSubtree(ActorManager *mgr, CollisionNode *parent, AlignedMtx44 *parentMtx) {
    AlignedMtx44 mtx = *parentMtx;
    CollisionNode *node;

    for (node = parent->child; node != NULL; node = node->next) {
        if (node->flags & 0x40000040) {
            continue;
        }
        switch (node->treeState) {
        case 3:
        case 12:
            if (!(node->flags & 0xC0)) {
                if (!(node->flags & 0x04000000)) {
                    fn_80129A10(mgr->primaryWidget, node, mgr->shapeTable, mtx.m);
                } else {
                    fn_80128E40(mgr->primaryWidget, node, mgr->shapeTable, mtx.m);
                }
            }
            break;
        case 2:
            if (!(node->flags & 0xC0) && node->child != NULL &&
                ClassifyNodeWorldAabbCorners(mgr->primaryWidget, node, 6, mgr->primaryWidget->planes) != -1) {
                AlignedMtx44 childMtx;

                fn_801402A8(&childMtx, &mgr->primaryWidget->viewMtx, &mtx);
                DrawTransformedSubtree(mgr, node, &childMtx);
            }
            break;
        }
    }
}

/* Queues a type-5 node on the manager's deferred list. */
static inline void DeferNode(ActorManager *mgr, CollisionNode *node) {
    if (!(node->flags & 0x40)) {
        node->resultNext = mgr->deferredNodes;
        mgr->deferredNodes = node;
    }
}

/**
 * @note Address: 0x800AC740
 * @note Size: 0x330
 *
 * Draws the node tree starting at the sibling chain `node`, dispatching on
 * each node's tree state: branches are culled against the view planes
 * (the root never is), type-9 branches draw through
 * DrawTransformedSubtree, and type-5 nodes flagged 0x40000 are deferred.
 */
void DrawRenderTree(ActorManager *mgr, CollisionNode *node) {
    s32 state;

    do {
        if (!(node->flags & 0x40000000)) {
            switch (state = node->treeState) {
            case 1:
            case 8:
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 2:
                if (!(node->flags & 0x20000040) && node->child != NULL &&
                    (mgr->poolNodeListHead == node ||
                     ClassifyNodeWorldAabbCorners(mgr->primaryWidget, node, 6, mgr->primaryWidget->planes) != -1)) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 9:
                if (!(node->flags & 0x20000040) && node->child != NULL &&
                    (mgr->poolNodeListHead == node ||
                     ClassifyNodeWorldAabbCorners(mgr->primaryWidget, node, 6, mgr->primaryWidget->planes) != -1)) {
                    DrawTransformedSubtree(mgr, node, &mgr->primaryWidget->viewMtx);
                }
                break;
            case 3:
            case 12:
                if (!(node->flags & 0xC0)) {
                    if (state == 12) {
                        u8 kind = node->unk17;

                        if (kind == 0x1C) {
                            BuildAndFlushRenderSlotChildren(mgr->primaryWidget, node, mgr->shapeTable, 0);
                            goto drawn_special;
                        }
                        if ((kind == 0x1F || kind == 0x42) && (node->unk18[3] & 0x3F) == 9U) {
                            fn_80062174(mgr->primaryWidget, node, mgr->shapeTable);
                            goto drawn_special;
                        }
                    }
                    {
                        s32 drawn;

                        if (node->flags & 0x04000000) {
                            drawn = fn_80128E40(mgr->primaryWidget, node, mgr->shapeTable, NULL);
                        } else {
                            drawn = fn_80129A10(mgr->primaryWidget, node, mgr->shapeTable, NULL);
                        }
                        if (drawn > 0 && (node->flags & 0x20000)) {
                            QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                        }
                    }
                drawn_special:;
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 7:
                if (!(node->flags & 0x40)) {
                    ActorManagerWidget *view = mgr->primaryWidget;

                    BuildNodeLocalToWorldMtx(view->viewMtx.m, node);
                    SetChannelMtx(0, view->viewMtx.m);
                    fn_800A7970(((Actor *) node)->extraData, view);
                }
                break;
            case 4:
                if (!(node->flags & 0x40)) {
                    if (fn_80129364(mgr->primaryWidget, node,
                                    node->unk17 == 6 || node->unk17 == 0xE || node->unk17 == 0xF) > 0 &&
                        (node->flags & 0x20000)) {
                        QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                    }
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 5:
                if (!(node->flags & 0x40)) {
                    if (node->flags & 0x40000) {
                        DeferNode(mgr, node);
                    } else {
                        fn_80128990(mgr->primaryWidget, node, 0);
                    }
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 10:
                if (!(node->flags & 0x40)) {
                    fn_80051F3C(mgr->primaryWidget, node);
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            }
        }
        node = node->next;
    } while (node != NULL);
}
