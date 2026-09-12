#include <dolphin/types.h>
#include <string.h>
#include "game/ClearStreamBuffer.h"

/**
 * @note Address: 0x8012E4DC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Zeroes a 0x3008-byte buffer.
 */
void MaybeClearStreamBuffer(void *buffer) {
    memset(buffer, 0, 0x3008);
}
