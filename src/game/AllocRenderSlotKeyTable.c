#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocRenderSlotKeyTable.h"

/**
 * @note Address: 0x8013BB58
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x30+0x88`-byte buffer via Z_Malloc, zeroes
 * it, and on success stores `count` at offset 0.
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Match: 100%
 */
s32 *AllocRenderSlotKeyTable(s32 count) {
    s32 size = count * 0x30 + 0x88;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
