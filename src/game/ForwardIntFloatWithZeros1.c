#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80087844(s32 a, f32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 1 int and 1
 * float argSlots value (float in 2nd position) to a 4-arg target with
 * 2 hardcoded-zero trailing arguments (same always-zero-arg ABI
 * pattern as game/CheckAndMarkSlotFlag.c). Target not independently
 * landed.
 */
void MaybeForwardIntFloatWithZeros1(ActorEventRecord *dest, s32 *list) {
    fn_80087844(list[-2], *(f32 *) &list[-1], 0, 0);
}
