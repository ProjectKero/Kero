#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SinCosPoly.h"

extern f32 lbl_802A0088; /* 1.0f */
extern f32 lbl_802A0090; /* 0.0f */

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
    oneMinusC = lbl_802A0088 - cosA;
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
    dst[3][2] = lbl_802A0090;
    dst[3][1] = lbl_802A0090;
    dst[3][0] = lbl_802A0090;
    dst[2][3] = lbl_802A0090;
    dst[1][3] = lbl_802A0090;
    dst[0][3] = lbl_802A0090;
    dst[3][3] = lbl_802A0088;
}
