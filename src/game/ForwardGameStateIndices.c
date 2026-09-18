#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/SetResultToGameStateIndex.h"
#include "game/SetResultToPrevGameStateIndex.h"

/**
 * @note Address: 0x80025D70
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: stores g_prevGameStateIndex into dest->result.
 * Reached only through g_actorEventOpcodeTable.
 */
void SetResultToPrevGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_prevGameStateIndex;
}

/**
 * @note Address: 0x80025D7C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sibling of SetResultToPrevGameStateIndex above (retail-contiguous,
 * byte-identical shape): stores g_gameStateIndex instead.
 */
void SetResultToGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_gameStateIndex;
}
