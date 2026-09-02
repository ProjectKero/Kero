#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C074;
extern void fn_800ABE58(void *a, s32 b, s32 c);

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards lbl_8029C074
 * itself (the raw pointer, not a dereferenced field) plus 2 argSlots
 * values to a 3-arg target, no result stored. Target not independently
 * landed.
 */
void MaybeForwardGlobalTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_800ABE58(lbl_8029C074, list[-2], list[-1]);
}
