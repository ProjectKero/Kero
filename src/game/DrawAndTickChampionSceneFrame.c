#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/ClearStreamBuffer.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/DrawRenderTree.h"
#include "game/MaybeFlushActorMarkerQueue.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/RunPerPlayerTypeDispatchLoop.h"
#include "game/Scene.h"
#include "game/SceneViewHelpers.h"
#include "game/SetChannelMtx.h"
#include "game/TickChampionSceneFrame.h"
#include "game/UpdateActorEventRecords.h"
#include "game/Vec3NormalizeH.h"
#include "game/ZeroField0x50AndReturn.h"
#include "game/fn_80022718.h"
#include "game/fn_80063760.h"
#include "game/fn_800A6118.h"
#include "game/fn_800A61D8.h"
#include "game/fn_800CBD58.h"
#include "game/fn_8012C874.h"
#include "game/fn_8012DD0C.h"
#include "game/fn_8013A5B8.h"
#include "game/SceneCamera.h"

extern f32 lbl_8029ECE4; /* 0.0f */
extern f32 lbl_8029ECE8; /* 1/8, averages the box's 8 corners */
extern f32 lbl_8029ECEC; /* how far along the direction the focus plane sits past the centre */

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

            centre.x = lbl_8029ECE4;
            centre.y = lbl_8029ECE4;
            centre.z = lbl_8029ECE4;
            for (i = 0; i < 8; i++) {
                AddVecInPlace(&centre, &corners[i]);
            }
            ScaleVec(&centre, &centre, lbl_8029ECE8);
            SubVec(&dir, &centre, &view->camera.eye);
            view->focusDir.x = dir.x;
            view->focusDir.y = dir.y;
            view->focusDir.z = dir.z;
            view->focusEye.x = view->camera.eye.x;
            view->focusEye.y = view->camera.eye.y;
            view->focusEye.z = view->camera.eye.z;
            view->focusActive = 1;
            fn_80140E6C(&dir);
            planeOffset = lbl_8029ECEC;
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
