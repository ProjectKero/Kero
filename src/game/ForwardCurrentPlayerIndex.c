#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 *
 * Event-forwarder: reads g_levelData's own +0xE byte (the current
 * player index) into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardCurrentPlayerIndex(ActorEventRecord *dest) {
    dest->result = *(u8 *) ((u8 *) g_levelData + 0xE);
}
