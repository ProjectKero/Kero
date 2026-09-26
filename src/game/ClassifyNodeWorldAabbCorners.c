#include <dolphin/types.h>
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/PlaneOutcode.h"
#include "game/ClassifyNodeWorldAabbCorners.h"

/**
 * @note Address: 0x8012C52C
 * @note Size: 0x98
 * @note Match: 80% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Builds a
 * CollisionNode's own 8 world-space AABB corners via
 * BuildNodeWorldAabbCorners(corners, node, (u8*)arg0+0xD0) (using
 * arg0's own +0xD0 field as scratch space), then classifies them
 * against `planeCount` clip planes the same way the already-landed
 * game/fn_8012C874.c does (6-bit "fully outside" seed, consistent
 * with a real 6-plane view-frustum test). No caller found yet; real
 * struct/field/function names unconfirmed.
 *
 * NonMatching, 20/38 raw_bytes_match word-diffs, 8 bytes shorter than
 * retail (0x90 vs retail's 0x98) - 2 separate residuals: (1) a
 * register-allocation/scheduling tie on the accumulator/counter/
 * corners-pointer registers (same class as game/fn_8012C874.c's own
 * documented residual, worse here since an extra BuildNodeWorldAabbCorners
 * call changes register pressure); (2) MWCC's branchless peephole (see
 * game/fn_8009D334.c's own comment on this same quirk) converts the
 * trailing `(allOutside != 0) ? -1 : 0` into a `neg`/`or`/`srawi` bit
 * trick here, whereas the byte-identical expression in the sibling
 * fn_8012C874.c compiles to a real branch - tried an if-chain
 * rephrasing, no effect. Not chased further.
 */
s32 ClassifyNodeWorldAabbCorners(void *arg0, void *node, s32 planeCount, Plane *planes) {
    f32 corners[8][3];
    s32 i;
    s32 anyOutside;
    s32 allOutside;

    BuildNodeWorldAabbCorners(corners, node, (u8 *) arg0 + 0xD0);

    anyOutside = 0;
    allOutside = 0x3F;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(corners[i], planeCount, planes);
        allOutside &= code;
        anyOutside |= code;
    }

    if (anyOutside == 0) {
        return 1;
    }
    return (allOutside != 0) ? -1 : 0;
}
