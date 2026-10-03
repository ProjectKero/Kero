#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "game/OpForwardArraySlotField0x94.h"

/**
 * @note Address: 0x8002AB8C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of ForwardArraySlotField0x9C - same (owner, list)
 * event-forwarder shape and g_levelData per-player records, but sets
 * that player record's own +0x94 byte field instead. Reached only
 * through g_actorEventOpcodeTable, entry 333 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpForwardArraySlotField0x94(ActorEventRecord *owner, void *stack) {
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelData->playerStates[index].field80 = (u8) value;
}
