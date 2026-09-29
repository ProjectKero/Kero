#include <dolphin/types.h>
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewSpringFollow.h"
#include "game/Vec3NormalizeH.h"

extern const f32 lbl_8029EE70; /* smallest eye distance the spring acts on */
extern const f32 kZeroPointFiveInitDefault;

/**
 * @note Address: 0x800BE478
 * @note Size: 0x240
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 3 (entry 3 of the status table): a spring between the eye and
 * eyeGoal. When the eye is farther than a hair from the goal, it moves
 * along the line to the goal by
 * `(unk348 * (unk340 - distance) + unk34C * (approach speed / distance)) * dt`
 * of that line's unit vector, where the approach speed is the goal's own
 * movement since last step (lookTargetStart is the previous goal) projected
 * on the line, times dt. The step is pushed out of the level's octree (a
 * push sets bit 0 of unk2F1, no push clears it) before it is applied.
 * lookTargetStart then takes the goal, and the look target eases toward
 * lookGoal like mode 4 and the camera is re-aimed at it, Y axis up.
 */
void UpdateSceneViewSpringFollow(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    Vec step;
    f32 dist;
    f32 spring;
    f32 stepScale;
    f32 speed;
    f32 catchUp;

    if (view->followTarget != NULL) {
        goal = view->eyeGoal;
        SubVec(&dir, &view->camera.eye, &goal);
        SubVec(&step, &view->lookTargetStart, &goal);
        ScaleVec(&step, &step, dt);
        dist = NormalizeVec3(&dir);
        if (dist > lbl_8029EE70) {
            spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&dir, &step) / dist;
            stepScale = spring * dt;
            ScaleVec(&step, &dir, stepScale);
            if (g_scene->field0x1C != NULL) {
                if (PushSphereOutOfOctree(g_scene->field0x1C, &view->camera.eye, &step, &dir, kZeroPointFiveInitDefault)) {
                    view->unk2F1 |= 1;
                    AddVecInPlace(&step, &dir);
                } else {
                    view->unk2F1 &= ~1;
                }
            }
            AddVecInPlace(&view->camera.eye, &step);
        }
        view->lookTargetStart = goal;
        SubVec(&dir, &view->lookGoal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        catchUp = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, catchUp, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
