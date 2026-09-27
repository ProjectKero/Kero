#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8004281C.h"

extern const f32 kMtxExpandZero;
extern const f32 kMtxExpandOne;

/**
 * @note Address: 0x8004281C
 * @note Size: 0x170
 * @note Match: 99.18% (fuzzy)
 *
 * Builds an orthonormal basis looking along `dir` into the 4x4 matrix
 * `out`: row 2 is the normalized direction, row 0 is the up axis crossed
 * with it, row 1 is the direction crossed with row 0, each row's w is 0
 * and m[3][3] is 1 (row 3's xyz are left alone). Returns `out`. The third
 * argument is passed by every caller but not read.
 */
void *BuildBasisFromDirection(void *dir, void *out, void *unused) {
    f32 *m = (f32 *) out;
    Vec side;
    Vec up;
    Vec forward;

    forward.x = ((Vec *) dir)->x;
    forward.y = ((Vec *) dir)->y;
    forward.z = ((Vec *) dir)->z;
    fn_80140E6C(&forward);
    m[8] = forward.x;
    m[9] = forward.y;
    m[10] = forward.z;
    m[11] = kMtxExpandZero;

    CrossVec(&g_unitAxes[1], &forward, &side);
    CrossVec(&forward, &side, &up);
    fn_80140E6C(&side);
    fn_80140E6C(&up);

    m[0] = side.x;
    m[1] = side.y;
    m[2] = side.z;
    m[3] = kMtxExpandZero;
    m[4] = up.x;
    m[5] = up.y;
    m[6] = up.z;
    m[7] = kMtxExpandZero;
    m[11] = kMtxExpandZero;
    m[7] = kMtxExpandZero;
    m[3] = kMtxExpandZero;
    m[15] = kMtxExpandOne;
    return out;
}
