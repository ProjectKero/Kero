#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/AlignedQuaternion.h"
#include "game/LerpVec3.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/Scene.h"
#include "game/UpdateSceneViewTransition.h"

extern const f32 lbl_8029EE28; /* 1.0f */

/**
 * @note Address: 0x800BDDA4
 * @note Size: 0xF8
 *
 * Camera mode 14 (entry 14 of the status table): a transition. The view's
 * clock runs on by `dt`; its progress through the duration (1 once it is
 * over, when the status also goes back to 0) sets the eye between its
 * start and goal and the orientation between its start and goal rotations.
 * The rotation's matrix rows become the camera's right, up and forward
 * vectors.
 *
 * NonMatching only in its 1.0f, which sits in the camera modes' shared
 * .sdata2 pool.
 */
void UpdateSceneViewTransition(SceneView *view, f32 dt) {
    f32 progress;
    AlignedMtx44 mtx;
    AlignedQuaternion rot;

    view->transitionTime += dt;
    if (view->transitionTime >= view->transitionDuration) {
        progress = lbl_8029EE28;
        view->status = 0;
    } else {
        progress = view->transitionTime / view->transitionDuration;
    }
    LerpVec3(&view->camera.eye, &view->eyeStart, &view->unk350, progress);
    QuatSlerp((f32 *) &rot, (f32 *) &view->startRot, (f32 *) &view->goalRot, progress);
    QuatToMtx44(mtx.m, (f32 *) &rot);
    view->camera.right.x = mtx.m[0][0];
    view->camera.right.y = mtx.m[0][1];
    view->camera.right.z = mtx.m[0][2];
    view->camera.up.x = mtx.m[1][0];
    view->camera.up.y = mtx.m[1][1];
    view->camera.up.z = mtx.m[1][2];
    view->camera.forward.x = mtx.m[2][0];
    view->camera.forward.y = mtx.m[2][1];
    view->camera.forward.z = mtx.m[2][2];
}
