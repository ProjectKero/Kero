#include <dolphin/types.h>
#include "game/SlotRecord.h"

/**
 * @note Address: 0x8011D548
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Returns `g_slotRecords[index].linked != 0` as a branchless 0/1
 * boolean (the same `neg|or,srwi` normalize idiom used
 * project-wide).
 */
u32 IsSlotRecordLinked(s32 index) {
    return g_slotRecords[index].linked != 0;
}
