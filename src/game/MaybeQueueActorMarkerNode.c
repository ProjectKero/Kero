#include <dolphin/types.h>
#include "game/MaybeQueueActorMarkerNode.h"

/**
 * @note Address: 0x800AE184
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Bounded array-append: pushes `node` onto `queue`'s own +0x58
 * pointer array at index +0x50 (current count) if it's still below
 * the fixed capacity at +0x54, then increments +0x50. A no-op once
 * the queue is full. `queue` is g_actorManager->0x64. The append
 * indexes the original `void **` view of `queue` at `count + 0x16`
 * (0x16*4 == 0x58) rather than pointer-arithmetic-and-cast, since the
 * latter folds into an indexed `stwx` retail doesn't use - keep the
 * index form.
 */
void MaybeQueueActorMarkerNode(s32 a, void *b) {
    u8 *queue = (u8 *) a;
    s32 count = *(s32 *) (queue + 0x50);

    if (count < *(s32 *) (queue + 0x54)) {
        void **elems = (void **) queue;
        elems[count + 0x16] = b; /* 0x16*4 == 0x58 */
        *(s32 *) (queue + 0x50) = count + 1;
    }
}
