#ifndef GAME_ACTORPOOL_H
#define GAME_ACTORPOOL_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct ShapeTable;

/* The scene's actor pool (Scene.actorPool, AllocCounted128ByteArray(0x400)):
 * a header, then `capacity` 0x80-byte actor slots. AllocActorSlot takes a
 * freed slot first, else the next never-used one. */
typedef struct ActorPool {
    struct ShapeTable *shapeTable; /* 0x0: set by SetActorPoolShapeTable */
    s32 capacity;                  /* 0x4 */
    s32 highWater;                 /* 0x8: slots handed out so far */
    Actor *freeList;               /* 0xC: freed slots, linked through Actor.freeListNext */
    Actor slots[1];                /* 0x10, `capacity` of them */
} ActorPool;

void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable);

#endif
