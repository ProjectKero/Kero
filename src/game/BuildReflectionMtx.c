#include <dolphin/types.h>
#include "game/BuildReflectionMtx.h"
#include "game/MtxConstants.h"

/**
 * @note Address: 0x801419A8
 * @note Size: 0x110
 * @note Match: 96.84% (fuzzy)
 *
 * Builds the matrix reflecting points through `plane` (a unit normal and
 * d): I - 2 n n^T in the upper 3x3, -2 d n in the translation row.
 *
 * NonMatching: register numbering only (retail loads each product's first
 * factor into f3 and the second into f2; ours swaps them).
 */
void BuildReflectionMtx(AlignedMtx44 *out, f32 *plane) {
    out->m[0][0] = kMtxOne + kMtxMinusTwo * plane[0] * plane[0];
    out->m[0][1] = kMtxMinusTwo * plane[1] * plane[0];
    out->m[0][2] = kMtxMinusTwo * plane[2] * plane[0];
    out->m[0][3] = kMtxZero;
    out->m[1][0] = kMtxMinusTwo * plane[0] * plane[1];
    out->m[1][1] = kMtxOne + kMtxMinusTwo * plane[1] * plane[1];
    out->m[1][2] = kMtxMinusTwo * plane[2] * plane[1];
    out->m[1][3] = kMtxZero;
    out->m[2][0] = kMtxMinusTwo * plane[0] * plane[2];
    out->m[2][1] = kMtxMinusTwo * plane[1] * plane[2];
    out->m[2][2] = kMtxOne + kMtxMinusTwo * plane[2] * plane[2];
    out->m[2][3] = kMtxZero;
    out->m[3][0] = kMtxMinusTwo * plane[0] * plane[3];
    out->m[3][1] = kMtxMinusTwo * plane[1] * plane[3];
    out->m[3][2] = kMtxMinusTwo * plane[2] * plane[3];
    out->m[3][3] = kMtxOne;
}
