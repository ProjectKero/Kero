#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012E504
 * @note Size: 0x44
 *
 * TRUE 100%. Allocates and zeroes a 0x3008-byte buffer via
 * GameHeapAlloc+memset, returning NULL on allocation failure without
 * touching memset. Same 0x3008 size as the address-contiguous
 * MaybeClearStreamBuffer (game/ClearStreamBuffer.c) and next to the
 * already-named ServiceStreamBuffer - naming follows that family.
 */
void *MaybeAllocStreamBuffer(void) {
    void *buffer;

    buffer = GameHeapAlloc(0x3008);
    if (buffer != NULL) {
        memset(buffer, 0, 0x3008);
    }
    return buffer;
}
