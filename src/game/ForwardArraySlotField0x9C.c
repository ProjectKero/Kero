#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "game/ForwardArraySlotField0x9C.h"

/**
 * @note Address: 0x80026614
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder shape (owner, list): list-8 is a player index,
 * list-4 is a value. Sets that player record's own +0x9C s32 field in
 * g_levelData's per-player array.
 */
void ForwardArraySlotField0x9C(ActorEventRecord *owner, void *stack) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    records[index].field0x9C = value;
}
