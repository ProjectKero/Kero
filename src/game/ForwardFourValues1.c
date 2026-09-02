#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8006F690(s32 a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x80026B9C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (all int/pointer) to a 4-arg target, no result stored. Target
 * not independently landed.
 */
void MaybeForwardFourValues1(ActorEventRecord *dest, s32 *list) {
    fn_8006F690(list[-4], list[-3], list[-2], list[-1]);
}
