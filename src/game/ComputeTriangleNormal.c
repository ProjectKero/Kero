#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x80140B4C
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Writes the normal of triangle p0,p1,p2 to `outNormal`: the cross product
 * of the consecutive edges p1-p0 and p2-p1, normalized as NormalizeVec3
 * does (left unnormalized when shorter than kNormalizeEpsilon).
 * TestSphereVsOrientedBoxNode passes three corners of a quad face.
 */
void ComputeTriangleNormal(void *outNormal, void *p0, void *p1, void *p2) {
    Vec edgeA;
    Vec edgeB;
    f32 mag;

    SubVec(&edgeA, p1, p0);
    SubVec(&edgeB, p2, p1);
    CrossVec(&edgeA, &edgeB, outNormal);
    mag = MagVec(outNormal);
    if (mag >= kNormalizeEpsilon) {
        ScaleVec(outNormal, outNormal, kFloatOne / mag);
    }
}
