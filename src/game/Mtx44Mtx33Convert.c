#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx33ToMtx44Alt.h"

__declspec(section ".sdata2")
const f32 lbl_8029DE80 = 0.0f;
__declspec(section ".sdata2")
const f32 lbl_8029DE84 = 1.0f;

/**
 * @note Address: 0x80069B20
 * @note Size: 0x4C
 * @note Match: 100% (TRUE)
 *
 * Extracts the rotation-only 3x3 submatrix from a 4x4 matrix: the first
 * three columns of its first three rows, as three Vec copies. The inverse
 * of Mtx33ToMtx44Alt below. Actors keep their orientation this way
 * (Actor.rot).
 */
void Mtx44ToMtx33(Mtx44 src, Mtx33 dst) {
    *(Vec *) dst[0] = *(Vec *) src[0];
    *(Vec *) dst[1] = *(Vec *) src[1];
    *(Vec *) dst[2] = *(Vec *) src[2];
}


/**
 * @note Address: 0x80069B6C
 * @note Size: 0x70
 * @note Match: 100% (TRUE)
 *
 * Expands a rotation-only 3x3 matrix (Actor.rot) into a 4x4 transform: the
 * rows go in as Vec copies, the fourth column and row are the identity's.
 * The inverse of Mtx44ToMtx33. Not the function Mtx33ToMtx44 at 0x80042724,
 * which has its own padding constants.
 *
 * This file owns lbl_8029DE80/lbl_8029DE84 (0.0f/1.0f). They are read
 * through volatile pointers, as plain reads of the visible initializers
 * would fold into anonymous pool entries.
 */
void Mtx33ToMtx44Alt(Mtx44 dst, Mtx33 src) {
    volatile const f32 *pZero = &lbl_8029DE80;
    volatile const f32 *pOne = &lbl_8029DE84;
    f32 one;
    f32 zero = *pZero;

    one = *pOne;
    *(Vec *) dst[0] = *(Vec *) src[0];
    *(Vec *) dst[1] = *(Vec *) src[1];
    *(Vec *) dst[2] = *(Vec *) src[2];

    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;
}
