#include <dolphin/types.h>
#include "game/AppendS32RingBufferEntry.h"

/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 * @note Match: 79.38% (fuzzy)
 *
 * Appends `b` into a real 256-entry s32 ring buffer at `a`'s own `+0x74`
 * substruct's `+0x230` (indexed by a free-running byte counter at that
 * substruct's own `+0x22C`), then advances the counter.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * retail keeps the sub-struct base and the index-offset entry pointer
 * in different registers, and stores the final field via 2 separate
 * instructions (materialize entry, then an immediate-offset `stw`)
 * where this compiles a single indexed `stwx` instead; the same
 * register/addressing-mode tie class documented in game/
 * AppendTimedEventCluster_80060DE8.c.
 */
void AppendS32RingBufferEntry(s32 a, s32 b) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    s32 index = sub[0x22C];
    u8 *entry = sub + (index & 0xFF) * 4;

    sub[0x22C] = index + 1;
    *(s32 *) (entry + 0x230) = b;
}
