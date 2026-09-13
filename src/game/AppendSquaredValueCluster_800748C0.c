#include <dolphin/types.h>
#include "game/fn_800748C0.h"
#include "game/fn_800748F0.h"
#include "game/fn_80074920.h"

extern u8 lbl_80263DC8[0x24]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DC8[0x24]` - a single record (counter + 2 parallel f32[4] arrays) for fn_800748C0 below. */
extern u8 lbl_80263DEC[0x2C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DEC[0x2C]` - address-contiguous right after lbl_80263DC8, but a SEPARATE, independently-declared symbol (dtk's own boundary detection draws the line here) - holds 2 independent counter+f32[4] mini-structures, one each for fn_80074920/fn_800748F0 below. game/ActorEventHandlerCluster_8002DC24.c's own OpForwardTwoValuesSwitch1 picks between those 2 functions (passing the SAME 2 arguments to whichever one) based on a caller-side mode switch - confirming they're alternate categories of the same "append b^2" operation, not 2 fields of one shared struct. */

/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. `a` selects a record (real range
 * unconfirmed - only ever called with argSlot-derived values; `a*0x24`
 * addressing implies a real multi-record table, but only enough of
 * lbl_80263DC8 (one record's worth, 0x24 bytes) is claimed here since
 * no other caller/evidence confirms further records exist). `b` indexes
 * 2 parallel float arrays within that record (`+0x4`, `+0x14`, each
 * stride 4) - writes `c` into the first, `d` into the second, then
 * increments the record's own `+0x0` counter. Sole caller game/
 * ActorEventHandlerCluster_8002DC24.c's own MaybeForwardSpawnParams8.
 *
 * NonMatching: logic/offsets fully confirmed (raw_bytes_match shows only
 * register-number substitutions), but retail keeps the record base
 * pointer and the b-indexed slot pointer in different registers than
 * this compiles them into (a base-vs-derived-pointer swap) - tried
 * multiple expression orderings, byte-identical either way; the same
 * -O4 register-allocation tie class documented in game/
 * AppendTimedEventCluster_80060DE8.c.
 */
void fn_800748C0(s32 a, s32 b, f32 c, f32 d) {
    u8 *record = lbl_80263DC8 + a * 0x24;
    u8 *slot = record + b * 4;

    *(f32 *) (slot + 0x4) = c;
    *(f32 *) (slot + 0x14) = d;
    *(s32 *) record = *(s32 *) record + 1;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. Category 1 of the shared "append
 * b^2" operation (see this file's own top comment) - own counter+array
 * mini-structure at lbl_80263DEC's own `+0x14`. `a` is unused. Reached
 * via game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardTwoValuesSwitch1 (mode 1).
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * retail keeps the entry-address computation and the `+0x4` field store
 * as 2 separate instructions (`add`+`stfs`), this compiles them into one
 * indexed `stfsx` instead; not reproduced from any source variant tried
 * (including hoisting `b*b` into its own local, matching fn_80074920's
 * own TRUE-100% sibling shape exactly otherwise). Same addressing-mode
 * tie-break class as game/AppendTimedEventCluster_8005ACE4.c's own
 * fn_8005AD54.
 */
void fn_800748F0(s32 a, f32 b) {
    f32 sq = b * b;
    u8 *base = lbl_80263DEC + 0x14;
    u8 *entry = base + *(s32 *) base * 4;

    *(f32 *) (entry + 0x4) = sq;
    *(s32 *) base = *(s32 *) base + 1;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 *
 * Confirmed via ground-truth disasm. Category 0 of the shared "append
 * b^2" operation (see this file's own top comment) - own counter+array
 * mini-structure at lbl_80263DEC's own `+0x0`. `a` is unused. Reached
 * via game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardTwoValuesSwitch1 (mode 0).
 */
void fn_80074920(s32 a, f32 b) {
    u8 *entry = lbl_80263DEC + *(s32 *) lbl_80263DEC * 4;

    *(f32 *) (entry + 0x4) = b * b;
    *(s32 *) lbl_80263DEC = *(s32 *) lbl_80263DEC + 1;
}
