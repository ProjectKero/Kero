#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C074;
extern void fn_800C6F68(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002C5FC
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Reads lbl_8029C074's
 * own +0x1C field and forwards it plus 2 argSlots values (1 int, 1
 * float) to a 3-arg target, no result stored. Target not
 * independently landed.
 */
void MaybeForwardPtrIntFloat1(ActorEventRecord *dest, s32 *list) {
    fn_800C6F68(*(s32 *) ((u8 *) lbl_8029C074 + 0x1C), list[-2], *(f32 *) &list[-1]);
}
