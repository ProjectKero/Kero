#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/BuildRotationMatrices.h"

/* FUSED 2026-09-10: absorbed game/AxisAngleToMtx44.c (AxisAngleToMtx44 +
 * fn_8014257C below) - real address ranges are exactly contiguous
 * (0x80141FA0-0x80142474-0x80142768), so this whole file, plus those 2
 * functions, were almost certainly one retail translation unit. Every
 * function individually re-verified raw_bytes_match-identical to its
 * pre-merge baseline. */

/* Shared pooled 0.0f/1.0f constants (same real .sdata2 address, confirmed
 * via disasm's own kMtxZero@sda21/kMtxOne@sda21 symbol names) - used by
 * fn_801421E8/fn_80142330 above and AxisAngleToMtx44/fn_8014257C below. */
extern const f32 kMtxOne;
extern const f32 kMtxZero;

/**
 * @note Address: 0x80141FA0
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Builds a combined 2-angle rotation matrix: starts from
 * Mtx44Identity, computes sin/cos of both `farg0` and `farg1` via
 * SinCosPoly, then fills 8 of the matrix's 16 cells with products of
 * those 4 values.
 */
void *fn_80141FA0(Mtx44 dst, f32 farg0, f32 farg1) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;

    Mtx44Identity(dst);
    SinCosPoly(&sp14, &sp10, farg0);
    SinCosPoly(&spC, &sp8, farg1);

    dst[0][0] = sp8;
    dst[0][2] = -spC;
    dst[1][0] = sp14 * spC;
    dst[1][1] = sp10;
    dst[1][2] = sp14 * sp8;
    dst[2][0] = sp10 * spC;
    dst[2][1] = -sp14;
    dst[2][2] = sp10 * sp8;

    return dst;
}

/**
 * @note Address: 0x80142080
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Single-axis rotation matrix builder: fills the standard Z-axis
 * (XY-plane) rotation submatrix (`dst[0][0]=cos, dst[0][1]=sin,
 * dst[1][0]=-sin, dst[1][1]=cos`) on top of an identity matrix.
 */
void *fn_80142080(Mtx44 dst, f32 farg0) {
    f32 spC;
    f32 sp8;

    Mtx44Identity(dst);
    SinCosPoly(&spC, &sp8, farg0);

    dst[0][0] = sp8;
    dst[0][1] = spC;
    dst[1][0] = -spC;
    dst[1][1] = sp8;

    return dst;
}

/**
 * @note Address: 0x801420F8
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_80142080 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * Y-axis (XZ-plane) rotation submatrix (`dst[0][0]=cos,
 * dst[0][2]=-sin, dst[2][0]=sin, dst[2][2]=cos`).
 */
void *fn_801420F8(Mtx44 dst, f32 farg0) {
    f32 spC;
    f32 sp8;

    Mtx44Identity(dst);
    SinCosPoly(&spC, &sp8, farg0);

    dst[0][0] = sp8;
    dst[0][2] = -spC;
    dst[2][0] = spC;
    dst[2][2] = sp8;

    return dst;
}

/**
 * @note Address: 0x80142170
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_801420F8 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * X-axis (YZ-plane) rotation submatrix (`dst[1][1]=cos,
 * dst[1][2]=sin, dst[2][1]=-sin, dst[2][2]=cos`).
 */
void *fn_80142170(Mtx44 dst, f32 farg0) {
    f32 spC;
    f32 sp8;

    Mtx44Identity(dst);
    SinCosPoly(&spC, &sp8, farg0);

    dst[1][1] = sp8;
    dst[1][2] = spC;
    dst[2][1] = -spC;
    dst[2][2] = sp8;

    return dst;
}

/**
 * @note Address: 0x801421E8
 * @note Size: 0x148
 * @note Match: 95.35% (fuzzy)
 *
 * A full 3-angle combined-rotation matrix builder: computes sin/cos of
 * all 3 angles via SinCosPoly, then fills all 9 cells of the rotation
 * submatrix from products of those 6 values (a standard 3-axis Euler
 * composition), padding the 4th row/column with the affine identity
 * ([0,0,0,1], via kMtxZero/kMtxOne - the same shared pooled constants
 * AxisAngleToMtx44.c already uses, confirmed via disasm's own
 * `kMtxZero@sda21`/`kMtxOne@sda21` symbol names). Does NOT start from
 * Mtx44Identity like its single/2-angle siblings above - every cell is
 * written directly. Retail-contiguous with fn_80142330 immediately
 * below (a twin with a different sign/rotation-order convention - both
 * found while chasing game/ShopMenuGrid.c's own undecompiled callees).
 * Called from game/ActorEventHandlerCluster_80028138.c.
 *
 * NonMatching: real formula/signature/field mapping confirmed (every
 * cell's value matches retail's operand order once shared products are
 * named to match retail's own reuse - see the s2s3/c2s3/c2c3/s2c3/
 * negC2s3/negS2c3 temps below).
 *
 * 2026-09-10: 56 -> 49 real diffs. Retail's real SinCosPoly stack-slot
 * order is COS-then-SIN per angle (`&cN` gets the lower address, `&sN`
 * the higher one) even though the call itself is still `SinCosPoly(&sN,
 * &cN, angleN)` - declaring the locals as `f32 c1, s1, c2, s2, c3, s3;`
 * instead of `s1, c1, ...` reproduces retail's exact stack layout with
 * zero logic change, closing the whole SinCosPoly-call block and most
 * of the downstream multiply chain. Remaining gap is the mult/load
 * scheduling in the 9-cell fill: tried matching retail's exact
 * statement order for the zero/one loads interleaved among the product
 * temps (see disasm) - zero effect, MWCC's own scheduler doesn't follow
 * source statement order here once there's no data dependency forcing
 * it. A register/stack-slot tie-break in that section, not chased
 * further this pass.
 */
void *fn_801421E8(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3) {
    f32 c1, s1, c2, s2, c3, s3;
    f32 s2s3, c2s3, c2c3, s2c3;
    f32 negC2s3, negS2c3;
    f32 zero, one;

    SinCosPoly(&s1, &c1, angle1);
    SinCosPoly(&s2, &c2, angle2);
    SinCosPoly(&s3, &c3, angle3);

    s2s3 = s2 * s3;
    c2s3 = c2 * s3;
    c2c3 = c2 * c3;
    s2c3 = s2 * c3;
    negC2s3 = -c2s3;
    zero = kMtxZero;
    negS2c3 = -s2c3;
    one = kMtxOne;

    dst[0][0] = s1 * s2s3 + c2c3;
    dst[1][0] = s1 * s2c3 + negC2s3;
    dst[2][0] = c1 * s2;
    dst[0][1] = c1 * s3;
    dst[1][1] = c1 * c3;
    dst[2][1] = -s1;
    dst[0][2] = s1 * c2s3 + negS2c3;
    dst[1][2] = s1 * c2c3 + s2s3;
    dst[2][2] = c1 * c2;

    dst[0][3] = zero;
    dst[1][3] = zero;
    dst[2][3] = zero;
    dst[3][0] = zero;
    dst[3][1] = zero;
    dst[3][2] = zero;
    dst[3][3] = one;

    return dst;
}

/**
 * @note Address: 0x80142330
 * @note Size: 0x144
 * @note Match: 95.42% (fuzzy)
 *
 * Sibling of fn_801421E8 above (retail-contiguous, immediately
 * following it): the same 3-angle combined-rotation matrix shape, but
 * with a different sign/axis-order convention in 4 of the 9 rotation
 * cells (dst[0][0]/[0][1]/[2][0]/[2][1] use the opposite sign
 * combination - a different Euler rotation-order convention than
 * fn_801421E8, not yet identified as a named convention). Confirmed
 * via its own disasm (build/GKREB2/asm/auto_01_801421E8_text.s) -
 * m2c can't attribute the 3rd float parameter correctly since it's
 * read directly from the incoming `f3` register with no store to the
 * stack first; the real signature is `(dst, angle1, angle2, angle3)`
 * matching game/ShopMenuGrid.c's own call site
 * `fn_80142330(tmp2, lbl_8029DD4C, lbl_8029DCE4, lbl_8029DCE4)`.
 *
 * NonMatching. 2026-09-10: 55 -> 48 real diffs via the same
 * cos-before-sin local-declaration-order fix as fn_801421E8 above (same
 * real SinCosPoly stack-slot layout, same call-argument order) - see
 * that function's own comment for the full account. Remaining gap is
 * the same class of mult/load scheduling tie in the 9-cell fill, not
 * chased further this pass.
 */
void *fn_80142330(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3) {
    f32 c1, s1, c2, s2, c3, s3;
    f32 s2s3, c2s3, c2c3, s2c3;
    f32 zero, one;

    SinCosPoly(&s1, &c1, angle1);
    SinCosPoly(&s2, &c2, angle2);
    SinCosPoly(&s3, &c3, angle3);

    s2s3 = s2 * s3;
    c2s3 = c2 * s3;
    c2c3 = c2 * c3;
    s2c3 = s2 * c3;
    zero = kMtxZero;
    one = kMtxOne;

    dst[0][0] = c2c3 - s1 * s2s3;
    dst[0][1] = s1 * s2c3 + c2s3;
    dst[0][2] = -c1 * s2;
    dst[1][0] = -c1 * s3;
    dst[1][1] = c1 * c3;
    dst[1][2] = s1;
    dst[2][0] = s1 * c2s3 + s2c3;
    dst[2][1] = s2s3 - s1 * c2c3;
    dst[2][2] = c1 * c2;

    dst[0][3] = zero;
    dst[1][3] = zero;
    dst[2][3] = zero;
    dst[3][0] = zero;
    dst[3][1] = zero;
    dst[3][2] = zero;
    dst[3][3] = one;

    return dst;
}

/**
 * @note Address: 0x80142474
 * @note Size: 0x108
 * @note Match: 77.38% (fuzzy)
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
 * `angle` argument is GetReflectionAngle()'s return value, passed straight
 * through in f1 without an intervening C-visible write in retail - a
 * real bug was found and fixed there, a missing argument at that call
 * site, plus a 2nd real bug: the caller's own `reflected` output local
 * was sized as `f32[4]` when this function actually writes a full
 * 0x40-byte Mtx44 - a real stack-buffer-overflow, also fixed).
 * 2026-09-17: caching kMtxOne/kMtxZero into locals once (`one`/`zero`)
 * instead of re-loading `kMtxOne@sda21`/`kMtxZero@sda21` at each of the
 * 6 row3/col3 field stores, plus reordering the 9-cell fill to match
 * retail's real value-computation/store sequence (defers the dst[1][1]
 * diagonal term until after dst[2][1], and re-reads `y`/`z` fresh from
 * `src[]` right before their diagonal-squared term instead of reusing
 * a cached value, matching retail's own reload pattern), closed the
 * 24-byte/6-instruction size gap entirely (target and base are now
 * both exactly 0x108/72 instructions) and raised the raw-diff count
 * from 56/76 to 50/72 (69.53% -> 76.77% fuzzy). Remaining gap is a
 * pure register-allocation/instruction-scheduling tie in the middle of
 * the fill (same computation, different f-register assignment
 * throughout) - decomp-permuter dispatched (genetic mode, -j 16,
 * ~25 min, 227 distinct-score candidates), plateaued at score 955 with
 * no improvement; best candidate found was a duplicate-statement
 * artifact (recomputed `oneMinusC_xy` a 2nd time via a dead `new_var`
 * alias) that scores well under the text-similarity metric without
 * being a real improvement - not landed. Not chased further this pass.
 */
void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle) {
    f32 cosA, sinA;
    f32 x, y, z;
    f32 xx, xy, zx, yz;
    f32 one, zero;
    f32 oneMinusC;
    f32 zSinA, ySinA, xSinA;
    f32 oneMinusC_xy, oneMinusC_zx, oneMinusC_yz;

    SinCosPoly(&sinA, &cosA, angle);
    x = src[0];
    y = src[1];
    z = src[2];
    xx = x * x;
    xy = x * y;
    one = kMtxOne;
    zx = z * x;
    zSinA = z * sinA;
    zero = kMtxZero;
    oneMinusC = one - cosA;
    ySinA = y * sinA;
    yz = y * z;
    oneMinusC_xy = oneMinusC * xy;
    oneMinusC_zx = oneMinusC * zx;
    dst[0][0] = (oneMinusC * xx) + cosA;
    dst[0][1] = oneMinusC_xy + zSinA;
    dst[0][2] = oneMinusC_zx - ySinA;
    dst[1][0] = oneMinusC_xy - zSinA;
    oneMinusC_yz = oneMinusC * yz;
    xSinA = x * sinA;
    dst[2][0] = oneMinusC_zx + ySinA;
    dst[1][2] = oneMinusC_yz + xSinA;
    dst[2][1] = oneMinusC_yz - xSinA;
    y = src[1];
    dst[1][1] = (oneMinusC * (y * y)) + cosA;
    z = src[2];
    dst[2][2] = (oneMinusC * (z * z)) + cosA;
    dst[3][2] = zero;
    dst[3][1] = zero;
    dst[3][0] = zero;
    dst[2][3] = zero;
    dst[1][3] = zero;
    dst[0][3] = zero;
    dst[3][3] = one;
}

/**
 * @note Address: 0x8014257C
 * @note Size: 0x1EC
 * @note Match: 100% (fuzzy)
 *
 * Inverts an affine row-vector transform matrix (rotation/scale in rows
 * 0-2, translation in row 3, implicit column 3 = (0,0,0,1)): computes
 * the cofactor/determinant inverse of the upper-left 3x3 block, then
 * the new translation row as -(t . R^-1). Plain scalar FPU code (a
 * real fdivs), NOT the SDK's PSMTXInverse. Called from
 * game/DrawEngineFlush.c's MaybeFlushChannelState to build the camera
 * view matrix, and from game/LevelStateUpdate.c's UpdateLevelState for
 * its billboard-camera-rect block.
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
