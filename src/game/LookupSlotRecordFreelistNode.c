#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/LookupSlotRecordFreelistNode.h"

extern void *lbl_8029C664; /* sorted list head (by each node's own +0x8 key) - see
                             * game/InsertSlotRecordFreelistNode.c's own doc comment, which inserts into
                             * this exact list with this exact key convention. */

/**
 * @note Address: 0x8011219C
 * @note Size: 0x50
 * @note Match: 59.75% (fuzzy)
 *
 * Looks up `arg0` (a serial-number "key", same convention as
 * game/InsertSlotRecordFreelistNode.c's own key generation) in the `lbl_8029C664` sorted
 * list; returns the matching node's own +0xC field (a back-reference to
 * its owning slot record's +0xF4 self-index, stamped there by
 * InsertSlotRecordFreelistNode) or -1 if `arg0` is the sentinel value, the list is empty,
 * or no node with a matching key is found before the list's own
 * ascending keys exceed `arg0` (an early-exit, relying on the same
 * sorted-insertion invariant InsertSlotRecordFreelistNode maintains).
 *
 * Confirmed real 1-arg signature via this function's own disasm (reads
 * incoming r3 immediately) - disagreed with BOTH pre-existing guesses at
 * this address (game/ActorEventFieldOpCluster_8010FAB4.c's own `u8(s32)`
 * and game/fn_80109248.c's/game/GetValidVoiceIndex.c's own `s32(void)`
 * - both fixed, see those files' own comments for why their 0-arg calls
 * still happened to compile correctly).
 *
 * The sentinel check `(arg0 + 0x10000) == 0xFFFF` (not `== -1U`) is the
 * real spelling here - `== -1U` compiles to a spurious extra `addis`
 * PowerPC's `cmplwi` can't otherwise avoid, since `cmplwi` only encodes a
 * zero-extended 16-bit immediate: `0xFFFF` already fits, `-1U` does not,
 * forcing MWCC to emit a second compensating add. Confirmed by direct
 * rebuild (54% -> 59.75%, smaller compiled size) - NOT a universal rule,
 * see kero_sentinel_check_0xffff_vs_neg1 memory: this same swap
 * REGRESSED game/InsertSlotRecordFreelistNode.c's own do-while loop use of the identical
 * textual idiom, so verify each site independently via rawdiff rather
 * than assuming one spelling wins everywhere.
 */
s32 LookupSlotRecordFreelistNode(u32 arg0) {
    void *next;

    if ((u32) (arg0 + 0x10000) == 0xFFFF) {
        return -1;
    }

    next = lbl_8029C664;
    while (next != NULL) {
        s32 key = M2C_FIELD(next, s32 *, 8);
        if (key == (s32) arg0) {
            break;
        }
        if (key > (s32) arg0) {
            next = NULL;
            break;
        }
        next = M2C_FIELD(next, void **, 0);
    }

    if (next == NULL) {
        return -1;
    }
    return M2C_FIELD(next, s32 *, 0xC);
}
