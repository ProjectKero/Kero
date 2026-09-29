#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/Atan2Poly.h"
#include "game/BuildRotationMatrices.h"
#include "game/CollisionNode.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/FloatEpsilon.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SteerActorWithStick.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fabsf.h"
#include "game/MathConstants.h"

/* 0.0f, 1.0f and 0.5f, pooled by the rest of this TU (its .sdata2
 * starts at 0x8029CA80 with the unlanded code around 0x80010238 and
 * 0x8001071C); they become literals once that lands.
 *
 * NonMatching: the code matches, but on its own this unit's .sdata2
 * starts 8-aligned, so the int-to-float conversion constant can't sit at
 * retail's 0x8029CAC0 until the whole TU owns 0x8029CA80 onward. */
extern const f32 lbl_8029CA84;
extern const f32 lbl_8029CA88;
extern const f32 lbl_8029CA8C;

/**
 * @note Address: 0x80010F90
 * @note Size: 0x264
 *
 * Steers `node` with a stick (each axis up to 74): the stick turns into
 * a direction on the ground in `view`'s camera space, and the node turns
 * toward it, all the way at half deflection or more and proportionally
 * less below that, once the turn is at least a degree. The deflection
 * becomes its walkRequest (0 with the stick centred), which is
 * what walks the world hub's player (fn_80047FB8).
 */
void SteerActorWithStick(CollisionNode *node, s32 stickX, s32 stickY, SceneView *view) {
    Vec stick;
    AlignedMtx44 mtx;
    f32 deflection;
    f32 heading;
    f32 turn;
    RenderSlotExtraData *extra;

    stick.x = stickX / 74.0f;
    stick.y = lbl_8029CA84;
    stick.z = stickY / 74.0f;
    deflection = ComputeDistance3D(&stick.x);
    if (deflection > kFloatEpsilon) {
        mtx.m[0][0] = view->camera.right.x;
        mtx.m[0][1] = view->camera.right.y;
        mtx.m[0][2] = view->camera.right.z;
        mtx.m[0][3] = lbl_8029CA84;
        mtx.m[1][0] = view->camera.up.x;
        mtx.m[1][1] = view->camera.up.y;
        mtx.m[1][2] = view->camera.up.z;
        mtx.m[1][3] = lbl_8029CA84;
        mtx.m[2][0] = view->camera.forward.x;
        mtx.m[2][1] = view->camera.forward.y;
        mtx.m[2][2] = view->camera.forward.z;
        mtx.m[2][3] = lbl_8029CA84;
        mtx.m[3][0] = lbl_8029CA84;
        mtx.m[3][1] = lbl_8029CA84;
        mtx.m[3][2] = lbl_8029CA84;
        mtx.m[3][3] = lbl_8029CA88;
        RotatePoint(&stick, &stick, &mtx);
        stick.y = lbl_8029CA84;
        if (lbl_8029CA84 == stick.x) {
            if (stick.z > lbl_8029CA84) {
                heading = lbl_8029CA84;
            } else if (stick.z < lbl_8029CA84) {
                heading = PI_F;
            }
        } else if (lbl_8029CA84 == stick.z) {
            if (stick.x > lbl_8029CA84) {
                heading = (PI_F / 2.0f);
            } else if (stick.x < lbl_8029CA84) {
                heading = -(PI_F / 2.0f);
            }
        } else {
            heading = Atan2Poly(stick.x, stick.z);
        }
        turn = heading - Atan2Poly(node->basisRow2.x, node->basisRow2.z);
        if (turn > PI_F) {
            turn -= (2.0f * PI_F);
        } else if (turn < -PI_F) {
            turn += (2.0f * PI_F);
        }
        if (fabsf(turn) >= DEG_TO_RAD(1.0f)) {
            if (deflection >= lbl_8029CA8C) {
                RotYToMtx44(mtx.m, turn);
            } else {
                RotYToMtx44(mtx.m, turn * deflection);
            }
            TransformAndNormalizeVectors(&mtx, &node->basisRow0, &node->basisRow0, 3);
            node->flags |= COLLISION_NODE_FLAG_ROTATED;
        }
    } else {
        deflection = lbl_8029CA84;
    }
    extra = node->extraData;
    extra->walkRequest = deflection;
}
