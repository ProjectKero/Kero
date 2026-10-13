#include <dolphin/types.h>
#include "game/GetStreamBufferLimit.h"

/**
 * @note Address: 0x8012EAD8
 * @note Size: 0x8
 *
 * How many bytes of the file a stream slot's reads may reach: the whole
 * file size, used to size the buffer that holds it.
 * @note Match: 100%
 */
u32 GetStreamBufferLimit(StreamBuffer *slot) {
    return slot->limit;
}
