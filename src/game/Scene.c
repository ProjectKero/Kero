#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GetSkyDomePosition.h"
#include <string.h>
#include "game/Actor.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorTreeOps.h"
#include "game/ShapeSkinning.h"
#include <dolphin/mtx.h>
#include "game/BuildAndFlushActorChildren.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/ClassifyAabbCorners.h"
#include "game/MtxRowConcat.h"
#include "game/RenderPipeline.h"
#include "game/QueueCallbackNodeDraw.h"
#include "game/BillboardNumberActor.h"
#include "game/AnimBlendState.h"
#include "game/Octree.h"
#include "game/ClearDepthSortedDrawList.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SceneViewCameras.h"
#include "game/DrawTimedShapeNode.h"
#include "game/DrawDepthSortedDrawList.h"
#include "game/SkyDome.h"
#include "game/CameraMatrices.h"
#include "game/SceneCamera.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/PsVec.h"
#include "game/KeroVM.h"
#include "game/Vec3Math.h"
#include "game/ActorTrails.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/ResolveCourseHandle.h"
#include "doom/z_zone.h"
#include "game/RenderEngine.h"
#include "game/FreeCodedActorExtraDataResources.h"
#include "game/ResourceSlotTable.h"
#include "game/ResetShapeTable.h"
#include "game/ParticleTasks.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ReleaseAllPoolNodesInArray.h"
#include "game/AllocActorPool.h"
#include "game/AllocRenderSlotKeyTable.h"
#include "game/AllocShapeTable.h"
#include "game/AllocDepthSortedDrawList.h"
#include "game/TaskManager.h"
#include "game/SetPoolNodeListHead.h"
#include "game/SetPoolNodeReleaseHook.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"
#include "game/CopySceneViewCamera.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/MathConstants.h"
#include <float.h>

/* Queues a type-5 node on the manager's deferred list. */
static inline void DeferNode(Scene *mgr, Actor *node) {
    if (!(node->flags & ACTOR_FLAG_HIDDEN)) {
        node->listNext = mgr->deferredNodes;
        mgr->deferredNodes = node;
    }
}

/* Draws a type-3/12 shape node: type-12 nodes of a few subtypes draw as
 * a flushed child batch or a billboard, the rest as a (blended) shape,
 * queueing a marker for flagged nodes that drew something. */
static inline void DrawShapeTreeNode(Scene *mgr, Actor *node, s32 state) {
    s32 drawn;

    if (state == 12) {
        u8 kind = node->subtype;

        if (kind == 0x1C) {
            BuildAndFlushActorChildren(mgr->activeView, node, mgr->shapeTable, NULL);
            return;
        }
        if ((kind == 0x1F || kind == 0x42) && node->drawKind == 9) {
            DrawBillboardNode(mgr->activeView, node, mgr->shapeTable);
            return;
        }
    }

    if (node->flags & ACTOR_FLAG_ANIM_BLEND) {
        drawn = DrawAnimBlendShapeNode(mgr->activeView, node, mgr->shapeTable, NULL);
    } else {
        drawn = DrawShapeNode(mgr->activeView, node, mgr->shapeTable, NULL);
    }
    if (drawn > 0 && (node->flags & ACTOR_FLAG_MARKER)) {
        QueueActorMarkerNode(mgr->markerQueue, node);
    }
}

/* A reset view looks at the origin with +Y up. */

static void InitSceneView(SceneView *view);

/* This function's own struct/field names are unconfirmed throughout, same
 * convention as ResetScene (the g_scene teardown
 * counterpart this function's own alloc/setup pairs with 1:1 - see the
 * field-by-field cross-reference in this function's own comment below). */


/* The signature confirmed via this function's own call site: `*poolPtr =
 * wordArrayPtr` - links the 0x400-slot/0x80-byte-stride actor pool
 * (allocated as AllocActorPool(0x400) a few lines below,
 * the same object ActorTree pulls slots from and
 * game/ReleaseAllPoolNodesInArray.c bulk-releases) to a companion 0x200-
 * entry word array by storing the word array's own pointer into the
 * pool's own +0 field - previously undocumented (that field's role was
 * unconfirmed in game/AllocActorPool.c's own comment). Already
 * independently landed byte-exact, see SetActorPoolShapeTable (game/SetActorPoolShapeTable.c). */

/* Allocates a `count*0xC4+0x14`-byte object: a 0x14-byte header (count at
 * +0, `count*4` at +8, a pointer to a 2nd sub-array at +0x10 computed as
 * `this+count*0x24+0x14`) followed by 2 back-to-back sub-arrays sharing
 * one allocation - a `count`-element, 0x24-byte-stride array right after
 * the header, then a `count`-element, 0xA0-byte-stride array at the
 * pointer stored in +0x10 (0xC4 == 0x24+0xA0, confirmed by the total-size
 * formula). Stored at g_scene+0x50 below; its release counterpart
 * (already independently landed, see game/TexBindingCacheAlloc.c) only
 * clears its own +4/+0xC fields back to 0, never frees the backing
 * buffer itself - a reset-in-place, not a teardown. */

/* Allocates a `count*4+0x58`-byte object and stamps it with a fixed set
 * of small constant fields (+0/+1/+2 = 2/2/1, +4/+5/+6 = 4/2/3, +8 (s16)
 * = -1, +0xD/+0xE/+0xF = 0/0/1, +0x10/+0x11/+0x12 = 1/1/1, +0x40 = -1,
 * +0x44 = 0x30, +0x46 = 1, +0x47 = 0x85) plus a self-pointer at +0x48
 * and `count` itself at +0x54 - a per-slot descriptor/config block, not
 * a plain counted array. The `+8 == -1` field matches
 * game/ResetActorMarkerQueue.c's own ResetActorMarkerQueue, which
 * resets that same object's +8 back to -1 and +0x50 to 0, and frees an
 * IndexedElementArray (GetIndexedElementPtr's struct family) held
 * at its own +0x4C if present - that array isn't allocated here (still
 * NULL from the initial memset until first use), matching
 * ResetActorMarkerQueue's job of being able to reset an
 * already-in-use slot back to this same freshly-allocated baseline.
 * Stored at g_scene+0x64 below. */


/* Real, confirmed shared (0,0,0)/(0,1,0) constants - see
 * ResetScene's own comment for the ground-truth-disasm
 * confirmation (this function's own SetSceneCameraLookAt call site is
 * byte-identical to that one, just operating on a freshly allocated
 * `sub` instead of a reset one). */

/* signature/purpose unconfirmed - only ever referenced here by its
 * address (never called), to register as a callback via
 * SetPoolNodeReleaseHook below. */

/**
 * @note Address: 0x800AD8F8
 * @note Size: 0x26C
 * @note Match: 100%
 *
 * The scene's constructor (MainLoop stores the result in g_scene). Each
 * owned table it allocates is the one ResetScene empties:
 *
 *   field   alloc (here)                      release (ResetScene)
 *   +0x44   AllocKeroVM(4)         ResetKeroVM
 *   +0x48   AllocActorPool(0x400)   ReleaseAllPoolNodesInArray
 *   +0x4C   AllocShapeTable(0x200)      ResetShapeTable
 *   +0x50   AllocTexBindingCache(0x200)       ClearTexBindingCache
 *   +0x54   AllocTexObjCache(0x200)           ClearTexObjCache
 *   +0x58   AllocSceneLightTable(0x40)        RemoveAllSceneLights
 *   +0x5C   AllocDepthSortedDrawList()               (none found)
 *   +0x60   AllocRenderSlotKeyTable(0x80)     ResetRenderSlotLookupTable
 *   +0x64   AllocActorMarkerQueue(0x40)       ResetActorMarkerQueue
 *
 * It also allocates the task manager, links the actor pool to the shape
 * table, installs the pool-node release hook and list head, makes the
 * scene's texture bindings and textures current, and sets up view 0 with
 * the default camera (InitSceneView) before copying it to views 1-3.
 */
Scene *InitScene(void) {
    Scene *am = (Scene *) Z_Malloc(sizeof(*am));

    if (am != NULL) {
        memset(am, 0, sizeof(*am));

        am->actorPool = AllocActorPool(0x400);
        am->shapeTable = (void *) AllocShapeTable(0x200);
        am->texBindingCache = AllocTexBindingCache(0x200);
        am->lights = AllocSceneLightTable(0x40);
        am->texObjCache = AllocTexObjCache(0x200);
        am->drawStream = AllocDepthSortedDrawList();
        am->vm = AllocKeroVM(4);
        am->renderSlotLookupTable = (void *) AllocRenderSlotKeyTable(0x80);
        am->markerQueue = AllocActorMarkerQueue(0x40);
        AllocTaskManager(0x50);

        am->skyDome = CreateSkyDome(6, 8, 128.0f, 128.0f, -16.0f, -32.0f, (PI_F / 4.0f));

        SetActorPoolShapeTable(am->actorPool, am->shapeTable);

        SetPoolNodeReleaseHook((PoolNodeReleaseFunc) PoolNodeReleaseHook);
        SetActorPool(&am->poolNodeListHead);
        SetTexBindingCacheBase(am->texBindingCache);
        SetTexObjCache(am->texObjCache);

        memset(&am->views[0], 0, sizeof(am->views[0]));
        am->activeView = &am->views[0];
        InitSceneView(am->activeView);

        memcpy(&am->views[1], &am->views[0], sizeof(am->views[1]));
        memcpy(&am->views[2], &am->views[0], sizeof(am->views[2]));
        memcpy(&am->views[3], &am->views[0], sizeof(am->views[3]));
    }

    return am;
}

/* The signatures unconfirmed for most of these - each one's arg count/types
 * are derived directly from this function's own call sites (freshly-loaded
 * registers right before each `bl`, not leftover values from a prior call's
 * return), same convention as every other first-time-decompile file in this
 * project. */


/**
 * @note Address: 0x800AD6DC
 * @note Size: 0x21C
 * @note Match: 100%
 *
 * Returns `scene` to a clean baseline; every top-level game state's exit
 * routine calls it on g_scene. Frees the queued spawn lists' resources,
 * empties every owned table (actor pool, texture bindings, shapes,
 * textures, spawn records, event records, render-slot lookup, marker
 * queue), frees the level's shape and texture blobs, and resets view 0
 * to the default camera (InitSceneView) as the active view.
 */
void ResetScene(void *scene) {
    if (scene != NULL) {
        Scene *base = (Scene *) scene;

        RemoveSceneSoundListener();

        if (base->spawnQueueAHead != NULL) {
            FreeCodedActorExtraDataResources(base->spawnQueueAHead);
        }
        if (base->spawnQueueBHead != NULL) {
            FreeCodedActorExtraDataResources(base->spawnQueueBHead);
        }
        base->spawnQueueBHead = NULL;
        base->spawnQueueAHead = NULL;

        ReleaseAllPoolNodesInArray(base->actorPool);
        ClearTexBindingCache(base->texBindingCache);
        ResetShapeTable(base->shapeTable);
        ClearTexObjCache(base->texObjCache);
        RemoveAllSceneLights(base->lights);
        ResetKeroVM(base->vm);
        ResetRenderSlotLookupTable(base->renderSlotLookupTable);
        ResetActorMarkerQueue(base->markerQueue);
        ResetTaskManager();

        if (base->skyDome != NULL) {
            ReleaseSkyDome(base->skyDome);
        }
        ResetResourceSlots();

        if (base->field0x68 != NULL) {
            Z_Free(base->field0x68);
            base->field0x68 = NULL;
        }
        if (base->field0x6C != NULL) {
            Z_Free(base->field0x6C);
            base->field0x6C = NULL;
        }

        *(s8 *) ((u8 *) &base->views[0] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[1] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[2] + 0x2F0) = 0;
        *(s8 *) ((u8 *) &base->views[3] + 0x2F0) = 0;
        base->activeView = &base->views[0];
        base->field0x08 = 0;
        base->focusNode = NULL;

        InitSceneView(base->activeView);
    }
}

/**
 * @note Address: 0x800AD458
 * @note Size: 0x284
 * @note Match: 100%
 *
 * Loads a state's scene from `path` (a g_stateAssetTable entry):
 * 1) Clears the scene's spawn queues and resolves the course data into
 *    g_resolvedCourseHandle (ResolveCourseHandle).
 * 2) Adds the course's lights to the scene, enabled.
 * 3) Resets the sky dome, assigns the course's sky textures and shows it
 *    only if there are any.
 * 4) Fires the course's start event (field50) if it has one, then
 *    `onLoaded`.
 * 5) With `mergeStaticNodes`, folds every static (type 3) root node into
 *    the course's octree (`octree`), releasing all but the first node,
 *    which becomes the course-mesh node (type 7); otherwise clears `octree`.
 * 6) Detaches flagged nodes, then resets the active view's fog-style
 *    parameters from the course data and invalidates the GX caches.
 */
void LoadStateScene(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void)) {
    s32 i;
    Actor *nextNode;
    Actor *node;
    OctreeRoot *owner;

    scene->spawnQueueAHead = NULL;
    scene->spawnQueueBHead = NULL;
    scene->field0x18 = NULL;
    scene->field0x14 = 0;
    ResolveCourseHandle(scene, path);

    for (i = 0; i < 3; i++) {
        if (g_resolvedCourseHandle.lights[i].type != 0) {
            SceneLight *light = AddSceneLight(scene->lights);

            if (light != NULL) {
                light->desc = g_resolvedCourseHandle.lights[i];
                light->desc.flags |= SCENE_LIGHT_ENABLED;
            }
        }
    }
    scene->field0x08 = g_resolvedCourseHandle.field6C;

    if (scene->skyDome != NULL) {
        ResetSkyDome(scene->skyDome, 6, 8, 128.0f, 128.0f, -8.0f,
                    -32.0f, (PI_F / 4.0f));

        for (i = 0; i < 5 && i < g_resolvedCourseHandle.slotCount; i++) {
            SetSkyDomeTexture(scene->skyDome, scene->texBindingCache, i,
                        g_resolvedCourseHandle.slotIds[i]);
        }
        SetSkyDomeVisible(scene->skyDome, g_resolvedCourseHandle.slotCount != 0);
    }

    if (g_resolvedCourseHandle.field50 >= 0) {
        StartKeroEvent(scene->vm, g_resolvedCourseHandle.field50, NULL, 0);
    }

    if (onLoaded != NULL) {
        onLoaded();
    }

    if (mergeStaticNodes) {
        owner = NULL;
        node = scene->poolNodeListHead->child;

        while (node != NULL) {
            nextNode = node->next;

            if (node->type == ACTOR_TYPE_CODED && !(node->flags & ACTOR_FLAG_DISABLED)) {
                if (owner == NULL) {
                    owner = AllocOctreeRoot();
                    node->extraData = owner;
                    owner->shapeTable = scene->shapeTable;
                    node->flags |= 0x80000000;
                    node->type = ACTOR_TYPE_COURSE_MESH;
                    AddShapeToOctreeMesh(owner, node);
                } else {
                    AddShapeToOctreeMesh(owner, node);
                    ReleaseActor(scene->actorPool, node);
                }
            }
            node = nextNode;
        }
        if (owner != NULL) {
            BuildOctree(owner);
        }
        scene->octree = owner;
    } else {
        scene->octree = NULL;
    }

    if (scene->poolNodeListHead != NULL) {
        DetachFlaggedSceneNodes(scene, scene->poolNodeListHead);
    }
    RecomputePoolBounds(scene->actorPool);
    SetSceneViewDepthRange(g_resolvedCourseHandle.field148, g_resolvedCourseHandle.field14C, scene->activeView, 0,
                           0xFFFFFF);
    UpdateSceneViewProjection(scene->activeView);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

/* Resets `view` to the default full-screen camera. Defined here, after
 * LoadStateScene, though InitScene and ResetScene above inline it: the
 * definition's position sets where its constants land in this TU's .sdata2
 * pool, and retail's pool has them here. */
static void InitSceneView(SceneView *view) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec target = {0.0f, 0.0f, 0.0f};
    ViewportRect rect;

    memset(view, 0, sizeof(*view));

    GetViewportRect(&rect);
    SetSceneViewViewport(DEG_TO_RAD(50.0f), view, rect.width, rect.height, (rect.width / 2.0f),
                         (rect.height / 2.0f));
    SetSceneViewDepthRange(0.01f, 1000.0f, view, 0, 0x00FFFFFF);
    ResetSceneViewCameraAxes(view);
    SetVecXYZ((f32 *) view, 0.0f, 0.0f, -5.0f);
    UpdateSceneViewProjection(view);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &up);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    ResetSceneViewOrbit(view);
}

/**
 * @note Address: 0x800AD1C4
 * @note Size: 0x294
 * @note Match: 100%
 *
 * Walks the sibling chain `node` and the enabled branches below it, moving
 * each type-3 node flagged 0x800 onto the scene's field0x14 list and each
 * flagged 0x8 onto its field0x18 list. MWCC inlines the recursion three
 * levels deep.
 */
void DetachFlaggedSceneNodes(Scene *scene, Actor *node) {
    do {
        switch (node->type) {
        case ACTOR_TYPE_BRANCH:
            if (!(node->flags & ACTOR_FLAG_DISABLED) && node->child != NULL) {
                DetachFlaggedSceneNodes(scene, node->child);
            }
            break;
        case ACTOR_TYPE_CODED:
            if (node->flags & 0x800) {
                Actor *next = node->next;

                UnpoolActor(node);
                node->next = scene->field0x14;
                scene->field0x14 = node;
                node = next;
                continue;
            }
            if (node->flags & 8) {
                Actor *next = node->next;

                UnpoolActor(node);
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
 * @note Address: 0x800AD144
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Advances the scene by one frame of `dt`: event records, the sound
 * listener, the node tree's tick handlers, the views and the spawn records.
 */
void TickChampionSceneFrame(Scene *scene, f32 dt) {
    scene->frameDt = dt;
    scene->elapsedTime += dt;
    scene->focusNode = NULL;
    if (scene->vm != NULL) {
        RunKeroVM(scene->vm);
    }
    UpdateSceneSoundListener(scene);
    if (scene->poolNodeListHead != NULL) {
        TickCollisionTreeSiblings(scene, scene->poolNodeListHead);
    }
    UpdateSceneViews(scene);
    UpdateSceneLightFades(scene->lights, scene->frameDt);
}

/**
 * @note Address: 0x800ACD78
 * @note Size: 0x3CC
 * @note Match: 100%
 *
 * Draws the scene through its active view. If the scene has a focus node
 * whose box is not fully outside the view, first points the view's focus
 * data at the box centre: direction from the eye, the eye itself, the
 * reverse direction, and the offset of a plane facing the eye just past the
 * centre.
 */
void DrawChampionSceneFrame(Scene *scene) {
    SceneView *view = scene->activeView;
    Actor *node;

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    if (scene->focusNode != NULL) {
        Vec corners[8];
        Mtx44 scratch;

        BuildNodeWorldAabbCorners(corners, scene->focusNode, scratch);
        if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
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
            view->focus.dir.x = dir.x;
            view->focus.dir.y = dir.y;
            view->focus.dir.z = dir.z;
            view->focus.eye.x = view->camera.eye.x;
            view->focus.eye.y = view->camera.eye.y;
            view->focus.eye.z = view->camera.eye.z;
            view->focusActive = 1;
            NormalizeVec3(&dir);
            planeOffset = 0.1f;
            view->focus.plane.normal.x = -dir.x;
            view->focus.plane.normal.y = -dir.y;
            view->focus.plane.normal.z = -dir.z;
            ScaleAddVec(&centre, &dir, planeOffset, &centre);
            view->focus.plane.d = DotVec(&dir, &centre);
        }
    }
    SubmitSceneLights(scene->lights, scene->activeView);
    scene->activeView->drawStream = scene->drawStream;
    ClearDepthSortedDrawList(scene->drawStream);
    ClearActorMarkerQueue(scene->markerQueue);
    scene->deferredNodes = NULL;
    SetRenderOption(RENDER_OPTION_0x8B, scene->field0x08);
    if (scene->skyDome != NULL) {
        DrawSkyDome(scene->activeView, scene->skyDome);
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
            if (node->type == ACTOR_TYPE_CODED && !(node->flags & 0xC0)) {
                DrawTimedShapeNode(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
            }
            node = node->next;
        } while (node != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }
    FlushActorMarkerQueue(scene->markerQueue);
    DrawDepthSortedDrawList(scene->activeView, scene->drawStream);
    node = scene->spawnQueueBHead;
    if (node != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (node->type == ACTOR_TYPE_CODED && !(node->flags & 0xC0)) {
                DrawTimedShapeNode(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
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
 * @note Address: 0x800ACA70
 * @note Size: 0x308
 * @note Match: 100%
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
    Actor *node;

    SetChannelMtx(2, view->projMtx);
    BuildReflectionMtx(&reflect, plane);
    savedCamera = view->camera;
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    ConcatMtx44(view->viewMtx, &reflect, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    SetWindingFlipped(1);
    scene->activeView->drawStream = scene->drawStream;
    ClearDepthSortedDrawList(scene->drawStream);
    ClearActorMarkerQueue(scene->markerQueue);
    scene->deferredNodes = NULL;
    SetRenderOption(RENDER_OPTION_0x8B, scene->field0x08);
    if (scene->skyDome != NULL) {
        DrawSkyDome(scene->activeView, scene->skyDome);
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
            if (node->type == ACTOR_TYPE_CODED && !(node->flags & 0xC0)) {
                DrawTimedShapeNode(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
            }
            node = node->next;
        } while (node != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }
    FlushActorMarkerQueue(scene->markerQueue);
    DrawDepthSortedDrawList(scene->activeView, scene->drawStream);
    node = scene->spawnQueueBHead;
    if (node != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (node->type == ACTOR_TYPE_CODED && !(node->flags & 0xC0)) {
                DrawTimedShapeNode(scene->activeView, node, scene->shapeTable, scene->elapsedTime);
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
 * @note Address: 0x800AC740
 * @note Size: 0x330
 * @note Match: 100%
 *
 * Draws the node tree starting at the sibling chain `node`, dispatching on
 * each node's type: branches are culled against the view planes
 * (the root never is), type-9 branches draw through
 * DrawTransformedSubtree, and type-5 nodes flagged 0x40000 are deferred.
 */
void DrawRenderTree(Scene *mgr, Actor *node) {
    s32 type;

    do {
        if (!(node->flags & ACTOR_FLAG_HIDDEN_TREE)) {
            switch (type = node->type) {
            case 1:
            case ACTOR_TYPE_MOTION:
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case ACTOR_TYPE_BRANCH:
                if (!(node->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) && node->child != NULL &&
                    (mgr->poolNodeListHead == node ||
                     ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1)) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case ACTOR_TYPE_COLLISION_STOP:
                if (!(node->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN)) && node->child != NULL &&
                    (mgr->poolNodeListHead == node ||
                     ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1)) {
                    DrawTransformedSubtree(mgr, node, &mgr->activeView->modelMtx);
                }
                break;
            case ACTOR_TYPE_CODED:
            case ACTOR_TYPE_ANIM_BLEND:
                if (!(node->flags & 0xC0)) {
                    DrawShapeTreeNode(mgr, node, type);
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case ACTOR_TYPE_COURSE_MESH:
                if (!(node->flags & ACTOR_FLAG_HIDDEN)) {
                    SceneView *view = mgr->activeView;

                    BuildNodeLocalToWorldMtx(view->modelMtx.m, node);
                    SetChannelMtx(0, view->modelMtx.m);
                    DrawCourseMesh(((Actor *) node)->extraData, view);
                }
                break;
            case ACTOR_TYPE_RENDER_SLOT:
                if (!(node->flags & ACTOR_FLAG_HIDDEN)) {
                    if (DrawActorModel(mgr->activeView, node,
                                    node->subtype == 6 || node->subtype == 0xE || node->subtype == 0xF) > 0 &&
                        (node->flags & ACTOR_FLAG_MARKER)) {
                        QueueActorMarkerNode(mgr->markerQueue, node);
                    }
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case ACTOR_TYPE_PARTICLE:
                if (!(node->flags & ACTOR_FLAG_HIDDEN)) {
                    if (node->flags & ACTOR_FLAG_DEFER_DRAW) {
                        DeferNode(mgr, node);
                    } else {
                        QueueParticleNodeDraws(mgr->activeView, node, 0);
                    }
                }
                if (node->child != NULL) {
                    DrawRenderTree(mgr, node->child);
                }
                break;
            case ACTOR_TYPE_CALLBACK_DRAW:
                if (!(node->flags & ACTOR_FLAG_HIDDEN)) {
                    QueueCallbackNodeDraw(mgr->activeView, node);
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
 * @note Address: 0x800AC1A8
 * @note Size: 0x598
 * @note Match: 100%
 *
 * Draws `parent`'s child chain with `parentMtx`, descending into visible
 * branch nodes with their matrices concatenated onto it. MWCC inlines the
 * recursion three levels deep.
 */
void DrawTransformedSubtree(Scene *mgr, Actor *parent, AlignedMtx44 *parentMtx) {
    AlignedMtx44 mtx = *parentMtx;
    Actor *node;

    for (node = parent->child; node != NULL; node = node->next) {
        if (node->flags & (ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_HIDDEN)) {
            continue;
        }
        switch (node->type) {
        case ACTOR_TYPE_CODED:
        case ACTOR_TYPE_ANIM_BLEND:
            if (!(node->flags & 0xC0)) {
                if (!(node->flags & ACTOR_FLAG_ANIM_BLEND)) {
                    DrawShapeNode(mgr->activeView, node, mgr->shapeTable, mtx.m);
                } else {
                    DrawAnimBlendShapeNode(mgr->activeView, node, mgr->shapeTable, mtx.m);
                }
            }
            break;
        case ACTOR_TYPE_BRANCH:
            if (!(node->flags & 0xC0) && node->child != NULL &&
                ClassifyNodeWorldAabbCorners(mgr->activeView, node, 6, mgr->activeView->planes) != -1) {
                AlignedMtx44 childMtx;

                ConcatMtx44(&childMtx, &mgr->activeView->modelMtx, &mtx);
                DrawTransformedSubtree(mgr, node, &childMtx);
            }
            break;
        }
    }
}

/**
 * @note Address: 0x800AC024
 * @note Size: 0x184
 * @note Match: 100%
 *
 * Draws the nodes DrawRenderTree deferred (the list starting at `node`,
 * linked through listNext).
 */
void DrawDeferredNodes(Scene *mgr, Actor *node) {
    s32 state;

    do {
        u32 flags = node->flags;

        if (!(flags & 0x40000000)) {
            switch (state = node->type) {
            case 3:
            case 12:
                if (state == 12) {
                    u8 kind = node->subtype;

                    if (kind == 0x1C) {
                        BuildAndFlushActorChildren(mgr->activeView, node, mgr->shapeTable, NULL);
                        break;
                    }
                    if (kind == 0x1F && node->drawKind == 9) {
                        DrawBillboardNode(mgr->activeView, node, mgr->shapeTable);
                        break;
                    }
                }
                {
                    s32 drawn;

                    if (flags & 0x04000000) {
                        drawn = DrawAnimBlendShapeNode(mgr->activeView, node, mgr->shapeTable, NULL);
                    } else {
                        drawn = DrawShapeNode(mgr->activeView, node, mgr->shapeTable, NULL);
                    }
                    if (drawn > 0 && (node->flags & ACTOR_FLAG_MARKER)) {
                        QueueActorMarkerNode(mgr->markerQueue, node);
                    }
                }
                break;
            case 4:
                if (DrawActorModel(mgr->activeView, node, node->subtype == 6) > 0 && (node->flags & ACTOR_FLAG_MARKER)) {
                    QueueActorMarkerNode(mgr->markerQueue, node);
                }
                break;
            case 5:
                DrawParticleNode(mgr->activeView, node, 0);
                break;
            case 10:
                QueueCallbackNodeDraw(mgr->activeView, node);
                break;
            }
        }
        node = node->listNext;
    } while (node != NULL);
}

/**
 * @note Address: 0x800ABFE0
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Forwards its own 2nd/3rd arguments (`b`, `c`) to AllocActorFromKey(b, c)
 * (AllocActorFromKey, part of the separate 0x800B1E40-0x800B7B3C cluster),
 * and on a non-NULL result calls SwitchAnimChannel(result, 0) - the same
 * finishing call used by InitActorFromTemplate/SetTargetIdAndFlag.c. Own 1st
 * argument is dead (never read).
 */
void *SpawnSceneModel(void *unused, char **msfPath, char *name) {
    void *result = AllocActorFromKey(msfPath, name);

    if (result != NULL) {
        SwitchAnimChannel(result, 0);
    }
    return result;
}

/**
 * @note Address: 0x800ABF8C
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Resets Scene widget slot `index` (the 0x3A0-byte widgets[] array
 * at +0x70): sets the widget's +0x2F2 u16 to 0xFFFF, calls
 * RemoveSceneSoundListener (removes the active song-bank sound listener), then
 * points `activeView` (+0xC) at that widget and returns it.
 */
SceneView *ActivateSceneView(Scene *scene, s32 index) {
    scene->views[index].field0x2F2 = 0xFFFF;
    RemoveSceneSoundListener();
    return scene->activeView = &scene->views[index];
}

/**
 * @note Address: 0x800ABF1C
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Starts scene view `index` for the actor `owner`: the view remembers the
 * actor's render slot, takes a copy of the active view's camera (or, when
 * `copyCamera` is 0, drops the active song-bank sound listener) and becomes
 * the active view, which it returns.
 */
SceneView *StartSceneView(Scene *scene, Actor *owner, s32 index, s32 copyCamera) {
    scene->views[index].field0x2F2 = owner->renderSlot;
    if (copyCamera != 0) {
        CopySceneViewCamera(&scene->views[index], scene->activeView);
    } else {
        RemoveSceneSoundListener();
    }
    return scene->activeView = &scene->views[index];
}

/**
 * @note Address: 0x800ABE98
 * @note Size: 0x84
 * @note Match: 100%
 *
 * If the active view belongs to `actor` (its remembered render slot is the
 * actor's), hands it over to view `index`, copying the camera across first
 * when `copyCamera` is set. Returns the active view either way.
 */
SceneView *HandOverSceneView(Scene *scene, Actor *actor, s32 index, s32 copyCamera) {
    SceneView *cur = scene->activeView;

    if (cur->field0x2F2 != 0xFFFF && cur->field0x2F2 == actor->renderSlot) {
        if (copyCamera != 0) {
            CopySceneViewCamera(&scene->views[index], cur);
        }

        scene->activeView = &scene->views[index];
    }

    return scene->activeView;
}

/**
 * @note Address: 0x800ABE58
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Copies scene view `srcSlot` over scene view `destSlot`.
 */
void CopySceneSlotView(Scene *scene, s32 destSlot, s32 srcSlot) {
    memcpy(&scene->views[destSlot], &scene->views[srcSlot], sizeof(SceneView));
}

/**
 * @note Address: 0x800ABE0C
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * The lowest bottom (pos.y + extentMin.y) of the actors on the
 * `g_scene->field0x18` list and of the collision tree root
 * (poolNodeListHead's extentMin.y, which has no position), starting from
 * FLT_MAX. ProjectileSweep lowers the world's floor to it.
 */
f32 FindLowestNodeBottom(void) {
    Actor *node = g_scene->field0x18;
    f32 lowest = FLT_MAX;
    Actor *root;

    while (node != NULL) {
        f32 bottom = node->pos.y + node->extentMin.y;

        if (lowest > bottom) {
            lowest = bottom;
        }
        node = node->next;
    }

    root = g_scene->poolNodeListHead;
    if (lowest > root->extentMin.y) {
        lowest = root->extentMin.y;
    }
    return lowest;
}

/**
 * @note Address: 0x800ABDD4
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Copies the sky dome's position into `out` and returns TRUE, or returns
 * FALSE and leaves `out` alone when the scene has no sky dome. Getter
 * counterpart to OpSetSkyDomePosition (KeroNatives_80025B9C).
 */
BOOL GetSkyDomePosition(Vec *out) {
    SkyDome *dome = g_scene->skyDome;

    if (dome != NULL) {
        *out = dome->pos;
        return TRUE;
    }
    return FALSE;
}
