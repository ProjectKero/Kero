#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C074;
extern void fn_800ABE98(void *a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002CE7C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards lbl_8029C074
 * itself (the raw pointer, not a dereferenced field) plus 3 argSlots
 * values to a 4-arg target, no result stored. Target not independently
 * landed.
 */
void MaybeForwardGlobalThreeValues1(ActorEventRecord *dest, s32 *list) {
    fn_800ABE98(lbl_8029C074, list[-3], list[-2], list[-1]);
}
