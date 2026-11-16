#ifndef GAME_ACTORSHADOWQUEUE_H
#define GAME_ACTORSHADOWQUEUE_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"
#include "game/IndexedElementArray.h"
#include "game/Actor.h"

/* Actors whose shadows are queued this frame (Scene.shadowQueue) and the one-item
 * draw list FlushActorShadowQueue draws them with. */
typedef struct ActorShadowQueue {
    DrawItemRecord record;  /* 0x00 - record.texIndex caches the shadow texture */
    DrawItemList list;      /* 0x28 - list.items = &record */
    struct IndexedElementArray *vertexArray;      /* 0x4C - CreateIndexedElementArray, made on first flush */
    s32 count;              /* 0x50 */
    s32 capacity;           /* 0x54 */
    struct Actor *nodes[1];       /* 0x58 - really `capacity` nodes */
} ActorShadowQueue;

void FlushActorShadowQueue(ActorShadowQueue *queue);

void DrawActorShadow(IndexedElementArray *faces, Actor *node, f32 scale);

ActorShadowQueue *AllocActorShadowQueue(s32 capacity);

ActorShadowQueue *ClearActorShadowQueue(ActorShadowQueue *queue);

void QueueActorShadow(ActorShadowQueue *queue, Actor *node);

void ResetActorShadowQueue(ActorShadowQueue *queue);

#endif
