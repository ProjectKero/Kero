#include <dolphin/types.h>
#include "game/NopCluster_8000B678.h"

/**
 * @note Address: 0x8000B678
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * A no-op that takes a pad (UpdateLevelStateStrokePlay passes each player's).
 */
void Nop_8000B678(PadSlot *pad) {
}

/**
 * @note Address: 0x8000B67C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * A second pad no-op, like Nop_8000B678.
 */
void Nop_8000B67C(PadSlot *pad) {
}
