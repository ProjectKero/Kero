#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002AB8C
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Sibling of MaybeForwardArraySlotField0x9C - same (owner, list)
 * event-forwarder shape and g_levelData per-player records (stride
 * 0xA0), but sets that player record's own +0x94 byte field instead.
 */
typedef struct {
    u8 pad[0x94];
    u8 field0x94;
    u8 pad2[0xA0 - 0x94 - 1];
} PlayerRecord;

void MaybeForwardArraySlotField0x94(void *owner, void *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    s32 index = *(s32 *) ((u8 *) list - 8);
    s32 value = *(s32 *) ((u8 *) list - 4);
    records[index].field0x94 = (u8) value;
}
