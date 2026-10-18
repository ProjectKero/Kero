#include <dolphin/types.h>
#include "game/CornerShot.h"
#include "game/Scene.h"
#include "game/SetCornerShotSpread.h"
#include <dolphin/mtx.h>
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/SetCornerShotCorner.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/Actor.h"
#include "game/SetCornerShotBase.h"
#include <stddef.h>
#include "game/PsVec.h"
#include "game/SceneViewCameras.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/Vec3Math.h"
#include "dolphin/mtx.h"

/**
 * @note Address: 0x8008319C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Calls SetSceneCameraLookAt with the view and the Y axis as up, where `scratch`
 * is a local, never-initialized 0xc-byte stack buffer. `unused1`/`unused2`/`v1`/
 * `v2` are never read in this function's body; the caller's own 6 floats
 * built into `v1`/`v2` are dead setup at this call site. Its one caller is
 * OpSetSceneViewLookAt (game/KeroNatives).
 */
void SetSceneViewLookAt(SceneView *view, s32 unused1, s32 unused2, Vec *v1, Vec *v2) {
    Vec target;

    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80083198
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub, not an unclaimed function.
 */
void UpdateSceneViewIdle16(SceneView *view, f32 dt) {
}

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Byte-identical shape to SetCornerShotSpread above, offset +4
 * instead.
 */
void SetCornerShotField4(f32 value) {
    g_cornerShot.field4 = value;
}

/**
 * @note Address: 0x80083178
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Setter for g_cornerShot.spread. Sole bl caller at 0x8002DD3C,
 * not yet identified.
 */
void SetCornerShotSpread(f32 value) {
    g_cornerShot.spread = value;
}

/**
 * @note Address: 0x800830CC
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Sets `g_cornerShot.corner`: `corner == -1` picks a random value
 * in [0,4); `corner == -2` picks a random value in [4,8); `corner == -3` picks a
 * random value in [0,8); anything else stores `corner` directly (truncated
 * to a byte).
 */
void SetCornerShotCorner(s32 corner) {
    if (corner == -1) {
        g_cornerShot.corner = (MTRandomSmall() % 4);
    } else if (corner == -2) {
        g_cornerShot.corner = ((MTRandomSmall() % 4) + 4);
    } else if (corner == -3) {
        g_cornerShot.corner = (MTRandomSmall() % 8);
    } else {
        g_cornerShot.corner = corner;
    }
}

/**
 * @note Address: 0x800830A8
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Sets the corner shot's base to `actor`'s position.
 */
void SetCornerShotBase(Actor *actor) {
    g_cornerShot.base = actor->pos;
}

/**
 * @note Address: 0x80082ECC
 * @note Size: 0x1DC
 * @note Match: 100%
 *
 * Camera mode 11 (entry 11 of the status table): puts the eye at the corner
 * shot's base point, raised by its spread when the corner index is below 4
 * and moved out by the spread in x and z to the corner the index picks
 * (x+ z-, x+ z+, x- z-, x- z-), then eases the look target toward the
 * followed actor and re-aims the camera, Y axis up.
 */
void UpdateSceneViewCornerShot(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    Vec eye;
    Vec dir;
    Vec goal;
    f32 speed;
    f32 step;
    f32 spread;

    if (target != NULL) {
        spread = g_cornerShot.spread;
        eye = g_cornerShot.base;
        if (g_cornerShot.corner <= 3) {
            eye.y += spread;
        }
        switch (g_cornerShot.corner % 4) {
        case 0:
            eye.x += spread;
            eye.z -= spread;
            break;
        case 1:
            eye.x += spread;
            eye.z += spread;
            break;
        case 2:
            eye.x -= spread;
            eye.z -= spread;
            break;
        case 3:
            eye.x -= spread;
            eye.z -= spread;
            break;
        }
        view->camera.eye = eye;
        AddVec(&goal, &target->pos, &view->targetOffset);
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
