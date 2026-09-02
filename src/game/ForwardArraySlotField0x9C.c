#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80026614
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Event-forwarder shape (owner, list) like
 * game/ActorEventForwarders.c's MaybeForwardFloatEvent1/2 - list-8 is
 * a player index, list-4 is a value. Sets that player record's own
 * +0x9C s32 field (per-player records are 0xA0 bytes each in
 * g_levelData, per game/GameState.h).
 */
typedef struct {
    u8 pad[0x9C];
    s32 field0x9C;
    u8 pad2[0xA0 - 0x9C - 4];
} PlayerRecord;

void MaybeForwardArraySlotField0x9C(void *owner, void *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    s32 index = *(s32 *) ((u8 *) list - 8);
    s32 value = *(s32 *) ((u8 *) list - 4);
    records[index].field0x9C = value;
}
