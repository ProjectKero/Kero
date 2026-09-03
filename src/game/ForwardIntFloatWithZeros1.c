#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeInitActorSubStateType3(void *ctx, f32 value, s32 arg1, s32 arg2);

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 1 int and 1
 * float argSlots value (float in 2nd position) to
 * MaybeInitActorSubStateType3 with 2 hardcoded-zero trailing arguments
 * (same always-zero-arg ABI pattern as game/CheckAndMarkSlotFlag.c).
 */
void MaybeForwardIntFloatWithZeros1(ActorEventRecord *dest, s32 *list) {
    MaybeInitActorSubStateType3((void *) list[-2], *(f32 *) &list[-1], 0, 0);
}
