#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpClearBitFlagInRecordArray1.h"

/**
 * @note Address: 0x801351E8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Clears bit `stack[-1] &
 * 7` of byte `stack[-1] >> 3` in dest->bitFieldArray (a real, newly
 * confirmed ActorEventRecord field - see include/game/ActorEventRecord.h),
 * then stores the resulting byte value into dest->result. Uses
 * indexed lbzx/stbx naturally (a plain runtime array index, not
 * combined with any compile-time offset, so this doesn't hit the
 * indexed_load_store_plateau class).
 */
void OpClearBitFlagInRecordArray1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *bits = (u8 *) dest->bitFieldArray;
    s32 idx = stack[-1];
    u8 cleared = bits[idx >> 3] & ~(1 << (idx & 7));

    bits[idx >> 3] = cleared;
    dest->result = cleared;
}
