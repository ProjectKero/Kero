#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetLevelExitGlobalsGroupB.h"

extern const f32 kMtxExpandZero;
extern const f32 kMtxExpandOne;

/**
 * @note Address: 0x80042700
 * @note Size: 0x28
 *
 * Calls fn_80086624 (game/ResetLevelExitGlobalsGroupA.c, resets 6 s32
 * globals) then fn_8004DB48 (game/ResetLevelExitGlobalsGroupB.c,
 * resets 2 more). Sole caller is MaybeExitLevelState
 * (game/LevelStateExit.c), called unconditionally as its very first
 * step. True 100%. Graduated out of the sweep pile.
 */
void fn_80042700(void) {
    fn_80086624();
    fn_8004DB48();
}

/**
 * @note Address: 0x80042724
 * @note Size: 0x70
 *
 * TRUE 100%. Expands a 3x3 rotation matrix into a 4x4 homogeneous matrix:
 * copies src's 3x3 block into dst's upper-left 3x3, zeroes dst's last
 * column and the first 3 entries of its last row, and sets dst[3][3] =
 * 1.0f. 1 caller found (0x8004D004), still unclaimed.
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
