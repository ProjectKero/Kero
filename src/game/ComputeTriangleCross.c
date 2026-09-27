#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/ComputeTriangleCross.h"

/**
 * @note Address: 0x80140C38
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * The cross product of triangle p0,p1,p2's consecutive edges, p1-p0 and
 * p2-p1, into `dst` (ComputeTriangleNormal without the normalize).
 */
void ComputeTriangleCross(void *dst, void *p0, void *p1, void *p2) {
    Vec edgeA;
    Vec edgeB;

    SubVec(&edgeA, p1, p0);
    SubVec(&edgeB, p2, p1);
    CrossVec(&edgeA, &edgeB, dst);
}
