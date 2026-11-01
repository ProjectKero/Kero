#ifndef GAME_ACTORMARKERQUEUE_H
#define GAME_ACTORMARKERQUEUE_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/IndexedElementArray.h"
#include "game/Actor.h"

/* Actor markers queued this frame (Scene.markerQueue) and the one-item
 * draw list FlushActorMarkerQueue draws them with. */
typedef struct ActorMarkerQueue {
    DrawItemRecord record;  /* 0x00 - record.texIndex caches the marker texture */
    DrawItemList list;      /* 0x28 - list.items = &record */
    void *vertexArray;      /* 0x4C - CreateIndexedElementArray, made on first flush */
    s32 count;              /* 0x50 */
    s32 capacity;           /* 0x54 */
    void *nodes[1];         /* 0x58 - really `capacity` nodes */
} ActorMarkerQueue;

void FlushActorMarkerQueue(ActorMarkerQueue *queue);

void DrawActorMarkerGeometry(IndexedElementArray *faces, Actor *node, f32 scale);

ActorMarkerQueue *AllocActorMarkerQueue(s32 capacity);

ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue);

void QueueActorMarkerNode(ActorMarkerQueue *queue, Actor *node);

void ResetActorMarkerQueue(ActorMarkerQueue *queue);

#endif
