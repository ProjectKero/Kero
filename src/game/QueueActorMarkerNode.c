#include <dolphin/types.h>
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"

/**
 * @note Address: 0x800AE184
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Bounded array-append: pushes `node` onto `queue`'s own +0x58
 * pointer array at index +0x50 (current count) if it's still below
 * the fixed capacity at +0x54, then increments +0x50. A no-op once
 * the queue is full. `queue` is g_scene->0x64. The append
 * indexes the original `void **` view of `queue` at `count + 0x16`
 * (0x16*4 == 0x58) rather than pointer-arithmetic-and-cast, since the
 * latter folds into an indexed `stwx` retail doesn't use - keep the
 * index form.
 */
void QueueActorMarkerNode(ActorMarkerQueue *queue, void *node) {
    s32 count = queue->count;

    if (count < queue->capacity) {
        queue->nodes[count] = node;
        queue->count = count + 1;
    }
}
