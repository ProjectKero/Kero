#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80028D54
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Uses list[-3] as a raw
 * actor pointer (not going through `dest`): writes 2 float argSlots
 * values into its own +0x74 sub-struct's +0x10/+0x14 fields, then
 * zeroes 4 u16 fields at +0x1C/+0x1E/+0x18/+0x1A (in that order, to
 * match retail's exact instruction order). Real struct/field names
 * unconfirmed.
 */
void MaybeSetActorSubStateVec2AndClearFlags(ActorEventRecord *dest, s32 *list) {
    u8 *sub = *(u8 **) ((u8 *) list[-3] + 0x74);

    *(f32 *) (sub + 0x10) = *(f32 *) &list[-2];
    *(f32 *) (sub + 0x14) = *(f32 *) &list[-1];
    *(u16 *) (sub + 0x1C) = 0;
    *(u16 *) (sub + 0x1E) = 0;
    *(u16 *) (sub + 0x18) = 0;
    *(u16 *) (sub + 0x1A) = 0;
}
