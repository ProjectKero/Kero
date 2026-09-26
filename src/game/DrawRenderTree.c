#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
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
#include "game/ClearStreamBuffer.h"
#include "game/MaybeFlushActorMarkerQueue.h"
#include "game/RenderPipelineState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SceneViewHelpers.h"
#include "game/SetWindingFlipped.h"
#include "game/ZeroField0x50AndReturn.h"
#include "game/fn_80063760.h"
#include "game/fn_8012DD0C.h"
#include "game/fn_8013A5B8.h"
#include "game/BuildReflectionMtx.h"
#include "game/SceneCamera.h"

extern f32 lbl_8029ECE4;

/**
 * @note Address: 0x800AC024
 * @note Size: 0x184
 *
 * Draws the nodes DrawRenderTree deferred (the list starting at `node`,
 * linked through resultNext).
 */
void DrawDeferredNodes(Scene *mgr, CollisionNode *node) {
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
                        BuildAndFlushRenderSlotChildren(mgr->activeView, node, mgr->shapeTable, 0);
                        break;
                    }
                    if (kind == 0x1F && (node->unk18[3] & 0x3F) == 9U) {
                        fn_80062174(mgr->activeView, node, mgr->shapeTable);
                        break;
                    }
                }
                {
                    s32 drawn;

                    if (flags & 0x04000000) {
                        drawn = fn_80128E40(mgr->activeView, node, mgr->shapeTable, NULL);
                    } else {
                        drawn = fn_80129A10(mgr->activeView, node, mgr->shapeTable, NULL);
                    }
                    if (drawn > 0 && (node->flags & 0x20000)) {
                        QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                    }
                }
                break;
            case 4:
                if (fn_80129364(mgr->activeView, node, node->unk17 == 6) > 0 && (node->flags & 0x20000)) {
                    QueueActorMarkerNode(mgr->slotDescriptorBlock, node);
                }
                break;
            case 5:
                fn_80128750(mgr->activeView, node, 0);
                break;
            case 10:
                fn_80051F3C(mgr->activeView, node);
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
void DrawTransformedSubtree(Scene *mgr, CollisionNode *parent, AlignedMtx44 *parentMtx) {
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
                    fn_80129A10(mgr->activeView, node, mgr->shapeTable, mtx.m);
                } else {
                    fn_80128E40(mgr->activeView, node, mgr->shapeTable, mtx.m);
                }
            }
            break;
        case 2:
            if (!(node->flags & 0xC0) && node->child != NULL &&
                ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1) {
                AlignedMtx44 childMtx;

                fn_801402A8(&childMtx, &mgr->activeView->modelMtx, &mtx);
                DrawTransformedSubtree(mgr, node, &childMtx);
            }
            break;
        }
    }
}

/* Queues a type-5 node on the manager's deferred list. */
static inline void DeferNode(Scene *mgr, CollisionNode *node) {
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
void DrawRenderTree(Scene *mgr, CollisionNode *node) {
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
                     ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1)) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 9:
                if (!(node->flags & 0x20000040) && node->child != NULL &&
                    (mgr->poolNodeListHead == node ||
                     ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1)) {
                    DrawTransformedSubtree(mgr, node, &mgr->activeView->modelMtx);
                }
                break;
            case 3:
            case 12:
                if (!(node->flags & 0xC0)) {
                    if (state == 12) {
                        u8 kind = node->unk17;

                        if (kind == 0x1C) {
                            BuildAndFlushRenderSlotChildren(mgr->activeView, node, mgr->shapeTable, 0);
                            goto drawn_special;
                        }
                        if ((kind == 0x1F || kind == 0x42) && (node->unk18[3] & 0x3F) == 9U) {
                            fn_80062174(mgr->activeView, node, mgr->shapeTable);
                            goto drawn_special;
                        }
                    }
                    {
                        s32 drawn;

                        if (node->flags & 0x04000000) {
                            drawn = fn_80128E40(mgr->activeView, node, mgr->shapeTable, NULL);
                        } else {
                            drawn = fn_80129A10(mgr->activeView, node, mgr->shapeTable, NULL);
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
                    SceneView *view = mgr->activeView;

                    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
                    SetChannelMtx(0, view->modelMtx.m);
                    fn_800A7970(((Actor *) node)->extraData, view);
                }
                break;
            case 4:
                if (!(node->flags & 0x40)) {
                    if (fn_80129364(mgr->activeView, node,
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
                        fn_80128990(mgr->activeView, node, 0);
                    }
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case 10:
                if (!(node->flags & 0x40)) {
                    fn_80051F3C(mgr->activeView, node);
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

/**
 * @note Address: 0x800ACA70
 * @note Size: 0x308
 *
 * Draws the scene as reflected in `plane`: loads the projection, rebuilds
 * the view matrix with the reflection applied and flips the winding, draws
 * the node tree, both sprite lists, the marker queue, the draw stream and
 * the deferred nodes, then restores the view's camera.
 */
void DrawReflectedSceneFrame(Scene *scene, f32 *plane) {
    SceneView *view = scene->activeView;
    AlignedMtx44 reflect;
    SceneCamera savedCamera;
    CollisionNode *node;

    SetChannelMtx(2, view->projMtx);
    BuildReflectionMtx(&reflect, plane);
    savedCamera = view->camera;
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    fn_801402A8(view->viewMtx, &reflect, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    SetWindingFlipped(1);
    scene->activeView->drawStream = scene->streamBuffer;
    ClearStreamBuffer(scene->streamBuffer);
    ZeroField0x50AndReturn((s32) scene->slotDescriptorBlock);
    scene->deferredNodes = NULL;
    SetRenderOption(RENDER_OPTION_0x8B, scene->field0x08);
    if (scene->trackedObj != NULL) {
        fn_8013A5B8(scene->activeView, scene->trackedObj);
    }
    if (g_resolvedCourseHandle.fogEndZ > lbl_8029ECE4) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1U);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, *(u32 *) &g_resolvedCourseHandle.fogStartZ);
        SetRenderOption(RENDER_OPTION_FOG_END_Z, *(u32 *) &g_resolvedCourseHandle.fogEndZ);
        SetRenderOption(RENDER_OPTION_FOG_COLOR, g_resolvedCourseHandle.fogColor);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2U);
    } else {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
    }
    if (scene->poolNodeListHead != NULL) {
        DrawRenderTree(scene, scene->poolNodeListHead);
    }
    node = scene->spawnQueueAHead;
    if (node != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (node->treeState == 3 && !(node->flags & 0xC0)) {
                fn_80063760(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
            }
            node = node->next;
        } while (node != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }
    MaybeFlushActorMarkerQueue(scene->slotDescriptorBlock);
    fn_8012DD0C(scene->activeView, scene->streamBuffer);
    node = scene->spawnQueueBHead;
    if (node != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (node->treeState == 3 && !(node->flags & 0xC0)) {
                fn_80063760(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
            }
            node = node->next;
        } while (node != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }
    if (scene->deferredNodes != NULL) {
        DrawDeferredNodes(scene, scene->deferredNodes);
    }
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
    SetWindingFlipped(0);
    view->camera = savedCamera;
}
