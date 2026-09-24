#include <dolphin/types.h>
#include "game/SetWidgetEntryFlags.h"

/**
 * @note Address: 0x800BC450
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Real signature `s32 SetWidgetEntryFlags(void *obj, s32 index, u32 flagBits)`.
 * Shared "widget entry array" utility (0xC-byte-stride entries at
 * `obj+0x44`, count byte at `obj+0xC`, secondary "flagged count" byte at
 * `obj+0xD` - see game/AppendWidgetEntry.c's own append counterpart for the
 * full array layout). Returns 0 immediately if `index >= obj's current
 * count` (out of range); otherwise applies individual bits of `flagBits`
 * to the target entry's own +4 flags byte (`0x20000000`/`0x80000000`/
 * `0x40000000` CLEAR bits `0x01`/`0x02`/`0x08` respectively; plain bits
 * `0x01`/`0x02`/`0x04`/`0x08` SET the same-numbered bits), then
 * recomputes `obj+0xD` by rescanning every current entry's own +4 flags
 * byte, counting how many DON'T have bit `0x04` set, and returns 1.
 */
s32 SetWidgetEntryFlags(void *obj, s32 index, u32 flagBits) {
    u8 *base = (u8 *) obj;
    s32 count = base[0xC];
    u8 *entry;

    if (index < count) {
        s32 i;
        s32 flaggedCount;

        entry = base + index * 0xC + 0x44;

        if (flagBits & 0x20000000) {
            entry[4] &= ~0x05;
        }
        if (flagBits & 0x00000001) {
            entry[4] |= 0x01;
        }
        if (flagBits & 0x00000002) {
            entry[4] |= 0x02;
        }
        if (flagBits & 0x00000004) {
            entry[4] |= 0x04;
        }
        if (flagBits & 0x80000000) {
            entry[4] &= ~0x02;
        }
        if (flagBits & 0x00000008) {
            entry[4] |= 0x08;
        }
        if (flagBits & 0x40000000) {
            entry[4] &= ~0x08;
        }

        {
            u8 *scan = base;

            flaggedCount = 0;
            for (i = 0; i < base[0xC]; i++) {
                if (!(scan[0x48] & 0x04)) {
                    flaggedCount++;
                }
                scan += 0xC;
            }
        }
        base[0xD] = (u8) flaggedCount;

        return 1;
    }

    return 0;
}
