#include <dolphin/types.h>
#include <string.h>
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"
#include "doom/z_zone.h"

static inline ActorMarkerQueue *HeapAllocActorMarkerQueue(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x800AE208
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Allocates an empty queue for up to `capacity` markers, with its draw
 * list set up for untextured, blended marker drawing.
 */
ActorMarkerQueue *AllocActorMarkerQueue(s32 capacity) {
    s32 size = capacity * sizeof(void *) + 0x58;
    ActorMarkerQueue *queue = HeapAllocActorMarkerQueue(size);

    if (queue != NULL) {
        memset(queue, 0, size);
        queue->record.type = 2;
        queue->record.unk1 = 2;
        queue->record.unk2 = 1;
        queue->record.unk4 = 4;
        queue->record.unk5 = 2;
        queue->record.unk6 = 3;
        queue->record.unk8 = -1;
        queue->record.wrapS = GX_CLAMP;
        queue->record.wrapT = GX_CLAMP;
        queue->record.magFilt = GX_LINEAR;
        queue->record.minFilt = GX_LINEAR;
        queue->record.unk11 = 1;
        queue->record.maxAniso = GX_ANISO_2;
        queue->list.unk18 = 0xFFFFFFFF;
        queue->list.unk1C = 0x30;
        queue->list.itemCount = 1;
        queue->list.blendFactors = 0x85;
        queue->list.items = &queue->record;
        queue->capacity = capacity;
    }
    return queue;
}
