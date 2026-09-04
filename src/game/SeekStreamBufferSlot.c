#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"

/**
 * @note Address: 0x8012EB44
 * @note Size: 0x90
 *
 * `fseek`-shaped stream repositioning for one of game/fn_8012E70C.c's
 * StreamBuffer slots: `whence` 0/1/2 match the standard SEEK_SET/
 * SEEK_CUR/SEEK_END meanings (any other value returns -1) - SEEK_CUR's
 * "current position" is `writePos - cachedAvail` (writePos minus
 * whatever's already been read into the cache but not yet served out,
 * confirmed via the exact same `writePos`/`cachedAvail` roles game/
 * StreamBuffer.c's own ServiceStreamBuffer and game/fn_8012E88C.c use).
 * Clamps the result to `[0, slot->limit]`, stores it as the slot's new
 * `writePos`, and resets the cache (`flag`/`cachedAvail` both zeroed -
 * `cachedReadPtr` deliberately left stale, matching every other landed
 * function in this cluster never clearing it on its own since
 * `cachedAvail == 0` alone is what gates every read of it elsewhere).
 *
 * TRUE 100% (elfutil.py rawdiff: IDENTICAL, same recovery method as
 * game/fn_8012E70C.c). No confirmed caller yet.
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
