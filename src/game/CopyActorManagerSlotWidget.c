#include <dolphin/types.h>
#include <string.h>
#include "game/CopyActorManagerSlotWidget.h"

/**
 * @note Address: 0x800ABE58
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Copies one player slot's per-actor-manager widget sub-struct
 * (`pool + slot*0x3A0 + 0x70`, the same 0x3A0-byte-stride, 4-slot layout
 * game/InitActorManager.c's own top comment establishes) from `srcSlot`
 * into `destSlot`.
 */
void CopyActorManagerSlotWidget(void *pool, s32 destSlot, s32 srcSlot) {
    memcpy((u8 *) pool + destSlot * 0x3A0 + 0x70, (u8 *) pool + srcSlot * 0x3A0 + 0x70, 0x3A0);
}
