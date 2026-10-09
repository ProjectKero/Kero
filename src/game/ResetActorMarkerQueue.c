#include <dolphin/types.h>
#include <string.h>
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"
#include "doom/z_zone.h"
#include "game/IndexedElementArray.h"

/**
 * @note Address: 0x800AE1B8
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Frees the queue's vertex array and forgets its cached texture and
 * queued markers.
 */
void ResetActorMarkerQueue(ActorMarkerQueue *queue) {
    if (queue->vertexArray != NULL) {
        FreeIndexedElementArray(queue->vertexArray);
        queue->vertexArray = NULL;
    }
    queue->record.unk8 = -1;
    queue->count = 0;
}
