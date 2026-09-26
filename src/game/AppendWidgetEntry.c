#include <dolphin/types.h>
#include "game/AppendWidgetEntry.h"

/**
 * @note Address: 0x800BC53C
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Real signature `s32 AppendWidgetEntry(void *obj, s16 id, s32 value, u8 flags)`.
 * "Widget entry array" append utility - ~46 real call sites project-wide.
 * `obj`'s own 0xC-byte-stride entry array (base `obj+0x44`, up to 16
 * entries, current count byte at `obj+0xC`, secondary "flagged count"
 * byte at `obj+0xD` - see game/SetWidgetEntryFlags.c's own per-entry flag setter
 * for the same array) - appends one new entry: `entry[0..3]=0` (a real
 * zero-init, distinct field from the flags below), `entry[4]=flags`,
 * `entry[6..7]=id`, `entry[8..0xB]=value`, increments `obj`'s own count
 * byte, and (only if the new entry's own flags byte does NOT have bit
 * 0x04 set) also increments `obj+0xD`'s secondary flagged-count byte
 * (same bit/polarity as game/SetWidgetEntryFlags.c's own rescan). Returns the
 * new entry's own index (the array's PRE-increment count), or -1 if the
 * array was already full (count >= 16, entry not written at all).
 */
s32 AppendWidgetEntry(void *obj, s16 id, char *text, u8 flags) {
    u8 *base = (u8 *) obj;
    u32 count = base[0xC];
    u8 *entry;

    if (count < 0x10) {
        entry = base + count * 0xC + 0x44;
        base[0xC] = (u8) (count + 1);

        *(s16 *) (entry + 6) = id;
        *(char **) (entry + 8) = text;
        entry[4] = flags;
        *(s32 *) (entry + 0) = 0;

        if (!(entry[4] & 0x04)) {
            base[0xD] = (u8) (base[0xD] + 1);
        }

        return (s32) base[0xC] - 1;
    }

    return -1;
}
