#include <dolphin/types.h>

/**
 * @note Address: 0x80069BDC
 * @note Size: 0x4
 *
 * Real no-op stub. Confirmed caller is game/ForwardLevelDataOffset0x808ViaNop.c's
 * Thunk_8002AD0C, which computes and passes 3 arguments here (all
 * discarded) - an event-forwarder that is observably a no-op in
 * retail too. True 100%. Graduated out of the sweep pile.
 */
void Nop_80069BDC(void) {
}
