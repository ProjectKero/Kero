#ifndef GAME_ACTORPOOL_H
#define GAME_ACTORPOOL_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"

struct ShapeTable;

/* The scene's actor pool (Scene.actorPool, AllocActorPool(0x400)):
 * a header, then `capacity` 0x80-byte actor slots. AllocActorSlot takes a
 * freed slot first, else the next never-used one. */
typedef struct ActorPool {
    struct ShapeTable *shapeTable; /* 0x0: set by SetActorPoolShapeTable */
    s32 capacity;                  /* 0x4 */
    s32 highWater;                 /* 0x8: slots handed out so far */
    Actor *freeList;               /* 0xC: freed slots, linked through Actor.listNext */
    Actor slots[1];                /* 0x10, `capacity` of them */
} ActorPool;

struct ActorPool *AllocActorPool(s32 count);

Actor *AllocActorSlot(ActorPool *pool);

struct ActorPool;

void ReleaseAllPoolNodesInArray(struct ActorPool *ctx);

void ReleaseActor(ActorPool *actorPool, Actor *node);

/* Called with each pool node ReleaseActor or ReleaseAllPoolNodesInArray
 * frees, before the free. */
typedef void (*PoolNodeReleaseFunc)(void *node);

extern PoolNodeReleaseFunc g_poolNodeReleaseHook;

void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook);

struct Actor;

/* Produces the 8 world-space corners of a Actor's own local AABB -
 * see BuildNodeWorldAabbCorners's own doc comment. Shared by 2 real
 * callers that used to each hand-copy their own separate extern for it. */
void BuildNodeWorldAabbCorners(Vec *out, struct Actor *node, Mtx44 scratch);

s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes);
struct SceneView;
s32 ClassifyNodeWorldAabbCorners(struct SceneView *view, Actor *node, s32 planeCount, Plane *planes);
void BuildAabbCorners(Vec *dest, Vec *min, Vec *max, Mtx44 mtx);
void ResolveNodeAabb(struct Actor *node, Vec *outMin, Vec *outMax);

#endif
