#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800798D0(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void MaybeForwardParams3_3(ActorEventRecord *dest, s32 *list) {
    fn_800798D0(list[-3], list[-2], *(f32 *) &list[-1]);
}
