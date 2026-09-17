#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/DebugMarkerState.h"
#include "game/fn_80113148.h"

/* fn_80112F14 is still unclaimed (another agent's own address range, out
 * of scope here) - declared as a plain extern matching the identical,
 * already-established precedent in game/ActorEventFieldOpCluster_
 * 8010FAB4.c's own `extern void fn_80112F14(u32 index);` for this same
 * function, rather than inventing a header for a function this file
 * doesn't own. */
extern void fn_80112F14(u32 index);

extern void *lbl_8029C5D8; /* real, established base of the 0x404-byte-
                             * stride slot-record array (game/
                             * ActorEventFieldOpCluster_8010FAB4.c, game/
                             * fn_801101C0.c, game/AllocAndInitSlotRecord.c, game/
                             * SlotRecordFreeListCluster_80111BEC.c) */
extern void *lbl_8029C664; /* a sorted-by-+0x8-key singly-linked list of
                             * 0x10-byte nodes (game/
                             * SlotRecordFreeListCluster_80111BEC.c's own
                             * doc comment: same freelist-node pool
                             * fn_80111C54 builds over lbl_8028AEB0) */

/**
 * @note Address: 0x80113148
 * @note Size: 0xC4
 * @note Match: 86.94%
 *
 * Debug-only (returns -1 immediately unless g_debugMarkerEnabled is set,
 * same gate as game/DebugMarker.c/game/fn_80109248.c/etc). If `arg0`
 * isn't the -1 sentinel, searches the sorted `lbl_8029C664` node list for
 * a node whose +0x8 field equals `arg0` (list is sorted ascending by
 * +0x8; the search stops early once a node's +0x8 exceeds `arg0`,
 * without a match), and if found starts the drain chain from that node's
 * own +0xC key instead of -1.
 *
 * Then walks a key chain starting from that key (or -1, i.e. no-op, if
 * nothing matched): each key's low byte is a slot-record index into
 * `lbl_8029C5D8`; if that record's own +0xF4 field still equals the
 * chain's current key (a staleness check - the record may have been
 * reused for something else since this key chain was built), runs
 * fn_80112F14(index) on it. The chain's next link is the record's own
 * +0xEC field. Returns 0 if fn_80112F14 ran at least once, else -1 - the
 * result is currently discarded by every known caller (dsp/
 * MaybeDeactivateSoundObject.c), but the value is genuinely computed and
 * returned (confirmed via this function's own epilogue: a real `mr r3,
 * r5` before `blr`, not consistent with a `void` return).
 *
 * Real logic and control flow confirmed instruction-by-instruction against
 * ground-truth disasm - every branch target/register in the compiled
 * output matches retail except the primary equality-vs-magnitude branch
 * polarity in the search loop (retail tests `!=` first with the `==` case
 * reached via an explicit fallthrough jump; every source variant tried
 * here - nested if/else, flat sequential if+goto, operand order swaps -
 * still compiles the inverse polarity, so this looks like an MWCC
 * front-end canonicalization independent of source form). Ran a real
 * (non-cosmetic) decomp-permuter pass, ~800+ saved candidates across a
 * genetic-mode run: best score found was 185 (not 0), and manual
 * inspection of that top candidate showed it had actually broken the
 * `>` magnitude check (a false "improvement" under the text-similarity
 * metric) - not chased further given this.
 *
 * 2 separate `(x + 0x10000) == SENTINEL` checks in this function landed
 * on OPPOSITE correct spellings (`arg0`'s own check needs `-1U`, the
 * key-chain walk's own needs `0xFFFF`) - confirmed per-site via
 * tools/tune_sentinel_spelling.py against real raw_bytes_match diff
 * counts, not assumed. The fuzzy_match_percent above dropped slightly
 * (88.9% -> 86.94%) despite real raw diffs improving (34 -> 21) - trust
 * raw_bytes_match over fuzzy_match_percent here, see
 * kero_sentinel_check_0xffff_vs_neg1 memory.
 */
s32 fn_80113148(s32 arg0) {
    s32 result = -1;
    s32 key;
    void *node;

    if (!g_debugMarkerEnabled) {
        goto done;
    }

    if ((u32) (arg0 + 0x10000) == -1U) {
        goto keyIsNegOne;
    }

    node = lbl_8029C664;
    while (node != NULL) {
        u32 nodeKey = M2C_FIELD(node, u32 *, 0x8);
        if (nodeKey != (u32) arg0) {
            if (nodeKey > (u32) arg0) {
                node = NULL;
                break;
            }
        } else {
            break;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    if (node != NULL) {
        key = M2C_FIELD(node, s32 *, 0xC);
        goto haveKey;
    }
keyIsNegOne:
    key = -1;
haveKey:
    while ((u32) (key + 0x10000) != 0xFFFF) {
        u32 idx = (u8) key;
        void *rec = (u8 *) lbl_8029C5D8 + (idx * 0x404);
        s32 next = M2C_FIELD(rec, s32 *, 0xEC);

        if ((u32) M2C_FIELD(rec, s32 *, 0xF4) == (u32) key) {
            fn_80112F14(idx);
            result = 0;
        }
        key = next;
    }

done:
    return result;
}
