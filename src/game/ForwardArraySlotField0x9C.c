#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80026614
 * @note Size: 0x1C
 *
 * true 100% - real struct-array subscript (see game/GameState.h's
 * PlayerRecord; the fact this fixes MWCC's addressing-mode codegen is
 * itself evidence retail declared g_levelData's per-player array as
 * this typed array, not raw bytes - see
 * kero_indexed_load_store_plateau memory). Event-forwarder shape
 * (owner, list) like game/ActorEventHandlerCluster_8002DC24.c's
 * OpForwardFloatEvent1/2 - list-8 is a player index, list-4 is a
 * value. Sets that player record's own +0x9C s32 field.
 */
void MaybeForwardArraySlotField0x9C(void *owner, void *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    s32 index = *(s32 *) ((u8 *) list - 8);
    s32 value = *(s32 *) ((u8 *) list - 4);
    records[index].field0x9C = value;
}
