#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80006F3C.h"

extern const f32 lbl_8029C8D4; /* 74.0f: the stick's full deflection */
extern const f32 lbl_8029C8D8; /* 0.0f */
extern const f32 lbl_8029C8DC; /* 1.0f */
extern const f32 lbl_8029C8E0; /* 1e-7 */

/**
 * @note Address: 0x80006F3C
 * @note Size: 0x204
 * @note Match: 100% (fuzzy)
 *
 * The direction the active player's stick points in the world, flat on the
 * ground: takes the player's pad slot (the one that player record's
 * padSlotIndex names, or returns 0 when it has none) and looks at the main
 * stick, then the sub stick. For the first that is tilted it turns the
 * stick vector (x, y, 0), each axis over 74, by the active view's camera
 * axes, zeroes the result's y and normalises it into `out`, returning 1
 * when that has a length. Returns 0 when neither stick is tilted.
 *
 * NonMatching only for the int-to-float bias double (lbl_8029C8E8), which
 * lives in a pool shared with the neighbouring functions.
 */
s32 fn_80006F3C(Vec *out) {
    SceneView *view = g_scene->activeView;
    PlayerRecord *player = &((PlayerRecord *) g_levelData)[((u8 *) g_levelData)[0xE]];
    s32 i;
    PadSlot *pad;
    Vec stick;
    AlignedMtx44 basis;
    f32 zero;

    if (player->padSlotIndex == -1) {
        return 0;
    }
    zero = lbl_8029C8D8;
    i = 0;
    pad = ((PadSlot **) ((u8 *) g_levelData + 0x2BC))[player->padSlotIndex];
    do {
        if (i == 0) {
            stick.x = (f32) pad->prevStickX / lbl_8029C8D4;
            stick.y = lbl_8029C8D8;
            stick.z = (f32) pad->prevStickY / lbl_8029C8D4;
        } else {
            stick.x = (f32) pad->prevSubstickX / lbl_8029C8D4;
            stick.y = lbl_8029C8D8;
            stick.z = (f32) pad->prevSubstickY / lbl_8029C8D4;
        }
        if (ComputeDistance3D(&stick.x) > zero) {
            f32 flat;

            basis.m[0][0] = view->camera.right.x;
            basis.m[0][1] = view->camera.right.y;
            basis.m[0][2] = view->camera.right.z;
            basis.m[0][3] = zero;
            basis.m[1][0] = view->camera.up.x;
            basis.m[1][1] = view->camera.up.y;
            basis.m[1][2] = view->camera.up.z;
            basis.m[1][3] = zero;
            basis.m[2][0] = view->camera.forward.x;
            basis.m[2][1] = view->camera.forward.y;
            basis.m[2][2] = view->camera.forward.z;
            basis.m[2][3] = zero;
            basis.m[3][0] = zero;
            basis.m[3][1] = zero;
            basis.m[3][2] = zero;
            basis.m[3][3] = lbl_8029C8DC;
            flat = stick.z;
            stick.y = flat;
            stick.z = zero;
            RotatePoint(out, &stick, basis.m);
            out->y = lbl_8029C8D8;
            if (NormalizeVec3(out) > lbl_8029C8E0) {
                return 1;
            }
        }
        i++;
    } while (i < 2);
    return 0;
}
