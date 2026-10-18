#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocActorPool.h"
#include "game/ActorPool.h"
#include <stddef.h>
#include "game/ReleaseAllPoolNodesInArray.h"
#include "game/SetPoolNodeReleaseHook.h"
#include "game/Actor.h"
#include "game/AllocActorSlot.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"

static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Allocates a `count*0x80+0x10`-byte buffer via Z_Malloc, zeroes
 * it, and on success stores `count` at offset 4 (unlike its siblings,
 * which store it at offset 0).
 */
void *AllocActorPool(s32 count) {
    s32 size = (count << 7) + 0x10;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        ((ActorPool *) buf)->capacity = count; /* the array is an ActorPool */
    }
    return buf;
}

/**
 * @note Address: 0x8012CC30
 * @note Size: 0xCC
 * @note Match: 100%
 *
 * Iterates ctx's own fixed-stride (0x80-byte) node array (base at ctx+0x10,
 * count at ctx+8) and, for each node whose +0x16 "in use" flag is set, runs
 * the same release logic as ReleaseActor's inner branch (see
 * game/ReleaseActor.c): calls the optional g_poolNodeReleaseHook, frees
 * the node's own +0x74 sub-object via Z_Free unless the node's +0x10
 * flags word has its top bit set, clears +0x16, pushes the node onto its own
 * +0xC pool's freelist - but WITHOUT UnpoolActor's list-removal step and
 * WITHOUT ReleaseActor's "node has children" (+8) skip-check, since
 * this bulk-releases every node in the array unconditionally rather than
 * removing one live node from a list. Finishes by zeroing ctx's own +8
 * (count) and +0xC fields. Found via a batch scan of gaps around the
 * AllocCounted*Array cluster. CONFIRMED (via InitScene/
 * ResetScene) this `ctx` IS game/AllocActorPool.c's
 * own returned buffer - specifically g_scene+0x48, the real actor pool
 * ActorTree pulls slots from - not a different struct: that
 * allocator's own `count` store at +4 is the array's fixed CAPACITY (0x400
 * here), while this function's own +8 is a separate, independently-tracked
 * live-count that starts at 0 and only grows as actors are allocated - the 2
 * fields don't collide, they're just different fields of the same 0x10-byte
 * header. That header's own +0 field (previously undocumented, zeroed by the
 * allocator's memset) is set by the already-landed
 * SetActorPoolShapeTable (game/SetActorPoolShapeTable.c) right after allocation to point at a companion
 * 0x200-entry word array (game/AllocShapeTable.c's own
 * g_scene+0x4C) - real purpose of that companion array still
 * unconfirmed, but it is NOT unrelated padding.
 *
 * Register-allocation gotcha (3-way r29/r30/r31 tie, more involved than the
 * usual 2-way case): MWCC assigns saved registers in descending order (r31,
 * r30, r29...) strictly by each local's first TEXTUAL occurrence in the
 * function, regardless of scope - declaring `node`/`i` in their natural order
 * at the top gave node=r31/i=r30/pool=r29 (retail wants
 * node=r29/i=r30/pool=r31); hoisting `pool` to function scope BEFORE `node`
 * (matching game/ReleaseActor.c's single-variable version of this trick)
 * only fixed pool, flipping node/i's assignment instead. Declaring all 3
 * locals at function scope in the order pool, i, node (pool's first real use
 * is textually last, i's is in the loop header, node's is in the initializer)
 * reproduces retail's exact assignment.
 */
void ReleaseAllPoolNodesInArray(void *ctx) {
    ActorPool *pool;
    s32 i;
    Actor *node = ((ActorPool *) ctx)->slots;

    for (i = 0; i < ((ActorPool *) ctx)->highWater; node++, i++) {
        if (node->type != ACTOR_TYPE_NONE) {
            pool = node->poolBackLink;

            if (g_poolNodeReleaseHook != NULL) {
                g_poolNodeReleaseHook(node);
            }
            if (node->extraData != NULL) {
                if ((node->flags & 0x80000000) == 0) {
                    Z_Free(node->extraData);
                    node->extraData = NULL;
                }
            }
            node->type = ACTOR_TYPE_NONE;
            node->listNext = pool->freeList;
            pool->freeList = node;
        }
    }
    ((ActorPool *) ctx)->highWater = 0;
    ((ActorPool *) ctx)->freeList = NULL;
}

/**
 * @note Address: 0x8012CB5C
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * The fixed-size actor pool's own raw slot allocator - what ActorTree's
 * `AllocActor` calls (via g_scene+0x48) to get a fresh, zeroed `Actor`
 * (game/Actor.h, 0x80 bytes) slot. `pool` layout: +0x4 = capacity, +0x8 =
 * high-water mark (slots ever bump-allocated), +0xC = free-list head (freed
 * slots relink via their OWN `Actor.listNext` at +0x1C, a different field
 * from `Actor.poolBackLink` at +0xC below), slots start at `pool+0x10` with
 * stride 0x80. Tries the free list first; only bump-allocates a brand-new
 * slot (advancing the high-water mark) once the free list is empty, and only
 * up to `capacity`. On success, zeroes the whole slot then sets: `subtype` to
 * a 0xFF sentinel (the same byte `AllocActor` later clears to 0 for types
 * 5/6/8 - types that DON'T reach that code leave this raw 0xFF sentinel in
 * place), a default IDENTITY 3x3 `rot` matrix, a default (1,1,1)
 * `scaleX/Y/Z`, and `poolBackLink` = `pool` itself.
 */
Actor *AllocActorSlot(ActorPool *pool) {
    Actor *slot = NULL;
    Actor *freed = pool->freeList;

    if (freed != NULL) {
        slot = freed;
        pool->freeList = freed->listNext;
    } else {
        s32 highWater = pool->highWater;
        if (highWater < pool->capacity) {
            slot = &pool->slots[highWater];
            pool->highWater = highWater + 1;
        }
    }

    if (slot != NULL) {
        memset(slot, 0, sizeof(*slot));
        slot->subtype = 0xFF;
        slot->scale.x = 1.0f;
        slot->scale.y = 1.0f;
        slot->scale.z = 1.0f;
        slot->rot[0].x = 1.0f;
        slot->rot[0].y = 0.0f;
        slot->rot[0].z = 0.0f;
        slot->rot[1].x = 0.0f;
        slot->rot[1].y = 1.0f;
        slot->rot[1].z = 0.0f;
        slot->rot[2].x = 0.0f;
        slot->rot[2].y = 0.0f;
        slot->rot[2].z = 1.0f;
        slot->poolBackLink = pool;
    }

    return slot;
}

PoolNodeReleaseFunc g_poolNodeReleaseHook;

/**
 * @note Address: 0x8012CB54
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sets the global g_poolNodeReleaseHook to `hook`. Sibling of
 * game/SetActorPool.c (same shape, different global).
 */
void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook) {
    g_poolNodeReleaseHook = hook;
}

/**
 * @note Address: 0x8012CAB0
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Every caller passes the scene's actor pool as `actorPool`, which is
 * never read: the node's own +0xC back-link names its pool. Unlinks `node` via UnpoolActor, and if
 * its "in use" flag (+0x16) was set: calls the optional
 * g_poolNodeReleaseHook, frees `node`'s own +0x74 sub-object via Z_Free
 * unless `node`'s +0x10 flags word has its top bit set, clears the +0x16
 * flag, then pushes `node` onto `node`'s own +0xC pool's freelist (head at
 * the pool's own +0xC, next-link at the freed node's own +0x1C) - a
 * DIFFERENT, simpler singly-linked-list mechanism than
 * UnpoolActor/PoolActor's owner/sibling/child-list one. The entire body
 * is skipped if `node`'s own +8 field (its child-list head, per
 * UnpoolActor/PoolActor) is non-NULL - a node with children isn't
 * released. `pool` must be declared at function scope (before `node`,
 * uninitialized, assigned later) to get retail's r30/r31 register assignment
 * - a locally-scoped declaration at its first use compiles with the two
 * swapped.
 */
void ReleaseActor(ActorPool *actorPool, Actor *node) {
    ActorPool *pool;

    if (node->child != NULL) {
        return;
    }

    UnpoolActor(node);
    if (node->type != ACTOR_TYPE_NONE) {
        pool = node->poolBackLink;

        if (g_poolNodeReleaseHook != NULL) {
            g_poolNodeReleaseHook(node);
        }
        if (node->extraData != NULL) {
            if ((node->flags & 0x80000000) == 0) {
                Z_Free(node->extraData);
                node->extraData = NULL;
            }
        }
        node->type = ACTOR_TYPE_NONE;
        node->listNext = pool->freeList;
        pool->freeList = node;
    }
}
