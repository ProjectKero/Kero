#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocCountedWordArray.h"

/**
 * @note Address: 0x8012A5C4
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*8+8`-byte buffer via Z_Malloc, zeroes it,
 * and on success stores `count` at offset 0.
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Match: 100%
 */
s32 *AllocCountedWordArray(s32 count) {
    s32 size = count * 8 + 8;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
