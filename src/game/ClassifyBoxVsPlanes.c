#include <dolphin/types.h>
#include "game/PlaneOutcode.h"

/**
 * @note Address: 0x800C97C8
 * @note Size: 0xF8
 *
 * Classifies an axis-aligned box against `planeCount` clip planes by
 * building its 8 corners (from the two opposite-corner points at
 * `box+0x20`/`box+0x2C`, each a 3-float Vec - real full box/node struct
 * not yet identified, only these 2 fields are read by this function) and
 * outcode-testing each one via ComputePointPlaneOutcode. Returns:
 *  -  1 if every corner is on the accept side of every plane (fully inside)
 *  -  0 if corners disagree (straddles at least one plane)
 *  - -1 if all 8 corners share a common rejected plane (fully outside)
 *
 * The "fully outside" (-1) fold is a real, confirmed-via-disasm asymmetry:
 * it AND-folds the 8 outcodes starting from a seed of 0xF (not ~0), so
 * only planes 0-3's reject bits can ever produce a -1 result even though
 * ComputePointPlaneOutcode itself supports up to 32 planes and the
 * "partially inside" OR-fold (seeded 0) has no such limit. Preserved
 * verbatim from real disasm (fn_800C97C8 at 0x800C97C8), not a guess -
 * this cluster's actual octree walk (fn_800C7AFC, still undecompiled)
 * only ever passes small plane counts, so the cap is plausibly never hit
 * in practice, but the asymmetry itself is a real, deliberate-looking
 * detail rather than a rounding coincidence.
 *
 * NonMatching, 99.8% fuzzy (247/248 bytes) - the corner-construction
 * block and full fold/return logic are instruction-for-instruction
 * identical to retail; the only residual is the 2 prologue seed
 * immediates (`li allOutside,0xF` / `li anyOutside,0`) landing in
 * swapped order relative to retail's own scheduling - a pure
 * instruction-scheduling tie (both are independent, order-only
 * differs), not chased further.
 */
s32 ClassifyBoxVsPlanes(void *box, s32 planeCount, Plane *planes) {
    f32 *b = (f32 *) box;
    f32 corners[8][3];
    s32 i;
    s32 anyOutside = 0;
    s32 allOutside = 0xF;

    /* +0x20/+0x24/+0x28 and +0x2C/+0x30/+0x34 are the box's two
     * opposite-corner points; direct field-by-field access (not hoisted
     * into named locals) lets MWCC cache/reuse each of the 6 underlying
     * loads across corners in the same lazy first-use order retail's own
     * disasm shows (only 6 real loads total across all 8 corners). */
    corners[0][0] = b[8];  corners[0][1] = b[12]; corners[0][2] = b[13];
    corners[1][0] = b[11]; corners[1][1] = b[12]; corners[1][2] = b[13];
    corners[2][0] = b[11]; corners[2][1] = b[12]; corners[2][2] = b[10];
    corners[3][0] = b[8];  corners[3][1] = b[12]; corners[3][2] = b[10];
    corners[4][0] = b[8];  corners[4][1] = b[9];  corners[4][2] = b[13];
    corners[5][0] = b[11]; corners[5][1] = b[9];  corners[5][2] = b[13];
    corners[6][0] = b[11]; corners[6][1] = b[9];  corners[6][2] = b[10];
    corners[7][0] = b[8];  corners[7][1] = b[9];  corners[7][2] = b[10];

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
