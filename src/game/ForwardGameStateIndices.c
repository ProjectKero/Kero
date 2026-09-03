#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80025D70
 * @note Size: 0xC
 *
 * Event-forwarder: stores g_prevGameStateIndex into dest->result.
 * Reached only through g_actorInitValueHandlers. True 100%. Graduated
 * out of the sweep pile as one unit with its sibling below.
 */
void MaybeForwardPrevGameStateIndex(ActorEventRecord *dest) {
    dest->result = (s32) g_prevGameStateIndex;
}

/**
 * @note Address: 0x80025D7C
 * @note Size: 0xC
 *
 * Sibling of MaybeForwardPrevGameStateIndex above (retail-contiguous,
 * byte-identical shape): stores g_gameStateIndex instead. True 100%.
 */
void MaybeForwardGameStateIndex(ActorEventRecord *dest) {
    dest->result = (s32) g_gameStateIndex;
}
