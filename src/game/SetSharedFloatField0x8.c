#include <dolphin/types.h>
#include "game/CornerShot.h"
#include "game/Scene.h"
#include "game/SetSharedFloatField0x8.h"
#include "game/SetSharedFloatField0x4.h"
#include "game/UpdateSceneViewIdle16.h"

/**
 * @note Address: 0x80083178
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Setter for g_cornerShot.spread. Sole bl caller at 0x8002DD3C,
 * not yet identified.
 */
void SetSharedFloatField0x8(f32 value) {
    g_cornerShot.spread = value;
}

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to SetSharedFloatField0x8 above, offset +4
 * instead.
 */
void SetSharedFloatField0x4(f32 value) {
    g_cornerShot.field4 = value;
}

/**
 * @note Address: 0x80083198
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void UpdateSceneViewIdle16(SceneView *view, f32 dt) {
}

#include <dolphin/mtx.h>
#include "game/SetSceneViewLookAt.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/Scene.h"

/**
 * @note Address: 0x8008319C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetSceneCameraLookAt with the view and the Y axis as up, where `scratch`
 * is a local, never-initialized 0xc-byte stack buffer. `b`/`c`/`v1`/
 * `v2` are genuinely never read anywhere in this function's own body
 * (confirmed via ground-truth disasm) - the caller's own 6 floats
 * built into `v1`/`v2` are entirely dead setup at this specific call
 * site. Was previously unclaimed; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void SetSceneViewLookAt(SceneView *view, s32 b, s32 c, Vec *v1, Vec *v2) {
    Vec target;

    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
}
