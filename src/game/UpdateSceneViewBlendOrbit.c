#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/CosPoly.h"
#include "game/LerpVec3.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"

extern const f32 lbl_8029E508; /* 1e-7 */
extern const f32 lbl_8029E50C; /* 0.0f */
extern const f32 lbl_8029E518; /* 0.5f */
extern const f32 lbl_8029E520; /* pi / 2 */

/**
 * @note Address: 0x80083794
 * @note Size: 0x3BC
 * @note Match: 99.91% (fuzzy)
 *
 * Camera mode 15 (entry 15 of the status table): for `blendDuration`
 * seconds, an orbit camera like UpdateSceneViewOrbitFollow (with the pitch
 * unk334 used as is, and no octree push) around a point that moves from
 * `blendTo` to `blendFrom` along a quarter cosine. The look target eases
 * toward the midpoint of the followed actor and the partner at half the
 * usual catch-up rate.
 *
 * NonMatching: only the order of two paired loads inside the pull's inlined
 * ScaleAddVec differs from retail (as in UpdateSceneViewOrbitFollow).
 */
void UpdateSceneViewBlendOrbit(SceneView *view, f32 dt) {
    AlignedMtx44 rot;
    Vec w;
    Vec mid;
    Vec step;
    Vec flat;
    Vec axis;
    Actor *target = view->followTarget;
    f32 catchUp;
    f32 dist;
    f32 spring;
    f32 speed;
    f32 pull;

    if (target != NULL) {
        if (view->blendTime < view->blendDuration) {
            view->blendTime = view->blendTime + dt;
            LerpVec3(&mid, &view->blendTo, &view->blendFrom, CosPoly(lbl_8029E520 * (view->blendTime / view->blendDuration)));
            SubVec(&w, &view->camera.eye, &mid);
            SubVec(&step, &view->lookTargetStart, &mid);
            ScaleVec(&step, &step, dt);
            dist = NormalizeVec3(&w);
            if (dist > lbl_8029E508) {
                dist = -view->unk340;
                if (fabsf(dist) > lbl_8029E508) {
                    view->unk340 = dt * (view->unk348 * dist) + view->unk340;
                }
                spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&w, &step) / dist;
                ScaleVec(&step, &w, spring * dt);
                SubVec(&w, &view->camera.eye, &mid);
                dist = ComputeDistance3D(&w.x);
                flat.x = w.x;
                flat.y = lbl_8029E50C;
                flat.z = w.z;
                if (NormalizeVec3(&flat) > lbl_8029E508) {
                    CrossVec(&g_unitAxes[1], &flat, &axis);
                    ScaleVec(&flat, &flat, dist);
                    AxisAngleToMtx44(rot.m, &axis, view->unk334);
                    RotatePoint(&flat, &flat, rot.m);
                    SubVec(&flat, &flat, &w);
                    pull = view->unk348 * NormalizeVec3(&flat);
                    ScaleAddVec(&step, &flat, pull * dt, &step);
                }
            }
            AddVecInPlace(&view->camera.eye, &step);
            view->lookTargetStart = mid;
            LerpVec3(&mid, &((Actor *) view->partner)->pos, &target->pos, lbl_8029E518);
            SubVec(&w, &mid, &view->lookTarget);
            speed = kSceneViewCatchUpRate * NormalizeVec3(&w);
            catchUp = speed * dt;
            ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
            SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        }
    }
}
