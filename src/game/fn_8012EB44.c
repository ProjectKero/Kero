#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* Same struct game/fn_8012E88C.c's own StreamBuffer - see that file's
 * own comment for field-role confirmation. Kept as a separate local
 * definition here too, same reasoning as game/fn_8012E70C.c. */
typedef struct StreamBuffer {
    DVDCommandBlock block; /* 0x00 */
    u8 unk_30[4];
    u32 limit;         /* 0x34 */
    u8 unk_38[8];
    u32 writePos;       /* 0x40 */
    u8 *cachedReadPtr;   /* 0x44 */
    u16 cachedAvail;      /* 0x48 */
    u16 flag;              /* 0x4A */
    u8 unk_4C[0x14];
    u8 data[0x800];         /* 0x60 */
} StreamBuffer; /* size 0x860 */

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
s32 fn_8012EB44(StreamBuffer *slot, s32 offset, s32 whence) {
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
