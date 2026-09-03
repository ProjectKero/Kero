#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * @note Address: 0x80042724
 * @note Size: 0x70
 *
 * True 100% except 2 accepted anonymous-vs-named pooled-float-constant
 * relocation gaps (0.0f/1.0f - same class as game/MaybeStartHitReaction.c,
 * dolphin/dvd/dvdqueue.c, game/fn_800ABD74.c, MSL/k_cos.c). Expands a 3x3
 * rotation matrix into a 4x4 homogeneous matrix: copies src's 3x3 block
 * into dst's upper-left 3x3, zeroes dst's last column and the first 3
 * entries of its last row, and sets dst[3][3] = 1.0f. 1 caller found
 * (0x8004D004), still unclaimed.
 */
void Mtx33ToMtx44(Mtx44 dst, Mtx33 src) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = 0.0f;
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = 0.0f;
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][3] = 1.0f;
}
