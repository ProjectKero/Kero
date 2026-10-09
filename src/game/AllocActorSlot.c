#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include "game/AllocActorSlot.h"

/**
 * @note Address: 0x8012CB5C
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy)
 *
 * The fixed-size actor pool's own raw slot allocator - what
 * game/ActorTree.c's `AllocActor` calls (via g_scene+0x48) to get
 * a fresh, zeroed `Actor` (game/Actor.h, 0x80 bytes) slot. `pool` layout:
 * +0x4 = capacity, +0x8 = high-water mark (slots ever bump-allocated),
 * +0xC = free-list head (freed slots relink via their OWN
 * `Actor.freeListNext` at +0x1C, a different field from
 * `Actor.poolBackLink` at +0xC below), slots start at `pool+0x10` with
 * stride 0x80. Tries the free list first; only bump-allocates a
 * brand-new slot (advancing the high-water mark) once the free list is
 * empty, and only up to `capacity`. On success, zeroes the whole slot
 * then sets: `subtype` to a 0xFF sentinel (the same byte `AllocActor`
 * later clears to 0 for types 5/6/8 - types that DON'T reach that code
 * leave this raw 0xFF sentinel in place), a default IDENTITY 3x3 `rot`
 * matrix, a default (1,1,1)
 * `scaleX/Y/Z`, and `poolBackLink` = `pool` itself. Confirmed via
 * ground-truth disasm.
 */
Actor *AllocActorSlot(ActorPool *pool) {
    Actor *slot = NULL;
    Actor *freed = pool->freeList;

    if (freed != NULL) {
        slot = freed;
        pool->freeList = freed->freeListNext;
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
