#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SinCosPoly.h"

/* kMtxOne/kMtxZero are shared (same real .sdata2 address) by
 * AxisAngleToMtx44 and fn_8014257C below - both functions' real address
 * ranges are exactly contiguous (0x80142474-0x8014257C-0x80142768), so
 * they were almost certainly one retail translation unit; merged into
 * one file here for that reason (not just organizational convenience). */
extern f32 kMtxOne;
extern f32 kMtxZero;

/**
 * @note Address: 0x80142474
 * @note Size: 0x108
 *
 * Builds a 4x4 pure-rotation matrix from a 3-float axis (`src`, NOT
 * normalized by this function - caller's responsibility) and an
 * `angle` in radians, via the standard Rodrigues' rotation formula
 * (assumes `src` is already unit length). Writes rows 0-2 as the real
 * 3x3 rotation, column 3 = (0,0,0) for those rows, and row 3 =
 * (0,0,0,1) - i.e. a full Mtx44 with no translation. Confirms
 * SinCosPoly's real output order: `outSin` (first arg) is genuinely
 * sin(angle) (used in every antisymmetric off-diagonal term), `outCos`
 * (second arg) is cos(angle) (used in every diagonal term and in the
 * shared `1-cos` factor) - resolved from this formula's own well-known
 * shape, see game/SinCosPoly.c. NOT the SDK's own PSMTXRotAxisRad
 * (checked pikmin2's src/Dolphin/mtx/mtx.c - that one normalizes the
 * axis internally via a real paired-single fast-inverse-sqrt and
 * writes a 3x4 Mtx, a materially different, more complex routine).
 * Called from game/DrawItemListSetup.c's fn_8013148C (its own 3rd
 * `angle` argument is fn_801405A4()'s return value, passed straight
 * through in f1 without an intervening C-visible write in retail - a
 * real bug was found and fixed there, a missing argument at that call
 * site, plus a 2nd real bug: the caller's own `reflected` output local
 * was sized as `f32[4]` when this function actually writes a full
 * 0x40-byte Mtx44 - a real stack-buffer-overflow, also fixed). First
 * pass: raw_bytes_match 54/76 - the whole formula/field-write shape is
 * confirmed correct, remaining gap is register/stack-slot allocation
 * choices for the 2 SinCosPoly output locals.
 */
void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle) {
    f32 cosA, sinA;
    f32 x, y, z;
    f32 oneMinusC;
    f32 zSinA, ySinA, xSinA;
    f32 oneMinusC_xy, oneMinusC_zx, oneMinusC_yz;

    SinCosPoly(&sinA, &cosA, angle);
    x = src[0];
    y = src[1];
    z = src[2];
    zSinA = z * sinA;
    oneMinusC = kMtxOne - cosA;
    ySinA = y * sinA;
    oneMinusC_xy = oneMinusC * (x * y);
    oneMinusC_zx = oneMinusC * (z * x);
    dst[0][0] = (oneMinusC * (x * x)) + cosA;
    oneMinusC_yz = oneMinusC * (y * z);
    dst[0][1] = oneMinusC_xy + zSinA;
    xSinA = x * sinA;
    dst[0][2] = oneMinusC_zx - ySinA;
    dst[1][0] = oneMinusC_xy - zSinA;
    y = src[1];
    dst[1][1] = (oneMinusC * (y * y)) + cosA;
    dst[1][2] = oneMinusC_yz + xSinA;
    dst[2][0] = oneMinusC_zx + ySinA;
    dst[2][1] = oneMinusC_yz - xSinA;
    z = src[2];
    dst[2][2] = (oneMinusC * (z * z)) + cosA;
    dst[3][2] = kMtxZero;
    dst[3][1] = kMtxZero;
    dst[3][0] = kMtxZero;
    dst[2][3] = kMtxZero;
    dst[1][3] = kMtxZero;
    dst[0][3] = kMtxZero;
    dst[3][3] = kMtxOne;
}

/**
 * @note Address: 0x8014257C
 * @note Size: 0x1EC
 *
 * Inverts an affine row-vector transform matrix (rotation/scale in rows
 * 0-2, translation in row 3, implicit column 3 = (0,0,0,1) - the same
 * row-vector convention used by game/MtxRowConcat.c's fn_801402A8):
 * computes the cofactor/determinant inverse of the upper-left 3x3 block,
 * then the new translation row as -(t . R^-1). NOT the SDK's PSMTXInverse
 * (checked pikmin2's src/Dolphin/mtx/mtx.c - that one uses fres/Newton-
 * Raphson paired-single approximation and column-vector convention; this
 * is plain scalar FPU code with a real fdivs, a distinct game-specific
 * routine). Called from game/DrawEngineFlush.c's MaybeFlushChannelState
 * as fn_8014257C(viewMtx, base + 0x80) to build the camera view matrix
 * from the camera's world transform. Also called from
 * game/LevelStateUpdate.c's MaybeUpdateLevelState (billboard-camera-rect
 * block) as fn_8014257C(invCameraMtx, cameraMtx) - confirmed via the real
 * retail `bl` at that exact call site, not just the name; an earlier pass
 * there mistakenly assumed a name collision with an unrelated 6-float-rect
 * function before checking the real disasm. TRUE 100% match.
 */
void fn_8014257C(Mtx44 dst, Mtx44 src) {
    f32 zero, one;
    f32 temp_f1, temp_f2, temp_f3, temp_f3_2, temp_f4, temp_f5, temp_f5_2, temp_f6, temp_f7;
    f32 *row1;
    f32 (*rows)[4];

    temp_f3 = src[2][0];
    temp_f1 = src[1][2];
    temp_f6 = src[2][1];
    temp_f7 = src[1][0];
    temp_f4 = src[2][2];
    temp_f5 = src[1][1];
    temp_f5_2 = (temp_f5 * temp_f4) - (temp_f1 * temp_f6);
    one = kMtxOne;
    zero = kMtxZero;
    /* no-op, but needed to reproduce retail's exact -O4 register allocation
     * for the constants above (found via decomp-permuter, see
     * kero_ps_math_asm_blocks memory) */
    if ((src && src) && src) {
    }
    temp_f3_2 = one
        / ((src[0][2] * ((temp_f7 * temp_f6) - (temp_f5 * temp_f3)))
           + ((src[0][0] * temp_f5_2) - (src[0][1] * ((temp_f7 * temp_f4) - (temp_f1 * temp_f3)))));
    temp_f2 = -temp_f3_2;

    dst[0][0] = temp_f3_2 * temp_f5_2;
    dst[0][1] = temp_f2 * ((src[0][1] * src[2][2]) - (src[0][2] * src[2][1]));
    dst[0][2] = temp_f3_2 * ((src[0][1] * src[1][2]) - (src[0][2] * src[1][1]));
    dst[0][3] = zero;

    dst[1][0] = temp_f2 * ((src[1][0] * src[2][2]) - (src[1][2] * src[2][0]));
    dst[1][1] = temp_f3_2 * ((src[0][0] * src[2][2]) - (src[0][2] * src[2][0]));
    dst[1][2] = temp_f2 * ((src[0][0] * src[1][2]) - (src[0][2] * src[1][0]));
    dst[1][3] = zero;

    dst[2][0] = temp_f3_2 * ((src[1][0] * src[2][1]) - (src[1][1] * src[2][0]));
    dst[2][1] = temp_f2 * ((src[0][0] * src[2][1]) - (src[0][1] * src[2][0]));
    dst[2][2] = temp_f3_2 * ((src[0][0] * src[1][1]) - (src[0][1] * src[1][0]));
    dst[2][3] = zero;

    /* row1/rows are plain aliases of dst re-reading the rows just written
     * above (row 1 and the whole matrix) - the specific pointer indirection
     * (rather than dst[1][0]/dst[i][2] directly) is required to reproduce
     * retail's exact register allocation here, also found via the permuter */
    row1 = dst[1];
    dst[3][0] = -((src[3][2] * dst[2][0]) + ((src[3][0] * dst[0][0]) + (src[3][1] * row1[0])));
    dst[3][1] = -((src[3][2] * dst[2][1]) + ((src[3][0] * dst[0][1]) + (src[3][1] * row1[1])));
    rows = dst;
    dst[3][2] = -((src[3][2] * rows[2][2]) + ((src[3][0] * rows[0][2]) + (src[3][1] * rows[1][2])));
    dst[3][3] = one;
}
