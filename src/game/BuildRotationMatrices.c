#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/BuildRotationMatrices.h"

/* Same shared pooled 0.0f/1.0f constants game/AxisAngleToMtx44.c already
 * uses (same real .sdata2 address, confirmed via disasm's own
 * kMtxZero@sda21/kMtxOne@sda21 symbol names). */
extern f32 kMtxOne;
extern f32 kMtxZero;

/**
 * @note Address: 0x80141FA0
 * @note Size: 0xE0
 *
 * Builds a combined 2-angle rotation matrix: starts from
 * Mtx44Identity, computes sin/cos of both `farg0` and `farg1` via
 * SinCosPoly, then fills 8 of the matrix's 16 cells with products of
 * those 4 values - the same Mtx44Identity+SinCosPoly-based
 * rotation-matrix-builder shape as the 3 single-axis siblings below
 * (fn_80142080/fn_801420F8/fn_80142170, retail-contiguous), but
 * combining 2 angles into one matrix instead of 1. No confirmed
 * caller found yet. True 100%. Graduated out of the sweep pile.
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
 *
 * Single-axis rotation matrix builder: fills the standard Z-axis
 * (XY-plane) rotation submatrix (`dst[0][0]=cos, dst[0][1]=sin,
 * dst[1][0]=-sin, dst[1][1]=cos`) on top of an identity matrix. No
 * confirmed caller found yet. True 100%.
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
 *
 * Sibling of fn_80142080 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * Y-axis (XZ-plane) rotation submatrix (`dst[0][0]=cos,
 * dst[0][2]=-sin, dst[2][0]=sin, dst[2][2]=cos`). No confirmed caller
 * found yet. True 100%.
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
 *
 * Sibling of fn_801420F8 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * X-axis (YZ-plane) rotation submatrix (`dst[1][1]=cos,
 * dst[1][2]=sin, dst[2][1]=-sin, dst[2][2]=cos`). No confirmed caller
 * found yet. True 100%.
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
