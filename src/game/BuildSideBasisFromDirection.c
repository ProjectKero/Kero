#include <dolphin/types.h>
#include "game/BuildSideBasisFromDirection.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x8008DE7C
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * Normalises `dir` into `basis->dir`, then makes `right` the Y axis crossed
 * with it (normalised) and `up` the direction crossed with `right`
 * (normalised).
 */
void BuildSideBasisFromDirection(DirectionBasis *basis, Vec *dir) {
    NormalizeVec3Into(&basis->dir, dir);
    CrossVec(&g_unitAxes[1], &basis->dir, &basis->right);
    NormalizeVec3(&basis->right);
    CrossVec(&basis->dir, &basis->right, &basis->up);
    NormalizeVec3(&basis->up);
}
