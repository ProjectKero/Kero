#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 MaybeCheckAndMarkSlotFlag(void *ctx, s32 unused2, s32 unused3);

/**
 * @note Address: 0x8002B640
 * @note Size: 0x2C
 *
 * True 100%. Forwards 1 argSlots value to MaybeCheckAndMarkSlotFlag,
 * discarding its return value. Retail passes 2 extra always-zero
 * arguments the callee doesn't read - MaybeCheckAndMarkSlotFlag's real
 * signature has 3 params, not the 1 its own file currently declares
 * (that extern needs updating to match). This is the
 * previously-unidentified 0x8002B658 caller mentioned in
 * game/CheckAndMarkSlotFlag.c's doc comment.
 */
void MaybeForwardOneValue1(ActorEventRecord *dest, s32 *list) {
    MaybeCheckAndMarkSlotFlag((void *) list[-1], 0, 0);
}
