#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/PlaceFollowViewEye.h"

/**
 * @note Address: 0x800BD57C
 * @note Size: 0x12C
 * @note Match: 99.47% (fuzzy)
 *
 * Places the eye of a view that follows an actor at `distance` from the
 * actor's position plus the view's target offset, in the direction given by
 * the two angles (RotXYToMtx44's third row) turned into the actor's own
 * frame (its three basis rows, which reuse the angles' matrix). Does nothing without a followed actor.
 *
 * NonMatching: register numbering only (f1/f2 swapped around the copy of the
 * direction and the zero padding).
 */
void PlaceFollowViewEye(SceneView *view, f32 yaw, f32 pitch, f32 distance) {
    Actor *actor = view->followTarget;
    AlignedMtx44 m;
    Vec dir;
    Vec center;

    if (actor != NULL) {
        RotXYToMtx44(m.m, pitch, yaw);
        dir.x = m.m[2][0];
        dir.y = m.m[2][1];
        dir.z = m.m[2][2];
        m.m[0][0] = actor->rot[0].x;
        m.m[0][1] = actor->rot[0].y;
        m.m[0][2] = actor->rot[0].z;
        m.m[0][3] = kZeroInitDefault;
        m.m[1][0] = actor->rot[1].x;
        m.m[1][1] = actor->rot[1].y;
        m.m[1][2] = actor->rot[1].z;
        m.m[1][3] = kZeroInitDefault;
        m.m[2][0] = actor->rot[2].x;
        m.m[2][1] = actor->rot[2].y;
        m.m[2][2] = actor->rot[2].z;
        m.m[2][3] = kZeroInitDefault;
        RotatePoint(&dir, &dir, m.m);
        AddVec(&center, &actor->pos, &view->targetOffset);
        ScaleAddVec(&view->camera.eye, &dir, distance, &center);
    }
}
