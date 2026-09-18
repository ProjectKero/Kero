#include <dolphin/types.h>
#include "game/TransformPoints.h"

/**
 * @note Address: 0x8012C780
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Writes the 8 corners of the axis-aligned box spanned by minVec/maxVec
 * into dest (24 floats, 0x60 bytes = 8 * vec3), picking minVec or maxVec
 * per axis for each of the 8 combinations:
 *   dest[0] = (minVec.x, maxVec.y, maxVec.z)
 *   dest[1] = (maxVec.x, maxVec.y, maxVec.z)
 *   dest[2] = (maxVec.x, maxVec.y, minVec.z)
 *   dest[3] = (minVec.x, maxVec.y, minVec.z)
 *   dest[4] = (minVec.x, minVec.y, maxVec.z)
 *   dest[5] = (maxVec.x, minVec.y, maxVec.z)
 *   dest[6] = (maxVec.x, minVec.y, minVec.z)
 *   dest[7] = (minVec.x, minVec.y, minVec.z)
 * then tail-calls TransformPoints(mtx, dest, dest, 8), transforming the
 * corners in place by `mtx`.
 */
void BuildAabbCorners(void *dest, f32 *minVec, f32 *maxVec, void *mtx) {

    ((f32 *) dest)[0] = minVec[0];
    ((f32 *) dest)[1] = maxVec[1];
    ((f32 *) dest)[2] = maxVec[2];
    ((f32 *) dest)[3] = maxVec[0];
    ((f32 *) dest)[4] = maxVec[1];
    ((f32 *) dest)[5] = maxVec[2];
    ((f32 *) dest)[6] = maxVec[0];
    ((f32 *) dest)[7] = maxVec[1];
    ((f32 *) dest)[8] = minVec[2];
    ((f32 *) dest)[9] = minVec[0];
    ((f32 *) dest)[10] = maxVec[1];
    ((f32 *) dest)[11] = minVec[2];
    ((f32 *) dest)[12] = minVec[0];
    ((f32 *) dest)[13] = minVec[1];
    ((f32 *) dest)[14] = maxVec[2];
    ((f32 *) dest)[15] = maxVec[0];
    ((f32 *) dest)[16] = minVec[1];
    ((f32 *) dest)[17] = maxVec[2];
    ((f32 *) dest)[18] = maxVec[0];
    ((f32 *) dest)[19] = minVec[1];
    ((f32 *) dest)[20] = minVec[2];
    ((f32 *) dest)[21] = minVec[0];
    ((f32 *) dest)[22] = minVec[1];
    ((f32 *) dest)[23] = minVec[2];

    TransformPoints(mtx, dest, dest, 8);
}
