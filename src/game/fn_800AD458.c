#include <dolphin/types.h>
#include "game/Scene.h"
#include <string.h>
#include "m2c_macros.h"
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/AllocNextZeroedTableEntry.h"
#include "game/fn_80134D70.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/fn_800AD458.h"
#include "game/fn_8013AFCC.h"
#include "game/SceneViewHelpers.h"
#include "game/PoolNodeList.h"
#include "game/AllocAndInitAabbObject.h"
#include "game/fn_800B2058.h"
#include "game/ResolveCourseHandle.h"
#include "game/fn_800A9A04.h"
#include "game/fn_800A9E1C.h"
#include "game/DetachFlaggedSceneNodes.h"
#include "game/fn_8013A4D4.h"
#include "game/fn_8013B0A4.h"
#include "game/ResolvedCourseHandle.h"

extern f32 lbl_8029ED04;
extern f32 lbl_8029ED08;
extern f32 lbl_8029ED0C;
extern f32 lbl_8029ED10;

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
 * (a register tiebreak, 5 instructions).
 */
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
