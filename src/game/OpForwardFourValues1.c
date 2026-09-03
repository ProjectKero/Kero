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
void OpForwardFourValues1(ActorEventRecord *dest, s32 *list) {
    fn_8006F690(ARG(s32, 4), ARG(s32, 3), ARG(s32, 2), ARG(s32, 1));
}
