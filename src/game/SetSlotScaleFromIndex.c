#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/MaybeSetSlotScaleFromIndex.h"

/**
 * @note Address: 0x80028108
 * @note Size: 0x30
 * @note Match: 91.67% (11/12 instructions)
 *
 * Same list-node-back-link convention as OpQueueActorSpawnA/B: writes
 * `stack`'s own field -4 (an int index), converted to float, into `ctx`'s own
 * +0x10 field. The only diff is the int-to-float magic-constant pooling
 * gap, same accepted class as game/FloatSplitUtil.c.
 */
void MaybeSetSlotScaleFromIndex(ActorEventRecord *ctx, void *stack) {
    *(f32 *) ((u8 *) ctx + 0x10) = (f32) *(s32 *) ((u8 *) stack - 4);
}
