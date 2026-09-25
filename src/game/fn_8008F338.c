#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_8008F338.h"

/**
 * @note Address: 0x8008F338
 * @note Size: 0x38
 * @note Match: 45.71% (fuzzy)
 *
 * Appends `pos` into a 0xc-byte-stride circular buffer inside `a`'s own
 * +0x74 extra-data substruct: reads the substruct's own +0x2b s8
 * counter, increments and stores it back, then writes `pos.x/y/z` into
 * the substruct's own `+0x60 + (s8)counter*0xc` entry - a real
 * position-history ring buffer, same class as the already-landed
 * game/MaybeAppendActorHistoryEntry.c (different sub-struct/counter).
 * Was previously unclaimed; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F338(s32 a, Vec *pos) {
    u8 *ctx = *(void **) ((u8 *) a + 0x74);
    s8 index = *(s8 *) (ctx + 0x2b);
    u8 *entry;

    *(s8 *) (ctx + 0x2b) = index + 1;

    entry = ctx + index * 0xc;
    *(f32 *) (entry + 0x60) = pos->x;
    *(f32 *) (entry + 0x64) = pos->y;
    *(f32 *) (entry + 0x68) = pos->z;
}
