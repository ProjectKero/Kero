#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocStreamBuffer.h"

/**
 * @note Address: 0x8012E504
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zeroes a 0x3008-byte buffer via GameHeapAlloc+memset,
 * returning NULL on allocation failure without touching memset.
 */
void *AllocStreamBuffer(void) {
    void *buffer;

    buffer = GameHeapAlloc(0x3008);
    if (buffer != NULL) {
        memset(buffer, 0, 0x3008);
    }
    return buffer;
}
