#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/PsVec.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8004A074.h"


/**
 * @note Address: 0x8004A074
 * @note Size: 0x210
 * @note Match: 99.05% (fuzzy)
 *
 * Turns `basis` toward the direction from `b` to `a`: does nothing (returns
 * `basis`) when they are closer than lbl_8029D42C. Otherwise `basis->dir`
 * is set to `from` and then moved along the unit vector from `from` toward
 * that direction by kSceneViewCatchUpRate times its distance and `turn`, and
 * right and up are rebuilt from it (right the Y axis crossed with dir, up dir
 * crossed with right, both normalized). Returns `basis`.
 *
 * NonMatching: register numbering only (retail keeps the step in f31 and
 * the two cross products in f29/f30 and f27/f28).
 */
DirectionBasis *fn_8004A074(DirectionBasis *basis, Vec *from, Vec *a, Vec *b, f32 turn) {
    Vec dir;
    Vec toward;
    Vec delta;
    f32 step;

    SubVec(&delta, a, b);
    if (ComputeDistance3D(&delta.x) < lbl_8029D42C) {
        return basis;
    }
    SubVec(&dir, a, b);
    NormalizeVec3(&dir);
    basis->dir = *from;
    SubVec(&toward, &dir, from);
    step = kSceneViewCatchUpRate * NormalizeVec3(&toward);
    step = step * turn;
    ScaleAddVec(&basis->dir, &toward, step, &basis->dir);
    CrossVec(&g_unitAxes[1], &basis->dir, &basis->right);
    NormalizeVec3(&basis->right);
    CrossVec(&basis->dir, &basis->right, &basis->up);
    NormalizeVec3(&basis->up);
    return basis;
}
