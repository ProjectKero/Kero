#include <dolphin/types.h>
#include "game/Nop_800AA830.h"

/**
 * @note Address: 0x800AA830
 * @note Size: 0x4
 * @note Match: 100.00% (fuzzy)
 *
 * Real no-op stub. Confirmed caller is game/RenderSlotItems.c, which
 * calls this (with 3 arguments, all discarded) when a record's flags
 * bit 3 is set, instead of the sibling DrawShapePrimitiveWithVertices handler used
 * otherwise.
 */
void Nop_800AA830(CollisionNode *node, void *item, void *vertices) {
}
