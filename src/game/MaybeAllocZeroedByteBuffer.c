#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/MaybeAllocZeroedByteBuffer.h"

/**
 * @note Address: 0x8013F0A0
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Allocates a `width*height`-byte buffer via GameHeapAlloc and
 * zeroes it on success. The first argument is completely dead - never
 * read, matching the project's other "unused leading argument"
 * forwarders.
 */
void *MaybeAllocZeroedByteBuffer(void *unused, s32 width, s32 height) {
    s32 size = height * width;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
    }
    return buf;
}
