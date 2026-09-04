#include <dolphin/types.h>

/**
 * @note Address: 0x8007D640
 * @note Size: 0x4
 *
 * Real no-op stub. Called (with no arguments) by Thunk_8002D6E0
 * (game/ActorEventHandlerCluster_8002D488.c), itself sandwiched among the
 * g_actorInitValueHandlers-adjacent ForwardXXX wrapper cluster around
 * 0x8002D5xx-0x8002D7xx. True 100%. Graduated out of the sweep pile.
 */
void Nop_8007D640(void) {
}
