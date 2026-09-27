#ifndef _GAME_ACTORMARKERQUEUE
#define _GAME_ACTORMARKERQUEUE

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"

/* Actor markers queued this frame (Scene.markerQueue) and the one-item
 * draw list FlushActorMarkerQueue draws them with. */
typedef struct ActorMarkerQueue {
    DrawItemRecord record;  /* 0x00 - record.unk8 caches the marker texture */
    DrawItemList list;      /* 0x28 - list.items = &record */
    void *vertexArray;      /* 0x4C - CreateIndexedElementArray, made on first flush */
    s32 count;              /* 0x50 */
    s32 capacity;           /* 0x54 */
    void *nodes[1];         /* 0x58 - really `capacity` nodes */
} ActorMarkerQueue;

ActorMarkerQueue *AllocActorMarkerQueue(s32 capacity);
void ResetActorMarkerQueue(ActorMarkerQueue *queue);
ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue);
void QueueActorMarkerNode(ActorMarkerQueue *queue, void *node);
void FlushActorMarkerQueue(ActorMarkerQueue *queue);

#endif
