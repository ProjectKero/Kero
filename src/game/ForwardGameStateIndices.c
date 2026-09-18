#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80025D70
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Event-forwarder: stores g_prevGameStateIndex into dest->result.
 * Reached only through g_actorEventOpcodeTable.
 */
void MaybeForwardPrevGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_prevGameStateIndex;
}

/**
 * @note Address: 0x80025D7C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Sibling of MaybeForwardPrevGameStateIndex above (retail-contiguous,
 * byte-identical shape): stores g_gameStateIndex instead.
 */
void MaybeForwardGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_gameStateIndex;
}
