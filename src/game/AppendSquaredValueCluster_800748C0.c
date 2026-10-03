#include <dolphin/types.h>
#include "game/ActorCode2AExtraData.h"
#include "game/AppendActorCode2ABox.h"
#include "game/AppendSquaredValueToSecondList.h"
#include "game/AppendSquaredValueToFirstList.h"


/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Adds a box of half extents `halfX`/`halfZ` as entry `index` of box set
 * `table` (g_actorCode2ABoxes) and counts it. Called by the
 * OpForwardSpawnParams8 script op.
 */
void AppendActorCode2ABox(s32 table, s32 index, f32 halfX, f32 halfZ) {
    ActorCode2ABoxes *boxes = &g_actorCode2ABoxes[table];

    boxes->halfX[index] = halfX;
    boxes->halfZ[index] = halfZ;
    boxes->count++;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` squared (a ring radius) to ring set 1 of g_actorCode2ARings.
 * `a` is unused. Mode 1 of the OpForwardTwoValuesSwitch1 script op.
 */
void AppendSquaredValueToSecondList(s32 a, f32 b) {
    f32 sq = b * b;
    ActorCode2ARings *rings = &g_actorCode2ARings.sets[1];

    rings->radiusSq[rings->count] = sq;
    rings->count++;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` squared to ring set 0 of g_actorCode2ARings. `a` is unused.
 * Mode 0 of the OpForwardTwoValuesSwitch1 script op.
 */
void AppendSquaredValueToFirstList(s32 a, f32 b) {
    g_actorCode2ARings.sets[0].radiusSq[g_actorCode2ARings.sets[0].count] = b * b;
    g_actorCode2ARings.sets[0].count++;
}
