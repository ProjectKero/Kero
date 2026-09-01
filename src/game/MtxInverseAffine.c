#include <dolphin/types.h>
#include <dolphin/mtx.h>

extern f32 lbl_802A0088; /* 1.0f */
extern f32 lbl_802A0090; /* 0.0f */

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
 * from the camera's world transform.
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
    one = lbl_802A0088;
    zero = lbl_802A0090;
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
