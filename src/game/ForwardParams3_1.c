#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeLinkRenderSlot(void *ctx, void *link, f32 scale);

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target is the already-named real MaybeLinkRenderSlot.
 */
void MaybeForwardParams3_1(ActorEventRecord *dest, s32 *list) {
    MaybeLinkRenderSlot((void *) list[-3], (void *) list[-2], *(f32 *) &list[-1]);
}
