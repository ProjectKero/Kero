#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Scene.h"
#include "game/ScanMaxActorHeight.h"
#include <string.h>
#include "game/CopySceneSlotView.h"
#include "game/fn_800ABE98.h"
#include "game/Actor.h"
#include "game/fn_800ABF1C.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActivateSceneView.h"
#include "game/AllocRenderSlotFromKey.h"
#include "game/SwitchAnimChannel.h"
#include <dolphin/mtx.h>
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
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/PsVec.h"
#include "game/RunPerPlayerTypeDispatchLoop.h"
#include "game/TickChampionSceneFrame.h"
#include "game/UpdateActorEventRecords.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80022718.h"
#include "game/fn_800A6118.h"
#include "game/fn_800A61D8.h"
#include "game/fn_800CBD58.h"
#include "game/fn_8012C874.h"
#include "game/PoolNodeList.h"
#include "game/DetachFlaggedSceneNodes.h"
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/AllocNextZeroedTableEntry.h"
#include "game/fn_80134D70.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/fn_800AD458.h"
#include "game/fn_8013AFCC.h"
#include "game/AllocAndInitAabbObject.h"
#include "game/fn_800B2058.h"
#include "game/ResolveCourseHandle.h"
#include "game/fn_800A9A04.h"
#include "game/fn_800A9E1C.h"
#include "game/fn_8013A4D4.h"
#include "game/fn_8013B0A4.h"
#include <game/GameHeap.h>
#include "game/RenderEngine.h"
#include "game/SetVec3Fields.h"
#include "game/fn_800638D4.h"
#include "game/fn_800B9B20.h"
#include "game/fn_8012A53C.h"
#include "game/fn_8012DC34.h"
#include "game/ZeroSubObjectField4.h"
#include "game/fn_80135088.h"
#include "game/fn_80136408.h"
#include "game/fn_8013AFD4.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ReleaseAllPoolNodesInArray.h"
#include "game/ResetIndexedArraySlot.h"
#include "game/GameHeap.h"
#include "game/AllocCounted1068ByteArray.h"
#include "game/AllocCounted128ByteArray.h"
#include "game/AllocCounted48ByteArray.h"
#include "game/AllocCounted64ByteArray.h"
#include "game/AllocCountedArray.h"
#include "game/AllocCountedWordArray.h"
#include "game/AllocStreamBuffer.h"
#include "game/AllocTaskManager.h"
#include "game/SetTexBindingCacheBase.h"
#include "game/SetTexCacheBase.h"
#include "game/SetPoolNodeListHead.h"
#include "game/SetPoolNodeReleaseHook.h"
#include "game/fn_8012C524.h"
#include "game/fn_800AE208.h"
#include "game/PoolNodeReleaseHook.h"
#include "game/fn_8012D754.h"
#include "game/fn_8013B24C.h"


/**
 * @note Address: 0x800ABE0C
 * @note Size: 0x4C
 * @note Match: 88.95% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Walks the
 * linked list at `g_scene->field0x18` (each node's own +4 is
 * "next", terminated by NULL), taking the running max of each node's
 * own `+0x3C + +0x24` sum against a starting floor (`3.4028235e+38f`),
 * then folds in one more sample from `g_scene->poolNodeListHead`'s
 * own +0x24 field (see include/game/Scene.h). Real per-field
 * semantics (a Y-extent/height bound, going by the "sum with a local
 * offset, take the max" shape) not independently confirmed.
 *
 * Residual: an extra `cror eq,lt,eq` this compile emits before each of
 * the 2 `<=` branches that retail's own `ble` doesn't need, growing the
 * function by 8 bytes. No C-level rewrite of the 2 comparisons found
 * that removes it.
 */
f32 ScanMaxActorHeight(void) {
    void *node = g_scene->field0x18;
    f32 maxVal = 3.4028235e+38f;
    void *treeRoot;

    while (node != NULL) {
        f32 v = M2C_FIELD(node, f32 *, 0x3C) + M2C_FIELD(node, f32 *, 0x24);

        if (maxVal <= v) {
            maxVal = v;
        }
        node = M2C_FIELD(node, void **, 4);
    }

    treeRoot = g_scene->poolNodeListHead;
    {
        f32 v = M2C_FIELD(treeRoot, f32 *, 0x24);

        if (maxVal <= v) {
            maxVal = v;
        }
    }
    return maxVal;
}

extern void fn_800BEB8C(void *a, void *b); /* still fully unclaimed - real
                                              * 2-arg signature confirmed via
                                              * this caller's own disasm. */

/**
 * @note Address: 0x800ABE58
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Copies one player slot's per-scene widget sub-struct
 * (`pool + slot*0x3A0 + 0x70`, the same 0x3A0-byte-stride, 4-slot layout
 * game/InitScene.c's own top comment establishes) from `srcSlot`
 * into `destSlot`.
 */
void CopySceneSlotView(void *pool, s32 destSlot, s32 srcSlot) {
    memcpy((u8 *) pool + destSlot * 0x3A0 + 0x70, (u8 *) pool + srcSlot * 0x3A0 + 0x70, 0x3A0);
}

/**
 * @note Address: 0x800ABE98
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is `g_scene` (a pool of the same 0x3A0-byte-stride, 4-slot
 * widget layout this file's own CopySceneSlotView uses). `a`'s
 * own +0xc field caches a "current widget" pointer; this function
 * conditionally refreshes it. If `a->0xc`'s own +0x2f2 halfword is
 * 0xFFFF, or that value doesn't match `(b->renderSlotBits & 0xF) << 6`
 * (a bit-rearrangement of `b`'s own `renderSlotBits` halfword,
 * re-derived directly from the real `rlwinm` bit-rotate/mask via
 * ground-truth disasm), does nothing (returns the CURRENT `a->0xc`
 * unchanged). Otherwise, if `d`
 * is nonzero, calls fn_800BEB8C(a, a->0xc) (still fully unclaimed)
 * first; either way, refreshes `a->0xc` to `a + c*0x3A0 + 0x70` (the
 * `c`th slot's own widget sub-struct) and returns it. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002C040.c)
 * discards the return value - widened the pre-existing header's stale
 * `void` signature to `void*` since retail's own body always loads
 * a->0xc into r3 right before returning. Real struct/field names past
 * the confirmed Actor field unconfirmed - kept as raw offsets.
 */
void *fn_800ABE98(void *a, s32 b, s32 c, s32 d) {
    u8 *aB = (u8 *) a;
    u8 *cur = *(void **) (aB + 0xc);
    Actor *actor = (Actor *) b;

    if (*(u16 *) (cur + 0x2f2) != 0xFFFF &&
        *(u16 *) (cur + 0x2f2) == (u16) ((actor->renderSlotBits >> 6) & 0x3FF)) {
        if (d != 0) {
            fn_800BEB8C(aB + c * 0x3A0 + 0x70, cur);
        }

        *(void **) (aB + 0xc) = aB + c * 0x3A0 + 0x70;
    }

    return *(void **) (aB + 0xc);
}

/* Still fully unclaimed - real signature inferred from this file's own
 * call site (2 args: an entry pointer and g_scene's own
 * activeView field). */
extern void fn_800BEB8C(void *entry, void *activeView);

/**
 * @note Address: 0x800ABF1C
 * @note Size: 0x70
 * @note Match: 66.79% (fuzzy)
 *
 * Same pool-record indexing as game/ActivateSceneView.c (`entry = a + c*0x3A0`).
 * Extracts a 10-bit field from `b`'s own +0x1a u16 value
 * (`(value >> 6) & 0x3FF`, confirmed via ground-truth disasm) and
 * stores it into `entry`'s own +0x362 u16 field. If `d` is 0, calls
 * ForwardToFn800CD028() (its own real callers elsewhere are confirmed
 * 0-arg; `entry` survives as a genuine leftover/dead value in r3 at
 * this specific call site, not modeled as a real argument, matching
 * this project's own established convention for this exact function -
 * see game/ActorInitValueSecondHopTargets.c's own top comment).
 * Otherwise calls the still-unclaimed fn_800BEB8C(entry+0x70,
 * g_scene->activeView). Always finishes by storing
 * `entry+0x70` into `a`'s own +0xc field. Was previously unclaimed;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_8002C040.c's
 * OpForwardGlobalThreeValues2). Real struct/field names unconfirmed -
 * kept as raw offsets.
 */
void fn_800ABF1C(void *a, s32 b, s32 c, s32 d) {
    u8 *base = (u8 *) a;
    u8 *entry = base + c * 0x3A0;
    u16 value = *(u16 *) ((u8 *) b + 0x1a);

    *(u16 *) (entry + 0x362) = (u16) ((value >> 6) & 0x3FF);

    if (d == 0) {
        ForwardToFn800CD028();
    } else {
        fn_800BEB8C(entry + 0x70, g_scene->activeView);
    }

    *(void **) (base + 0xc) = entry + 0x70;
}

/**
 * @note Address: 0x800ABF8C
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Resets Scene widget slot `index` (the 0x3A0-byte widgets[] array
 * at +0x70): sets the widget's +0x2F2 u16 to 0xFFFF, calls
 * ForwardToFn800CD028 (removes the active song-bank sound listener), then
 * points `activeView` (+0xC) at that widget and returns it.
 */
SceneView *ActivateSceneView(Scene *scene, s32 index) {
    scene->views[index].field0x2F2 = 0xFFFF;
    ForwardToFn800CD028();
    return scene->activeView = &scene->views[index];
}

/**
 * @note Address: 0x800ABFE0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Forwards its own 2nd/3rd arguments (`b`, `c`) to AllocRenderSlotFromKey(b,
 * c) (game/AllocRenderSlotFromKey.c, part of the separate
 * 0x800B1E40-0x800B7B3C cluster), and on a non-NULL result calls
 * SwitchAnimChannel(result, 0) - the same finishing call used by
 * game/InitRenderSlotFromTemplate.c/SetTargetIdAndFlag.c. Own 1st argument is
 * dead (never read). Real struct/field names unconfirmed.
 */
void *fn_800ABFE0(void *unused, char **msfPath, char *name) {
    void *result = AllocRenderSlotFromKey(msfPath, name);

    if (result != NULL) {
        SwitchAnimChannel(result, 0);
    }
    return result;
}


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
    if (g_resolvedCourseHandle.fogEndZ > 0.0f) {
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


/**
 * @note Address: 0x800ACD78
 * @note Size: 0x3CC
 *
 * Draws the scene through its active view. If the scene has a focus node
 * whose box is not fully outside the view, first points the view's focus
 * data at the box centre: direction from the eye, the eye itself, the
 * reverse direction, and the offset of a plane facing the eye just past the
 * centre.
 */
void DrawChampionSceneFrame(Scene *scene) {
    SceneView *view = scene->activeView;
    CollisionNode *node;

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    if (scene->focusNode != NULL) {
        Vec corners[8];
        Mtx44 scratch;

        BuildNodeWorldAabbCorners(corners, scene->focusNode, scratch);
        if (fn_8012C874(&corners[0].x, 6, view->planes) != -1) {
            Vec centre;
            Vec dir;
            f32 planeOffset;
            s32 i;

            centre.x = 0.0f;
            centre.y = 0.0f;
            centre.z = 0.0f;
            for (i = 0; i < 8; i++) {
                AddVecInPlace(&centre, &corners[i]);
            }
            ScaleVec(&centre, &centre, 0.125f);
            SubVec(&dir, &centre, &view->camera.eye);
            view->focusDir.x = dir.x;
            view->focusDir.y = dir.y;
            view->focusDir.z = dir.z;
            view->focusEye.x = view->camera.eye.x;
            view->focusEye.y = view->camera.eye.y;
            view->focusEye.z = view->camera.eye.z;
            view->focusActive = 1;
            fn_80140E6C(&dir);
            planeOffset = 0.1f;
            view->focusNormal.x = -dir.x;
            view->focusNormal.y = -dir.y;
            view->focusNormal.z = -dir.z;
            ScaleAddVec(&centre, &dir, planeOffset, &centre);
            view->focusPlaneD = DotVec(&dir, &centre);
        }
    }
    fn_800A61D8(scene->spawnRecordTable, scene->activeView);
    scene->activeView->drawStream = scene->streamBuffer;
    ClearStreamBuffer(scene->streamBuffer);
    ZeroField0x50AndReturn((s32) scene->slotDescriptorBlock);
    scene->deferredNodes = NULL;
    SetRenderOption(RENDER_OPTION_0x8B, scene->field0x08);
    if (scene->trackedObj != NULL) {
        fn_8013A5B8(scene->activeView, scene->trackedObj);
    }
    if (g_resolvedCourseHandle.fogEndZ > 0.0f) {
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
}

/**
 * @note Address: 0x800AD144
 * @note Size: 0x80
 *
 * Advances the scene by one frame of `dt`: event records, the sound
 * listener, the node tree's tick handlers, the views and the spawn records.
 */
void TickChampionSceneFrame(Scene *scene, f32 dt) {
    scene->frameDt = dt;
    scene->elapsedTime += dt;
    scene->focusNode = NULL;
    if (scene->eventRecords != NULL) {
        UpdateActorEventRecords(scene->eventRecords);
    }
    fn_800CBD58(scene);
    if (scene->poolNodeListHead != NULL) {
        fn_80022718(scene, scene->poolNodeListHead);
    }
    RunPerPlayerTypeDispatchLoop(scene);
    fn_800A6118(scene->spawnRecordTable, scene->frameDt);
}

/**
 * @note Address: 0x800AD1C4
 * @note Size: 0x294
 *
 * Walks the sibling chain `node` and the enabled branches below it, moving
 * each type-3 node flagged 0x800 onto the scene's field0x14 list and each
 * flagged 0x8 onto its field0x18 list. MWCC inlines the recursion three
 * levels deep.
 */
void DetachFlaggedSceneNodes(Scene *scene, CollisionNode *node) {
    do {
        switch (node->treeState) {
        case 2:
            if (!(node->flags & 0x20000000) && node->child != NULL) {
                DetachFlaggedSceneNodes(scene, node->child);
            }
            break;
        case 3:
            if (node->flags & 0x800) {
                CollisionNode *next = node->next;

                UnlinkPoolNode(node);
                node->next = scene->field0x14;
                scene->field0x14 = node;
                node = next;
                continue;
            }
            if (node->flags & 8) {
                CollisionNode *next = node->next;

                UnlinkPoolNode(node);
                node->next = scene->field0x18;
                scene->field0x18 = node;
                node = next;
                continue;
            }
            break;
        }
        node = node->next;
    } while (node != NULL);
}


/**
 * @note Address: 0x800AD458
 * @note Size: 0x284
 * @note Match: 99.84% (fuzzy)
 *
 * Loads a state's scene from `path` (a g_stateAssetTable entry):
 * 1) Clears the scene's spawn queues and resolves the course data into
 *    g_resolvedCourseHandle (ResolveCourseHandle).
 * 2) Copies each active theme record into a new spawnRecordTable entry,
 *    marking the copy with flag 0x8000.
 * 3) Sets up the tracked object's label slots (fn_8013B0A4/fn_8013A4D4)
 *    and flags it with whether there are any.
 * 4) Fires the course's start event (field50) if it has one, then
 *    `onLoaded`.
 * 5) With `mergeStaticNodes`, folds every static (tree state 3) root
 *    node into one shared AABB collision object stored in field0x1C,
 *    releasing all but the first node; otherwise clears field0x1C.
 * 6) Detaches flagged nodes, then resets the active view's fog-style
 *    parameters from the course data and invalidates the GX caches.
 *
 * NonMatching: the fn_8012D48C call builds 0xFFFFFF in r4 instead of r5
 * (a register tiebreak, 5 instructions). The trackedObj fn_8013B0A4
 * call's 128.0f/-8.0f/-32.0f/pi-4 literals now reference their real
 * pooled constants (lbl_8029ED04/08/0C/10, confirmed via
 * tools/elfutil.py dolval; no magic-double neighbor) - fuzzy % stays
 * flat since the metric doesn't score relocation targets, but the
 * anonymous-vs-named gap is closed.
 */
extern const f32 lbl_8029ED04; /* 128.0f */
extern const f32 lbl_8029ED08; /* -8.0f */
extern const f32 lbl_8029ED0C; /* -32.0f */
extern const f32 lbl_8029ED10; /* pi/4 */

void fn_800AD458(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void)) {
    s32 i;
    void *nextNode;
    void *node;
    void *owner;

    scene->spawnQueueAHead = NULL;
    scene->spawnQueueBHead = NULL;
    scene->field0x18 = NULL;
    scene->field0x14 = 0;
    ResolveCourseHandle(scene, path);

    for (i = 0; i < 3; i++) {
        if (g_resolvedCourseHandle.themeRecords[i].active != 0) {
            CourseThemeRecord *copy = AllocNextZeroedTableEntry((s32) scene->spawnRecordTable);

            if (copy != NULL) {
                *copy = g_resolvedCourseHandle.themeRecords[i];
                copy->flags |= 0x8000;
            }
        }
    }
    scene->field0x08 = g_resolvedCourseHandle.field6C;

    if (scene->trackedObj != NULL) {
        fn_8013B0A4(scene->trackedObj, 6, 8, lbl_8029ED04, lbl_8029ED04, lbl_8029ED08,
                    lbl_8029ED0C, lbl_8029ED10);

        for (i = 0; i < 5 && i < g_resolvedCourseHandle.slotCount; i++) {
            fn_8013A4D4(scene->trackedObj, (s32) scene->field0x50, i,
                        g_resolvedCourseHandle.slotIds[i]);
        }
        fn_8013AFCC(scene->trackedObj, g_resolvedCourseHandle.slotCount != 0);
    }

    if (g_resolvedCourseHandle.field50 >= 0) {
        fn_80134D70((s32) scene->eventRecords, g_resolvedCourseHandle.field50, NULL, 0);
    }

    if (onLoaded != NULL) {
        onLoaded();
    }

    if (mergeStaticNodes) {
        owner = NULL;
        node = M2C_FIELD(scene->poolNodeListHead, void **, 8);

        while (node != NULL) {
            nextNode = M2C_FIELD(node, void **, 4);

            if (M2C_FIELD(node, u8 *, 0x16) == 3 && !(M2C_FIELD(node, u32 *, 0x10) & 0x20000000)) {
                if (owner == NULL) {
                    owner = AllocAndInitAabbObject();
                    M2C_FIELD(node, void **, 0x74) = owner;
                    M2C_FIELD(owner, s32 *, 0x2D8) = (s32) scene->shapeTable;
                    M2C_FIELD(node, u32 *, 0x10) |= 0x80000000;
                    M2C_FIELD(node, u8 *, 0x16) = 7;
                    fn_800A9E1C(owner, node);
                } else {
                    fn_800A9E1C(owner, node);
                    ReleasePoolNode(scene->actorPool, node);
                }
            }
            node = nextNode;
        }
        if (owner != NULL) {
            fn_800A9A04(owner);
        }
        scene->field0x1C = owner;
    } else {
        scene->field0x1C = NULL;
    }

    if (scene->poolNodeListHead != NULL) {
        DetachFlaggedSceneNodes(scene, scene->poolNodeListHead);
    }
    fn_800B2058(scene->actorPool);
    fn_8012D48C(scene->activeView, 0, 0xFFFFFF, g_resolvedCourseHandle.field148,
                g_resolvedCourseHandle.field14C);
    SetupActorFogCurveParams(scene->activeView);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

/* The (0,0,0) look target and (0,1,0) up vector a reset view is aimed
 * with; retail copies them to the stack before SetSceneCameraLookAt. */
extern Vec lbl_8014C9D0;
extern Vec lbl_8014C9DC;


/* Real signatures unconfirmed for most of these - each one's arg count/types
 * are derived directly from this function's own call sites (freshly-loaded
 * registers right before each `bl`, not leftover values from a prior call's
 * return), same convention as every other first-time-decompile file in this
 * project. */


/**
 * @note Address: 0x800AD6DC
 * @note Size: 0x21C
 * @note Match: 74.34% (fuzzy)
 *
 * Called `fn_800AD6DC(g_scene)` from every top-level game state's
 * own exit routine (LevelStateExit.c, LevelState.c, PicwickState.c,
 * ShopState.c, ScorecardState.c, BottleCapState.c, EndingState.c,
 * HolePreviewState.c, SoundTestState.c) - a shared "reset the actor
 * manager back to a clean baseline" teardown step, hence the descriptive
 * name (real retail name unconfirmed).
 *
 * No-ops if `scene` is NULL. Otherwise:
 * 1. Calls `ForwardToFn800CD028(scene)`.
 * 2. Releases `scene`'s own +0x24 and +0x20 sub-objects via
 *    `fn_800638D4` (each only if non-NULL), then zeroes both fields.
 * 3. Releases a batch of further owned sub-objects by field, each via its
 *    own dedicated releaser: +0x48 (MaybeReleaseAllPoolNodesInArray),
 *    +0x50/+0x4C/+0x54/+0x58/+0x44/+0x60/+0x64 (fn_8012D744/fn_8012A53C/
 *    fn_8012DC34/ZeroSubObjectField4/fn_80135088/ResetRenderSlotLookupTable/
 *    MaybeResetIndexedArraySlot respectively), then unconditionally
 *    `fn_80136408()`, then +0x40 via `fn_8013AFD4` (only if non-NULL),
 *    then unconditionally `fn_800B9B20()`.
 * 4. Frees +0x68 and +0x6C via `GameHeapFree` (each only if non-NULL,
 *    then nulled - the standard "GameHeapFree(ptr); ptr = 0;" idiom from
 *    include/game/GameHeap.h).
 * 5. Re-initializes an embedded ~0x3A0-byte sub-struct at
 *    `scene+0x70`: clears 4 standalone flag/state bytes at +0x360/
 *    +0x700/+0xAA0/+0xE40, re-links `scene->0xC` to point at
 *    itself (`scene+0x70`) as a self-referencing list head, zeroes
 *    +0x8/+0x28, memsets the whole `scene+0x70` sub-struct to 0,
 *    then rebuilds it as a default full-viewport render/UI widget: sizes
 *    it from `GetViewportRect`'s width/height (both raw and scaled
 *    by `0.5f`) via `fn_8012D4A0`, sets a default color
 *    (0x00FFFFFF, i.e. opaque white) via `fn_8012D48C`, resets a Vec3 via
 *    `fn_8012D284`, sets another Vec3 field to
 *    `(0.0f, 0.0f, -5.0f)` via `fn_8012D274`
 *    (the same generic Vec3 setter as game/SetVec3Fields.c), resets a
 *    third sub-field via `SetupActorFogCurveParams`, then calls `SetSceneCameraLookAt` with the
 *    real shared global constants `lbl_8014C9D0` ((0,1,0) "up" Vec) and
 *    `lbl_8014C9DC` (zero Vec), passed by value - confirmed via
 *    ground-truth disasm, not locally-constructed literals - then
 *    `fn_8012D1A0(sub, sub+0x90)` and finally `fn_800BDA6C(sub)`.
 *
 * Real struct field names/types are unconfirmed throughout - every
 * offset is a raw cast, same convention as every other first-time
 * decompile in this project.
 *
 * CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified
 * false (128 real raw_bytes_match diffs against a freshly-built retail
 * ground-truth object, our size 536 bytes vs retail's real 540). Found
 * and fixed 2 real bugs while re-investigating (closing to 71 diffs, see
 * this file's own git history / configure.py comment for details);
 * remaining gap is a register-choice/instruction-order residual in the
 * memset/reset block, not chased further this pass.
 */
void MaybeResetScene(void *scene) {
    if (scene != NULL) {
        Scene *base = (Scene *) scene;
        SceneView *sub;
        f32 rect[6];

        ForwardToFn800CD028();

        if (base->spawnQueueAHead != NULL) {
            fn_800638D4(base->spawnQueueAHead);
        }
        if (base->spawnQueueBHead != NULL) {
            fn_800638D4(base->spawnQueueBHead);
        }
        base->spawnQueueBHead = NULL;
        base->spawnQueueAHead = NULL;

        MaybeReleaseAllPoolNodesInArray(base->actorPool);
        fn_8012D744((s32 *) base->field0x50);
        fn_8012A53C((s32) base->shapeTable);
        fn_8012DC34((s32) base->field0x54);
        ZeroSubObjectField4((s32) base->spawnRecordTable);
        fn_80135088((s32) base->eventRecords);
        ResetRenderSlotLookupTable(base->renderSlotLookupTable);
        MaybeResetIndexedArraySlot(base->slotDescriptorBlock);
        fn_80136408();

        if (base->trackedObj != NULL) {
            fn_8013AFD4(base->trackedObj);
        }
        fn_800B9B20();

        if (base->field0x68 != NULL) {
            GameHeapFree(base->field0x68);
            base->field0x68 = NULL;
        }
        if (base->field0x6C != NULL) {
            GameHeapFree(base->field0x6C);
            base->field0x6C = NULL;
        }

        *(s8 *) ((u8 *) &base->views[0] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[1] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[2] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[3] + 0x2F0) = 0;
        base->activeView = &base->views[0];
        base->field0x08 = 0;
        base->focusNode = NULL;

        sub = base->activeView;
        memset(sub, 0, 0x3A0);

        GetViewportRect(rect);
        fn_8012D4A0(sub, (s32) rect[2], (s32) rect[3],
            (s32) (rect[2] * 0.5f), (s32) (rect[3] * 0.5f), 0.87266463f);
        fn_8012D48C(sub, 0, 0x00FFFFFF, 0.01f, 1000.0f);
        fn_8012D284(sub);
        fn_8012D274((f32 *) sub, 0.0f, 0.0f, -5.0f);
        SetupActorFogCurveParams(sub);
        {
            /* Retail copies both constant vectors to the stack first. */
            Vec vC = lbl_8014C9D0;
            Vec vD = lbl_8014C9DC;

            SetSceneCameraLookAt(&sub->camera, &sub->camera.eye, &vC, &vD);
        }
        BuildCameraViewMtx(&sub->camera, sub->viewMtx);
        fn_800BDA6C(sub);
    }
}

/* This function's own struct/field names are unconfirmed throughout, same
 * convention as game/MaybeResetScene.c (the g_scene teardown
 * counterpart this function's own alloc/setup pairs with 1:1 - see the
 * field-by-field cross-reference in this function's own comment below). */


/* Real signature confirmed via this function's own call site: `*poolPtr =
 * wordArrayPtr` - links the 0x400-slot/0x80-byte-stride actor pool
 * (allocated as MaybeAllocCounted128ByteArray(0x400) a few lines below,
 * the same object game/ActorTree.c pulls slots from and
 * game/ReleaseAllPoolNodesInArray.c bulk-releases) to a companion 0x200-
 * entry word array by storing the word array's own pointer into the
 * pool's own +0 field - previously undocumented (that field's role was
 * unconfirmed in game/AllocCounted128ByteArray.c's own comment). Already
 * independently landed byte-exact, see game/sweep/sweep_8012C524.c. */

/* Allocates a `count*0xC4+0x14`-byte object: a 0x14-byte header (count at
 * +0, `count*4` at +8, a pointer to a 2nd sub-array at +0x10 computed as
 * `this+count*0x24+0x14`) followed by 2 back-to-back sub-arrays sharing
 * one allocation - a `count`-element, 0x24-byte-stride array right after
 * the header, then a `count`-element, 0xA0-byte-stride array at the
 * pointer stored in +0x10 (0xC4 == 0x24+0xA0, confirmed by the total-size
 * formula). Stored at g_scene+0x50 below; its release counterpart
 * (already independently landed, see game/sweep/sweep_8012D744.c) only
 * clears its own +4/+0xC fields back to 0, never frees the backing
 * buffer itself - a reset-in-place, not a teardown. Real struct/field
 * names/purpose of the 2 sub-arrays unconfirmed. */

/* Allocates a `count*4+0x58`-byte object and stamps it with a fixed set
 * of small constant fields (+0/+1/+2 = 2/2/1, +4/+5/+6 = 4/2/3, +8 (s16)
 * = -1, +0xD/+0xE/+0xF = 0/0/1, +0x10/+0x11/+0x12 = 1/1/1, +0x40 = -1,
 * +0x44 = 0x30, +0x46 = 1, +0x47 = 0x85) plus a self-pointer at +0x48
 * and `count` itself at +0x54 - a per-slot descriptor/config block, not
 * a plain counted array. The `+8 == -1` (s16) field matches
 * game/ResetIndexedArraySlot.c's own MaybeResetIndexedArraySlot, which
 * resets that same object's +8 back to -1 and +0x50 to 0, and frees an
 * IndexedElementArray (game/GetIndexedElementPtr.c's struct family) held
 * at its own +0x4C if present - that array isn't allocated here (still
 * NULL from the initial memset until first use), matching
 * MaybeResetIndexedArraySlot's job of being able to reset an
 * already-in-use slot back to this same freshly-allocated baseline.
 * Stored at g_scene+0x64 below. Real struct/field names/meaning
 * of the small constants unconfirmed. */


/* Real, confirmed shared (0,0,0)/(0,1,0) constants - see
 * game/MaybeResetScene.c's own comment for the ground-truth-disasm
 * confirmation (this function's own SetSceneCameraLookAt call site is
 * byte-identical to that one, just operating on a freshly allocated
 * `sub` instead of a reset one). */

/* 4 more real f32 globals, only referenced by this function's own
 * fn_8013B24C call - now confirmed via game/fn_8013B24C.c's own body
 * as that function's real c/d/e/f/g default params (TrackedObj's own
 * paramC/D/E/F/G fields, game/TrackedObj.h) - individual values not
 * independently read from the DOL this pass, just declared with the
 * correct type/register-load shape. */

/* Real signature/purpose unconfirmed - only ever referenced here by its
 * address (never called), to register as a callback via
 * SetPoolNodeReleaseHook below. */

/**
 * @note Address: 0x800AD8F8
 * @note Size: 0x26C
 * @note Match: 78.38% (fuzzy)
 *
 * The scene's own constructor - sole caller is game/MainLoop.c
 * (`g_scene = fn_800AD8F8()`), and its every step is the exact
 * allocating counterpart of game/MaybeResetScene.c's own
 * releasing steps (confirmed field-by-field, both functions built from
 * the same ground-truth disasm read):
 *
 *   field   alloc (here)                          release (MaybeResetScene)
 *   +0x44   MaybeAllocCounted1068ByteArray(4)      fn_80135088
 *   +0x48   MaybeAllocCounted128ByteArray(0x400)   MaybeReleaseAllPoolNodesInArray
 *           (the actor pool itself - AllocActor/AllocActorSlot pull
 *           slots from this exact array, confirmed via its own +0x48
 *           extern in game/ActorTree.c)
 *   +0x4C   MaybeAllocCountedWordArray(0x200)      fn_8012A53C
 *   +0x50   fn_8012D754(0x200)                     fn_8012D744
 *   +0x54   AllocCounted64ByteArray(0x200)    fn_8012DC34
 *   +0x58   MaybeAllocCountedArray(0x40)           ZeroSubObjectField4
 *   +0x5C   AllocStreamBuffer()                (no release counterpart found)
 *   +0x60   MaybeAllocCounted48ByteArray(0x80)     ResetRenderSlotLookupTable
 *   +0x64   fn_800AE208(0x40)                      MaybeResetIndexedArraySlot
 *
 * Also calls MaybeAllocTaskManager(0x50) (result not stored in
 * g_scene - it owns its own global state), links the pool array
 * to its companion word array via fn_8012C524(pool, words) (see that
 * extern's own comment - previously-undocumented role of the pool's own
 * +0 field), registers PoolNodeReleaseHook as the shared pool-node release hook
 * and `g_scene+0x10` as the shared pool-node list head (the same
 * 2 globals game/PoolNodeList.c/ReleasePoolNode.c read), and forwards
 * the +0x50/+0x54 array pointers into the message-channel globals via
 * SetTexBindingCacheBase/116C.
 *
 * Finally builds a default full-viewport render/UI widget sub-struct at
 * `g_scene+0x70` (identical call sequence to
 * MaybeResetScene's own tail section - see that file's comment
 * for the full breakdown) and copies it verbatim 3 more times, to
 * `+0x410`/`+0x7B0`/`+0xB50` (each 0x3A0 bytes further, filling the
 * whole 0xEF0-byte allocation exactly: 0x70 header + 4*0x3A0 = 0xEF0) -
 * almost certainly one such widget per player slot in this 4-player
 * game (see game/GameSystem.c's own `ClearPadSlotFlags`'s 4-iteration
 * loop for the same "4 of something" shape elsewhere in this project).
 *
 * NonMatching: was 85/174 instructions differing (elfutil.py diff_symbol).
 * Every call/global/field-offset present and in the right order (confirmed
 * via the field-by-field cross-reference above and by matching
 * MaybeResetScene's own already-validated tail section
 * instruction-for-instruction). Two named residuals:
 *
 * 1. REGISTER TIE-BREAK (`am`/`sub` swap r30<->r31) - FIXED 2026-09-05.
 *    Declaring `sub` before `am` (zero other changes) flips MWCC's saved-
 *    register assignment to match retail exactly (`am`->r30, `sub`->r31) -
 *    the standard "declaration order controls register assignment"
 *    lever. Closed 85->49/174 instructions, verified via raw_bytes_match
 *    (92->62 raw diffs, all of the register-swap class gone).
 *
 * 2. -O4 INSTRUCTION SCHEDULING (remaining 49/174) - attempted, not closed.
 *    Retail hoists the ENTIRE SetSceneCameraLookAt Vec-by-value argument setup (load
 *    lbl_8014C9D0/lbl_8014C9DC's 6 words, stage them at r1+0x8..0x1c) to
 *    run immediately after `sub` is computed (right after `*(am+0xC) =
 *    am+0x70`), BEFORE the `memset(sub, 0, 0x3A0)` and
 *    `GetViewportRect(rect)` calls that textually precede it in this
 *    source and in the real SetSceneCameraLookAt call's own position - a genuine
 *    cross-call global list-scheduling hoist (the staged stack slots don't
 *    alias anything memset/GetViewportRect touch, so the scheduler is
 *    free to move the independent loads/stores earlier, without moving the
 *    actual `bl SetSceneCameraLookAt` call itself). Two classes of attempt, neither
 *    reproduced it:
 *    - Manual: introducing local `Vec` temps (`zero = lbl_8014C9D0; up =
 *      lbl_8014C9DC;`) assigned right after computing `sub` (mirroring the
 *      textual-earlier hint) added a real extra by-value copy instead of
 *      hoisting the existing one - regressed to 97/172 (664 vs retail's
 *      620 bytes). The same temps assigned immediately before the
 *      SetSceneCameraLookAt call (no textual move) compiled byte-identical to the
 *      bare-global form - confirms MWCC ties this specific load-and-stage
 *      sequence to the call site itself here, not to source position of a
 *      plain assignment statement. (Sibling MaybeResetScene.c hit
 *      the same family of issue from the opposite direction: hoisting its
 *      own zero/up locals to function-top made things worse, and
 *      scoping them back down to right-before-use is what fixed THAT
 *      function - scoping later, not earlier, was the right lever there.)
 *    - decomp-permuter (single-function base.c, ~23,700 iterations across
 *      2 runs, 12-20 threads): the only candidates scoring below the 3535
 *      base (2400, 2520, 2975, 3390, 3400, 3405, 3530) all worked by
 *      relocating the actual `SetSceneCameraLookAt(...)` CALL STATEMENT itself
 *      earlier in the function (in the 2400/2520 cases, even before `sub`
 *      is assigned - reading it uninitialized) rather than just the
 *      independent load/stage sequence - a real call-order/UB change the
 *      permuter's difflib-based scorer can't distinguish from a legitimate
 *      reorder (it charges a moved statement a flat "reorder" cost
 *      regardless of what it dragged along), not a real fix. Rejected all
 *      of them - this file's own call order was independently confirmed
 *      correct via ground-truth disasm (see field-by-field table above).
 *    Genuine -O4 cross-call scheduling gap, not a source-shape bug -
 *    left as the accepted residual, same class as
 *    MaybeResetScene.c's own un-chased tail-section gap.
 */
Scene *InitScene(void) {
    SceneView *sub;
    Scene *am = (Scene *) GameHeapAlloc(0xEF0);
    f32 rect[6];

    if (am != NULL) {
        memset(am, 0, 0xEF0);

        am->actorPool = MaybeAllocCounted128ByteArray(0x400);
        am->shapeTable = (void *) MaybeAllocCountedWordArray(0x200);
        am->field0x50 = fn_8012D754(0x200);
        am->spawnRecordTable = MaybeAllocCountedArray(0x40);
        am->field0x54 = (void *) AllocCounted64ByteArray(0x200);
        am->streamBuffer = AllocStreamBuffer();
        am->eventRecords = (ActorEventRecord *) MaybeAllocCounted1068ByteArray(4);
        am->renderSlotLookupTable = (void *) MaybeAllocCounted48ByteArray(0x80);
        am->slotDescriptorBlock = fn_800AE208(0x40);
        MaybeAllocTaskManager(0x50);

        am->trackedObj = fn_8013B24C(6, 8, 128.0f, 128.0f, -16.0f, -32.0f, 0.7853982f);

        fn_8012C524((s32 *) am->actorPool, (s32) am->shapeTable);

        SetPoolNodeReleaseHook((s32) PoolNodeReleaseHook);
        SetPoolNodeListHead((s32) &am->poolNodeListHead);
        SetTexBindingCacheBase(am->field0x50);
        SetTexCacheBase(am->field0x54);

        memset(&am->views[0], 0, 0x3A0);
        am->activeView = &am->views[0];
        sub = am->activeView;
        memset(sub, 0, 0x3A0);

        GetViewportRect(rect);
        fn_8012D4A0(sub, (s32) rect[2], (s32) rect[3],
            (s32) (rect[2] * 0.5f), (s32) (rect[3] * 0.5f), 0.87266463f);
        fn_8012D48C(sub, 0, 0x00FFFFFF, 0.01f, 1000.0f);
        fn_8012D284(sub);
        fn_8012D274((f32 *) sub, 0.0f, 0.0f, -5.0f);
        SetupActorFogCurveParams(sub);
        {
            /* Retail copies both constant vectors to the stack first. */
            Vec vC = lbl_8014C9D0;
            Vec vD = lbl_8014C9DC;

            SetSceneCameraLookAt(&sub->camera, &sub->camera.eye, &vC, &vD);
        }
        BuildCameraViewMtx(&sub->camera, sub->viewMtx);
        fn_800BDA6C(sub);

        memcpy(&am->views[1], &am->views[0], 0x3A0);
        memcpy(&am->views[2], &am->views[0], 0x3A0);
        memcpy(&am->views[3], &am->views[0], 0x3A0);
    }

    return am;
}
