#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/sweep_data/UpdateFollowSceneViewCamera.h"

extern const f32 lbl_8029EE68; /* cos 15 degrees */
extern const f32 lbl_8029EE6C; /* -15 degrees */
extern const f32 lbl_8029BDC8; /* 5.0f: how fast the look target catches up, per second */

/**
 * @note Address: 0x800BE17C
 * @note Size: 0x21C
 *
 * Camera mode 5 of the scene view (entry 5 of the status table): a camera
 * that keeps its eye still and turns to follow an actor. The goal is the
 * followed actor plus targetOffset. If the direction to it strays more
 * than 15 degrees from the Z axis, the goal is pulled back to exactly that
 * angle (rotating the Z axis about the axis perpendicular to the direction
 * to it, then scaling by the distance; only x and z are moved). The look
 * target then eases toward the goal at 5 units per second and the camera is
 * re-aimed at it, with the Y axis up.
 *
 * NonMatching: retail computes the first direction with paired-single
 * loads (single-element for the eye, hence the y quirk); the scalar
 * version here is behaviorally the same but compiles larger.
 */
void UpdateFollowSceneViewCamera(SceneView *view, f32 dt) {
    Actor *follow = view->followTarget;
    AlignedMtx44 rot;
    Vec dir;
    Vec goal;
    Vec axis;

    if (follow != NULL) {
        f32 dist;
        f32 speed;
        f32 step;

        AddVec(&goal, &follow->pos, &view->targetOffset);
        /* Retail loads the eye's x and z as single elements, so the y
         * component is measured from 1.0, not from the eye's height. */
        dir.x = goal.x - view->camera.eye.x;
        dir.y = goal.y - 1.0f;
        dir.z = goal.z - view->camera.eye.z;
        dist = NormalizeVec3(&dir);
        if (DotVec(&dir, &g_unitAxes[2]) < lbl_8029EE68) {
            CrossVec(&dir, &g_unitAxes[2], &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(rot.m, &axis, lbl_8029EE6C);
            RotatePoint(&axis, &g_unitAxes[2], rot.m);
            ScaleVec(&axis, &axis, dist);
            goal.x = axis.x + view->camera.eye.x;
            goal.z = axis.z + view->camera.eye.z;
        }
        SubVec(&dir, &goal, &view->lookTarget);
        speed = lbl_8029BDC8 * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
