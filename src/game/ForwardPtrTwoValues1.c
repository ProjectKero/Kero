#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C074;
extern void fn_800A62B4(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x80028A54
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Reads lbl_8029C074's
 * own +0x58 field (same field as game/ForwardPoolFieldToArrayCopy.c)
 * and forwards it plus 2 argSlots values to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void MaybeForwardPtrTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_800A62B4(*(s32 *) ((u8 *) lbl_8029C074 + 0x58), list[-2], list[-1]);
}
