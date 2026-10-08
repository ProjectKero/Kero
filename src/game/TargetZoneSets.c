#include <dolphin/types.h>
#include "game/TargetExtraData.h"
#include "game/AddTargetBox.h"
#include "game/AddTargetRingRadius1.h"
#include "game/AddTargetRingRadius0.h"


/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Adds a box of half extents `halfX`/`halfZ` as entry `index` of box set
 * `table` (g_targetBoxes) and counts it. Called by the
 * OpAddTargetBox script op.
 */
void AddTargetBox(s32 table, s32 index, f32 halfX, f32 halfZ) {
    TargetBoxes *boxes = &g_targetBoxes[table];

    boxes->halfX[index] = halfX;
    boxes->halfZ[index] = halfZ;
    boxes->count++;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` squared (a ring radius) to ring set 1 of g_targetRings.
 * `a` is unused. Mode 1 of the OpAddTargetRingRadius script op.
 */
void AddTargetRingRadius1(s32 a, f32 b) {
    f32 sq = b * b;
    TargetRings *rings = &g_targetRings.sets[1];

    rings->radiusSq[rings->count] = sq;
    rings->count++;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` squared to ring set 0 of g_targetRings. `a` is unused.
 * Mode 0 of the OpAddTargetRingRadius script op.
 */
void AddTargetRingRadius0(s32 a, f32 b) {
    g_targetRings.sets[0].radiusSq[g_targetRings.sets[0].count] = b * b;
    g_targetRings.sets[0].count++;
}
