#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/fn_80042794.h"
#include "game/Vec3NormalizeH.h"

/* fn_80140E6C's real signature confirmed in
                                     * game/Vec3MathUtils.c's own
                                     * definition. */

extern const f32 kMtxExpandZero;
extern const f32 kMtxExpandOne;

/**
 * @note Address: 0x80042700
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls fn_80086624 (game/ResetLevelExitGlobalsGroupA.c, resets 6 s32
 * globals) then fn_8004DB48 (game/ResetLevelExitGlobalsGroupB.c,
 * resets 2 more). Sole caller is ExitLevelState
 * (game/LevelStateExit.c), called unconditionally as its very first
 * step.
 */
void fn_80042700(void) {
    fn_80086624();
    fn_8004DB48();
}

/**
 * @note Address: 0x80042724
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Expands a 3x3 rotation matrix into a 4x4 homogeneous matrix: copies
 * src's 3x3 block into dst's upper-left 3x3, zeroes dst's last column
 * and the first 3 entries of its last row, and sets dst[3][3] = 1.0f.
 */
void Mtx33ToMtx44(Mtx44 dst, Mtx33 src) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = kMtxExpandZero;
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = kMtxExpandZero;
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = kMtxExpandZero;
    dst[3][2] = kMtxExpandZero;
    dst[3][1] = kMtxExpandZero;
    dst[3][0] = kMtxExpandZero;
    dst[3][3] = kMtxExpandOne;
}

/**
 * @note Address: 0x80042794
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Copies the 3 rows of a 3x4 matrix `src` into the 3 packed Vecs at
 * `dst` (Vec struct copies): `dst[0..8]=src[0..8]`,
 * `dst[0xc..0x14]=src[0x10..0x18]`, `dst[0x18..0x20]=src[0x20..0x28]`
 * (each dest Vec3 packed with no padding at +0xc stride, but each
 * source Vec3 has a 4-byte pad after it at +0x10 stride), then
 * normalizes each of the 3 copied Vec3s in place via fn_80140E6C
 * (game/Vec3MathUtils.c), discarding its own real magnitude return
 * value each time. Returns `dst` - retail's own body always sets it
 * (leftover r3), even though both real callers discard it. Was
 * previously unclaimed; 2 real call sites confirmed (game/
 * DispatchChampionBallMarker.c).
 */
void *fn_80042794(void *dst, void *src) {
    u8 *d = (u8 *) dst;
    u8 *s = (u8 *) src;

    *(Vec *) (d + 0x0) = *(Vec *) (s + 0x0);
    *(Vec *) (d + 0xc) = *(Vec *) (s + 0x10);
    *(Vec *) (d + 0x18) = *(Vec *) (s + 0x20);

    fn_80140E6C(d);
    fn_80140E6C(d + 0xc);
    fn_80140E6C(d + 0x18);

    return dst;
}
