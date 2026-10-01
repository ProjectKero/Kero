#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CameraPathExtra.h"
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewPathFollow.h"
#include "game/Vec3NormalizeH.h"

extern const f32 lbl_8029D428; /* 1.0f */
extern const f32 lbl_8029D42C; /* 1e-7 */

/**
 * @note Address: 0x8004838C
 * @note Size: 0x310
 * @note Match: 96.86% (fuzzy)
 *
 * Camera mode 6 (entry 6 of the status table): the followed actor's +8 is
 * a path actor (see CameraPathExtra). While its segment is below its point
 * count, the time along the path (its own time plus one) is wrapped around
 * the loop and turned into a spline position (whole segments plus the
 * fraction through the current one), which becomes eyeGoal. The eye is
 * pulled along its line to it by the spring on its distance (as in
 * UpdateSceneViewSpringFollow), put on eyeGoal plus the target offset, and
 * the look target eases toward the path actor's look-at actor's position plus
 * the offset. A segment below zero skips the wrap and leaves the position
 * unset, so retail evaluates the spline at whatever the float register
 * held, the frame time.
 *
 * NonMatching: register numbering of the wrap loop's temporaries, and where
 * the offset of the loop time is computed.
 */
void UpdateSceneViewPathFollow(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    Vec step;
    Vec spot;
    Vec toLook;
    Vec look;
    f32 catchUp;
    f32 t;
    f32 u;
    f32 dist;
    f32 spring;
    f32 speed;
    CameraPathExtra *path;
    s8 i;
    u8 count;

    if (view->followTarget != NULL) {
        path = (CameraPathExtra *) ((Actor *) view->followTarget->unk08)->extraData;
        i = path->segment;
        if (path->count > i) {
            t = lbl_8029D428 + path->time;
            count = path->count;
            if (i >= 0) {
                while (t > path->keyTimes[i]) {
                    i++;
                    if (i >= count) {
                        t -= path->keyTimes[count - 1];
                        i = 0;
                    }
                }
                if (i == 0) {
                    u = t / path->keyTimes[0];
                } else {
                    u = (t - path->keyTimes[i - 1]) / (path->keyTimes[i] - path->keyTimes[i - 1]);
                }
                u = u + (f32) i;
            }
            EvaluateLoopingCatmullRomSpline(count, path->points, &spot, u);
            view->eyeGoal = spot;
            goal = view->eyeGoal;
            SubVec(&dir, &view->camera.eye, &goal);
            SubVec(&step, &view->lookTargetStart, &goal);
            ScaleVec(&step, &step, dt);
            dist = NormalizeVec3(&dir);
            if (dist > lbl_8029D42C) {
                spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&dir, &step) / dist;
                ScaleAddVec(&view->camera.eye, &dir, spring * dt, &view->camera.eye);
            }
            view->camera.eye = view->eyeGoal;
            AddVecInPlace(&view->camera.eye, &view->targetOffset);
            view->lookTargetStart = goal;
            AddVec(&look, &((CameraPathExtra *) ((Actor *) view->followTarget->unk08)->extraData)->lookAt->pos, &view->targetOffset);
            SubVec(&toLook, &look, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&toLook);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &toLook, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}
