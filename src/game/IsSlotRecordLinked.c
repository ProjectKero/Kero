#include <dolphin/types.h>
#include "game/SlotRecord.h"

/**
 * @note Address: 0x8011D548
 * @note Size: 0x20
 *
 * First-time decompile of a previously fully-unclaimed gap. Real 1-arg
 * signature (s32 index) already confirmed via dsp/fn_80107990.c's own
 * real caller/header. Returns `g_slotRecords[index].linked != 0` as a
 * branchless 0/1 boolean (the same `neg|or,srwi` normalize idiom used
 * project-wide).
 *
 * TRUE 100%.
 */
u32 IsSlotRecordLinked(s32 index) {
    return g_slotRecords[index].linked != 0;
}
