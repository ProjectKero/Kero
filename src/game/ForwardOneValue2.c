#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800512A8(s32 a, s32 unused1, s32 unused2);

/**
 * @note Address: 0x8002B6C8
 * @note Size: 0x2C
 *
 * True 100%. Byte-for-byte identical shape to game/ForwardOneValue1.c
 * (including the 2 always-zero unused trailing args - fn_800512A8
 * likely takes the same real 3-param signature as
 * MaybeCheckAndMarkSlotFlag), forwarding to fn_800512A8 instead.
 * Target not independently landed.
 */
void MaybeForwardOneValue2(ActorEventRecord *dest, s32 *list) {
    fn_800512A8(list[-1], 0, 0);
}
