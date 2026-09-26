#include <dolphin/types.h>
#include "game/GetIndirectArrayField0x8.h"
#include "game/GetStride0xCArrayElementAddress.h"

/**
 * @note Address: 0x800B9B10
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Computes the address of a resource-slot table element:
 * `g_resourceSlotTable + index*0xC`. Callers pass constant indices 0, 1 and 5
 * (AllocPadTriggerPopupRecord, CourseSelectStateInit,
 * ActorEventHandlerCluster_80029FFC).
 */
u8 *fn_800B9B10(s32 index) {
    return g_resourceSlotTable + (index * 0xC);
}
