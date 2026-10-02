#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/NormalizeVec3Into.h"
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/RunTypeDispatchTableLoop.h"

extern void (*lbl_802500C0[19])(void *, f32); /* real 19-entry function-pointer dispatch table, confirmed via game/sweep_data/sweep_data_8024B138.c's own top comment (found via this exact function's disasm before this function itself was landed) - same table game/RunPerPlayerTypeDispatchLoop.c's own dispatch loop uses. Callee signature's own 2nd (float) argument is inferred from this caller always loading `0.033333335f` into f1 right before every call - not independently confirmed against any landed callee body yet. */

/**
 * @note Address: 0x800BDAA8
 * @note Size: 0x1A8
 *
 * Places the view's camera behind its followed actor, looking along
 * `direction` tilted by the view's pitch (unk334), at the follow distance
 * (unk344, or 0.3 of unk33C when `zoomed`), and resets the look target to
 * the actor.
 */
void OrbitSceneViewCamera(SceneView *view, Vec *direction, BOOL zoomed) {
    Vec dir;
    Vec target;
    AlignedMtx44 rot;

    NormalizeVec3Into(&dir, &direction->x);
    CrossVec(&g_unitAxes[1], &dir, &target);
    AxisAngleToMtx44(rot.m, &target, -view->unk334);
    RotatePoint(&dir, &dir, rot.m);
    AddVec(&target, &view->followTarget->pos, &view->targetOffset);
    if (zoomed) {
        view->unk340 = 0.3f * view->unk33C;
    } else {
        view->unk340 = view->unk344;
    }
    ScaleAddVec(&view->camera.eye, &dir, -view->unk340, &target);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
    view->lookTargetStart = target;
    view->lookTarget = view->lookTargetStart;
    view->unk2F1 = 0;
}

/**
 * @note Address: 0x800BDC50
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Plain Vec3 write (`dst[0]=x; dst[1]=y; dst[2]=z;`) - the exact same body
 * shape as SetVecXYZ/game/SetVec3Fields.c (a separate, still-unrenamed
 * compile of the identical generic "set 3 floats" setter at a different
 * address). 13 real call sites project-wide, all via this function's own
 * already-correct real header (include/game/SetVec3.h) - 2 of them
 * (game/EndingState.c, game/SoundTestState.c) had their own stale local
 * `extern void *SetVec3(void *ctx, f32 a, f32 b, f32 c);` override predating
 * this decompile (wrong `void *` return, mis-typed `f32 *` as `void *`) -
 * fixed to use this real header instead.
 */
void SetVec3(f32 *dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

/**
 * @note Address: 0x800BDC60
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Stores `srcVec` into `actor`'s own `+0x300` pointer field and
 * `{f1,f2,f3}` into its own `+0x2F4/+0x2F8/+0x2FC` Vec3, then computes
 * `+0x304/+0x308/+0x30C` as that Vec3 plus `srcVec`'s own
 * `+0x38/+0x3C/+0x40` Vec3, and duplicates the result into
 * `+0x310/+0x314/+0x318`.
 */
void SetupVec3AddPairedSingle(void *actor, void *srcVec, f32 f1, f32 f2, f32 f3) {
    *(void **) ((u8 *) actor + 0x300) = srcVec;
    *(f32 *) ((u8 *) actor + 0x2F4) = f1;
    *(f32 *) ((u8 *) actor + 0x2F8) = f2;
    *(f32 *) ((u8 *) actor + 0x2FC) = f3;

    AddVec((Vec *) ((u8 *) actor + 0x304), (Vec *) ((u8 *) srcVec + 0x38), (Vec *) ((u8 *) actor + 0x2F4));

    *(f32 *) ((u8 *) actor + 0x310) = *(f32 *) ((u8 *) actor + 0x304);
    *(f32 *) ((u8 *) actor + 0x314) = *(f32 *) ((u8 *) actor + 0x308);
    *(f32 *) ((u8 *) actor + 0x318) = *(f32 *) ((u8 *) actor + 0x30C);
}

/**
 * @note Address: 0x800BDCAC
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Calls `ctx`'s own `+0x2F0` "type"-byte-selected handler (from the
 * shared 19-entry lbl_802500C0 dispatch table) `a` times in a row,
 * passing `ctx` and the shared `0.033333335f` constant each time (not
 * the incoming `c` argument, which - like `b` - is never read). Sole
 * callers game/SetupLevelStateTurn.c/game/SetupBallisticPowerTurnState.c both pass `a=0x3C`.
 */
void RunTypeDispatchTableLoop(void *ctx, s32 a, void *b, f32 c) {
    s32 i;

    for (i = 0; i < a; i++) {
        u8 type = *((u8 *) ctx + 0x2F0);

        lbl_802500C0[type]((u8 *) ctx, 0.033333335f);
    }
}
