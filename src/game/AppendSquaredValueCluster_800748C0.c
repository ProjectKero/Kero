#include <dolphin/types.h>
#include "game/AppendSquaredValueToRecord.h"
#include "game/AppendSquaredValueToSecondList.h"
#include "game/AppendSquaredValueToFirstList.h"

extern u8 lbl_80263DC8[0x24]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DC8[0x24]` - a single record (counter + 2 parallel f32[4] arrays) for AppendSquaredValueToRecord below. */
extern u8 lbl_80263DEC[0x2C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DEC[0x2C]` - address-contiguous right after lbl_80263DC8, but a SEPARATE, independently-declared symbol (dtk's own boundary detection draws the line here) - holds 2 independent counter+f32[4] mini-structures, one each for AppendSquaredValueToFirstList/AppendSquaredValueToSecondList below. game/ActorEventHandlerCluster_8002DC24.c's own OpForwardTwoValuesSwitch1 picks between those 2 functions (passing the SAME 2 arguments to whichever one) based on a caller-side mode switch - confirming they're alternate categories of the same "append b^2" operation, not 2 fields of one shared struct. */

/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 * @note Match: 96.67% (fuzzy)
 *
 * Confirmed via ground-truth disasm. `a` selects a record (real range
 * unconfirmed - only ever called with argSlot-derived values; `a*0x24`
 * addressing implies a real multi-record table, but only enough of
 * lbl_80263DC8 (one record's worth, 0x24 bytes) is claimed here since
 * no other caller/evidence confirms further records exist). `b` indexes
 * 2 parallel float arrays within that record (`+0x4`, `+0x14`, each
 * stride 4) - writes `c` into the first, `d` into the second, then
 * increments the record's own `+0x0` counter. Sole caller game/
 * ActorEventHandlerCluster_8002DC24.c's own OpForwardSpawnParams8.
 *
 * NonMatching: register numbering only (the record and slot pointers swap
 * registers); writing the slot as `b * 4 + record` got rid of the other
 * differences.
 */
void AppendSquaredValueToRecord(s32 a, s32 b, f32 c, f32 d) {
    u8 *record = lbl_80263DC8 + a * 0x24;
    u8 *slot = b * 4 + record;

    *(f32 *) (slot + 0x4) = c;
    *(f32 *) (slot + 0x14) = d;
    *(s32 *) record = *(s32 *) record + 1;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Category 1 of the shared "append
 * b^2" operation (see this file's own top comment) - own counter+array
 * mini-structure at lbl_80263DEC's own `+0x14`. `a` is unused. Reached
 * via game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardTwoValuesSwitch1 (mode 1).
 *
 * The array is indexed from a base with its offset added,
 * `((f32 *) (base + 0x4))[count]`, which is what gives retail's add then
 * displacement store.
 */
void AppendSquaredValueToSecondList(s32 a, f32 b) {
    f32 sq = b * b;
    u8 *base = lbl_80263DEC + 0x14;

    ((f32 *) (base + 0x4))[*(s32 *) base] = sq;
    *(s32 *) base = *(s32 *) base + 1;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Category 0 of the shared "append b^2" operation (see this file's own
 * top comment) - own counter+array mini-structure at lbl_80263DEC's own
 * `+0x0`. `a` is unused.
 */
void AppendSquaredValueToFirstList(s32 a, f32 b) {
    u8 *entry = lbl_80263DEC + *(s32 *) lbl_80263DEC * 4;

    *(f32 *) (entry + 0x4) = b * b;
    *(s32 *) lbl_80263DEC = *(s32 *) lbl_80263DEC + 1;
}
