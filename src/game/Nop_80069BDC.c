#include <dolphin/types.h>

/**
 * @note Address: 0x80069BDC
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub (a bare `blr`). Confirmed caller is game/
 * ActorEventHandlerCluster_8002AC68.c's Thunk_8002AD0C, which computes
 * and passes 3 real arguments here (all discarded) - an
 * event-forwarder that is observably a no-op in retail too. Signature
 * matched to that caller's own real 3-arg shape (the caller's own
 * bytes prove it sets up 3 real arguments before this exact `bl`) -
 * this function's own body can't prove the argument count either way
 * (ignoring 0 vs 3 args compiles identically), same class as
 * game/ForwardVoidCallToGetSoundModeByte.c's Nop_800CD024. True 100%.
 * Graduated out of the sweep pile.
 */
void Nop_80069BDC(s32 a, s32 b, s32 c) {
}
