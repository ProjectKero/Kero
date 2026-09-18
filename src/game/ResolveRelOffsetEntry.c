#include <dolphin/types.h>
#include "game/ResolveRelOffsetEntry.h"

/**
 * @note Address: 0x80135074
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Resolves one entry of a relative-offset table into an absolute
 * address: `base` points to a struct whose own +0x8 field holds the
 * table's base pointer; `index` selects a 4-byte signed offset from
 * that table, which is added to the table's own base to produce the
 * final address (the classic base-relative jump/dispatch-table
 * idiom). Kept as `s32` params/return (not `void*`) to match every
 * one of its 10 real call sites, all of which already treat the
 * result as a plain integer (adding small constants to it) - several
 * of those callers are already byte-exact `Matching` files, so the
 * signature is deliberately NOT changed to avoid any risk of
 * regressing them. Real purpose of the table itself (an event/
 * animation dispatch table, a per-actor-class handler table, etc.)
 * not independently confirmed - named generically. Confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_80134AC8_text.s).
 * Called from game/ActorSpawnQueue.c/ActorSpawnQueueB.c and 8
 * already-landed `Matching` sweep_* files. Not yet independently
 * byte-diffed against retail.
 */
s32 ResolveRelOffsetEntry(s32 base, s32 index) {
    u8 *table = *(u8 **) (base + 8);
    return (s32) (table + *(s32 *) (table + index * 4));
}
