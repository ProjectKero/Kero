#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8008EA04(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002CDA0
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void MaybeForwardParams3_6(ActorEventRecord *dest, s32 *list) {
    fn_8008EA04(list[-3], list[-2], *(f32 *) &list[-1]);
}
