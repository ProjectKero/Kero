#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800511C8(s32 a, s32 b, s32 *c);

/**
 * @note Address: 0x8002B66C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 2 argSlots
 * values plus a pointer to a 3rd argSlots slot (not its value) to a
 * 3-arg target, no result stored. Target not independently landed.
 */
void MaybeForwardTwoValuesAndArrayPtr(ActorEventRecord *dest, s32 *list) {
    fn_800511C8(list[-6], list[-5], &list[-4]);
}
