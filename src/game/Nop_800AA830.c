#include <dolphin/types.h>

/**
 * @note Address: 0x800AA830
 * @note Size: 0x4
 *
 * Real no-op stub. Confirmed caller is game/RenderSlotItems.c, which
 * calls this (with 3 arguments, all discarded) when a record's flags
 * bit 3 is set, instead of the sibling fn_800AA834 handler used
 * otherwise. True 100%. Graduated out of the sweep pile.
 */
void Nop_800AA830(void) {
}
