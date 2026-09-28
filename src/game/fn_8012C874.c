#include <dolphin/types.h>
#include "game/PlaneOutcode.h"

/**
 * @note Address: 0x8012C874
 * @note Size: 0x80
 * @note Match: 91.19% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous between game/BuildAabbCorners.c and
 * game/BuildNodeWorldAabbCorners.c - classifies an ALREADY-BUILT
 * 8-corner array (stride 3 floats, presumably from one of those 2
 * sibling functions) against `planeCount` clip planes via
 * ComputePointPlaneOutcode, same shape as the already-landed
 * ClassifyBoxVsPlanes (game/OctreeCollision.c) but taking pre-built corners directly
 * instead of building them from a box, and folding "fully outside"
 * from a 6-bit seed (0x3F) instead of that function's own 4-bit
 * (0xF) seed - consistent with a real 6-plane view-frustum test
 * (near/far/left/right/top/bottom) rather than a smaller clip test.
 * Returns 1 if every corner passes every plane (fully inside), -1 if
 * all 8 corners share a common rejected plane within the tracked 6
 * bits (fully outside), or 0 if corners disagree (straddles). No
 * caller found yet; real struct/field/function names unconfirmed.
 *
 * NonMatching, 14/32 real word diffs (correct 128-byte length) - a
 * pure register-allocation tie: retail assigns the incrementing
 * `corners` pointer to the highest-numbered saved register (r31) and
 * the loop counter to r30, while this compile does the opposite
 * (corners in r26, counter in r31). Tried a `do-while` loop matching
 * retail's own no-upfront-test control flow exactly - regressed to
 * 17/32, reverted. Not chased further.
 */
s32 fn_8012C874(f32 *corners, s32 planeCount, Plane *planes) {
    s32 i;
    s32 anyOutside = 0;
    s32 allOutside = 0x3F;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(corners, planeCount, planes);
        allOutside &= code;
        anyOutside |= code;
        corners += 3;
    }

    if (anyOutside == 0) {
        return 1;
    }
    return (allOutside != 0) ? -1 : 0;
}
