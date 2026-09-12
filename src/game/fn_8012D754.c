#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/fn_8012D754.h"

static inline u8 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

/**
 * @note Address: 0x8012D754
 * @note Size: 0x7C
 *
 * First-time decompile of a previously fully-unclaimed gap. Allocates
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
