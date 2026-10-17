#include "game/ActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"

/**
 * @note Address: 0x800AE1AC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Empties the queue (returning it).
 */
ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue) {
    queue->count = 0;
    return queue;
}
