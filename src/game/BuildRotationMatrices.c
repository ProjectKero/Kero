#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"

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
