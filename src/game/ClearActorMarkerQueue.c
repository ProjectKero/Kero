#include <dolphin/types.h>
#include "game/ActorMarkerQueue.h"

/**
 * @note Address: 0x800AE1AC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Empties the queue (returning it).
 */
ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue) {
    queue->count = 0;
    return queue;
}
