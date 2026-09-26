#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/fn_8012D754.h"
#include "game/ResetResourceSlotToUnloaded.h"

static inline u8 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

/**
 * @note Address: 0x8012D744
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Zeroes a sub-object's own +4/+0xC fields. One of several per-field
 * releasers MaybeResetActorManager.c calls (`fn_8012D744(base->field0x50)`)
 * - real sub-object type/field roles unconfirmed.
 */
void fn_8012D744(s32 *arg0) {
    arg0[1] = 0;
    arg0[3] = 0;
}

/**
 * @note Address: 0x8012D754
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Allocates
 * a `count*0xC4+0x14`-byte buffer via GameHeapAlloc and zeroes it; on
 * success, stores `count` at +0, `count*4` at +8, and a pointer to a
 * secondary, packed `count`-element array at +0x10 - it sits right
 * after a primary `count`-element (0x24-byte stride) array, at
 * `buf + count*0x24 + 0x14`, so the combined primary+secondary stride
 * per element is exactly 0xC4 bytes. Sole caller is
 * game/InitActorManager.c (`fn_8012D754(0x200)`, stored at
 * g_actorManager+0x50), same allocator shape/field-role convention as
 * game/AllocCounted64ByteArray.c's own sibling allocators. Real
 * struct/field names unconfirmed.
 */
void *fn_8012D754(s32 count) {
    s32 size = count * 0xC4 + 0x14;
    u8 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) buf = count;
        *(s32 *) (buf + 8) = count * 4;
        *(void **) (buf + 0x10) = buf + count * 0x24 + 0x14;
    }
    return buf;
}

/**
 * @note Address: 0x8012D7D0
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Resets a g_resourceSlotTable-style resource slot's own +4/+8 fields back to
 * the -1 "not yet loaded" sentinel. Called from fn_800B9B20 (resets every
 * slot in the g_resourceSlotTable table) and ResetResourceRecordManager (resets
 * a released manager's own cached slot-0 pointer).
 */
void ResetResourceSlotToUnloaded(s32 *arg0) {
    arg0[1] = -1;
    arg0[2] = -1;
}
