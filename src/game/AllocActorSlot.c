#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"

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
Actor *AllocActorSlot(void *pool) {
    u8 *p = (u8 *) pool;
    Actor *slot = NULL;
    Actor *freed = *(Actor **) (p + 0xC);

    if (freed != NULL) {
        slot = freed;
        *(void **) (p + 0xC) = freed->freeListNext;
    } else {
        s32 highWater = *(s32 *) (p + 8);
        if (highWater < *(s32 *) (p + 4)) {
            slot = (Actor *) (p + (highWater << 7) + 0x10);
            *(s32 *) (p + 8) = highWater + 1;
        }
    }

    if (slot != NULL) {
        memset(slot, 0, 0x80);
        slot->subtype = 0xFF;
        slot->scale.x = 1.0f;
        slot->scale.y = 1.0f;
        slot->scale.z = 1.0f;
        slot->rot[0][0] = 1.0f;
        slot->rot[0][1] = 0.0f;
        slot->rot[0][2] = 0.0f;
        slot->rot[1][0] = 0.0f;
        slot->rot[1][1] = 1.0f;
        slot->rot[1][2] = 0.0f;
        slot->rot[2][0] = 0.0f;
        slot->rot[2][1] = 0.0f;
        slot->rot[2][2] = 1.0f;
        slot->poolBackLink = pool;
    }

    return slot;
}
