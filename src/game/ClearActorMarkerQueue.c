#include <dolphin/types.h>
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"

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
