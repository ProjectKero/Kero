#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocCounted128ByteArray.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x80+0x10`-byte buffer via Z_Malloc, zeroes
 * it, and on success stores `count` at offset 4 (unlike its siblings,
 * which store it at offset 0).
 */
static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Match: 100%
 */
void *AllocCounted128ByteArray(s32 count) {
    s32 size = (count << 7) + 0x10;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        ((ActorPool *) buf)->capacity = count; /* the array is an ActorPool */
    }
    return buf;
}
