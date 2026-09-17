#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011219C.h"

extern void *lbl_8029C664; /* sorted list head (by each node's own +0x8 key) - see
                             * game/fn_80112098.c's own doc comment, which inserts into
                             * this exact list with this exact key convention. */

/**
 * @note Address: 0x8011219C
 * @note Size: 0x50
 * @note Match: 54%
 *
 * Looks up `arg0` (a serial-number "key", same convention as
 * game/fn_80112098.c's own key generation) in the `lbl_8029C664` sorted
 * list; returns the matching node's own +0xC field (a back-reference to
 * its owning slot record's +0xF4 self-index, stamped there by
 * fn_80112098) or -1 if `arg0` is the sentinel value, the list is empty,
 * or no node with a matching key is found before the list's own
 * ascending keys exceed `arg0` (an early-exit, relying on the same
 * sorted-insertion invariant fn_80112098 maintains).
 *
 * Confirmed real 1-arg signature via this function's own disasm (reads
 * incoming r3 immediately) - disagreed with BOTH pre-existing guesses at
 * this address (game/ActorEventFieldOpCluster_8010FAB4.c's own `u8(s32)`
 * and game/fn_80109248.c's/game/MaybeGetValidVoiceIndex.c's own `s32(void)`
 * - both fixed, see those files' own comments for why their 0-arg calls
 * still happened to compile correctly).
 */
s32 fn_8011219C(u32 arg0) {
    void *next;

    if ((u32) (arg0 + 0x10000) == -1U) {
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
