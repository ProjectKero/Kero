#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

/**
 * @note Address: 0x8012EB44
 * @note Size: 0x90
 * @note Match: 100% (fuzzy)
 *
 * `fseek`-shaped stream repositioning for one of the StreamBuffer
 * slots: `whence` 0/1/2 match the standard SEEK_SET/SEEK_CUR/SEEK_END
 * meanings (any other value returns -1) - SEEK_CUR's "current
 * position" is `writePos - cachedAvail`. Clamps the result to
 * `[0, slot->limit]`, stores it as the slot's new `writePos`, and
 * resets the cache (`flag`/`cachedAvail` both zeroed - `cachedReadPtr`
 * deliberately left stale, since `cachedAvail == 0` alone gates every
 * read of it elsewhere).
 */
s32 SeekStreamBufferSlot(StreamBuffer *slot, s32 offset, s32 whence) {
    s32 pos;

    switch (whence) {
        case 0:
            pos = offset;
            break;
        case 1:
            pos = offset + slot->writePos;
            if (slot->cachedAvail != 0) {
                pos -= slot->cachedAvail;
            }
            break;
        case 2:
            pos = offset + slot->limit;
            break;
        default:
            return -1;
    }

    if (pos > slot->limit) {
        pos = slot->limit;
    } else if (pos < 0) {
        pos = 0;
    }

    slot->writePos = pos;
    slot->flag = 0;
    slot->cachedAvail = 0;
    return pos;
}
