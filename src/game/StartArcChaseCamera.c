#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/Scene.h"
#include "game/MotionSweep.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/CosPoly.h"
#include "game/RotatePoint.h"
#include "game/SinPoly.h"
#include "game/StartArcChaseCamera.h"

/**
 * @note Address: 0x800BD73C
 * @note Size: 0x1F4
 * @note Match: 92.48% (fuzzy)
 *
 * Puts `view` on the chase of the arc in `sweep` (the shot record at
 * ctx+0x300): camera status 3. Unless `keepEye` is set it first moves the
 * eye goal to the launch point, turned about the heading-and-up axis by the
 * view's own angle, and resets the chase progress. Then it works out how long
 * the arc takes to reach its apex (apexStep / 120 s), how high it climbs, the
 * rise the eye needs to keep that apex in frame, and how far the eye is from
 * where the arc starts, and finally eases the view's blend back to 1.2.
 *
 * NonMatching: float register numbering (the inlined CrossVec and the arc
 * arithmetic) and the int-to-double bias constant living in another pool.
 */
void StartArcChaseCamera(SceneView *view, MotionSweep *sweep, s32 keepEye) {
    f32 apexTime;
    f32 launchDrop;
    f32 climb;
    f32 apexHeight;
    f32 launchSpeed;
    Vec v;
    Vec toEye;
    AlignedMtx44 turn;

    if (keepEye == 0) {
        CrossVec(&g_unitAxes[1], &sweep->anchor, &v);
        AxisAngleToMtx44(turn.m, &v, -view->unk334);
        ScaleVec(&v, &sweep->anchor, -view->unk33C);
        RotatePoint(&v, &v, turn.m);
        AddVecInPlace(&v, &sweep->origin);
        AddVec(&view->unk350, &view->targetOffset, &v);
        view->arcProgress = kZeroInitDefault;
        view->unk348 = lbl_8029EE40;
        view->unk34C = kZeroPointFiveInitDefault;
    }

    apexTime = lbl_8029EE44 * (f32) sweep->apexStep;
    launchDrop = sweep->speed * -SinPoly(sweep->angle);
    climb = (kGravityMagnitude * -kHalf) * sweep->gravityScale;
    climb = apexTime * climb + launchDrop;
    apexHeight = apexTime * climb + sweep->origin.y + kFloatOne;
    view->arcDir = sweep->anchor;
    view->arcApexTime = apexTime;
    view->arcRise = kGravityMagnitude * kHalf * apexTime + (apexHeight - view->unk350.y) / apexTime;

    launchSpeed = sweep->speed * CosPoly(sweep->angle);
    ScaleAddVec(&v, &sweep->anchor, launchSpeed, &sweep->origin);
    SubVec(&toEye, &view->unk350, &v);
    view->arcDistance = ComputeDistance3D(&toEye.x);
    view->unk348 = lbl_8029EE48;
    view->unk340 = kZeroInitDefault;
    view->unk33C = kZeroInitDefault;
    view->status = 3;
    view->unk2F1 = 0;
}
